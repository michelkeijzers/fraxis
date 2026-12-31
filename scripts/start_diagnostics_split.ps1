#Requires -Version 5.1
<#
.SYNOPSIS
Creates the com0com pairs and starts hub4com for the diagnostics PC link.

.DESCRIPTION
Follows the "Split the COM port with com0com and hub4com" section in
Docs/3 Software/Framework/Diagnostics.md.

The script checks the two com0com pairs. It creates a pair when it does not
exist. Then it starts hub4com with the ESP32 USB-UART port and the two virtual
pairs. Stop the monitor and the own app before flashing. Stop hub4com before
flashing. Run the script from an elevated PowerShell window when the pairs
must be created.

.PARAMETER EspPort
Real COM port of the ESP32 USB-UART bridge. Default: COM5.

.PARAMETER MonitorPort
Virtual COM port for the VS Code monitor. Default: COM11.

.PARAMETER AppPort
Virtual COM port for the own PC app. Default: COM13.

.PARAMETER MonitorPairPort
hub4com side of the monitor com0com pair. Default: COM10.

.PARAMETER AppPairPort
hub4com side of the own app com0com pair. Default: COM12.

.PARAMETER BaudRate
Baud rate for the PC link. Default: 921600.

.PARAMETER SetupcPath
Full path to setupc.exe. Default: the com0com folder or PATH.

.PARAMETER Hub4ComPath
Full path to hub4com.exe. Default: the setupc folder or PATH.

.EXAMPLE
.\scripts\start_diagnostics_split.ps1

.EXAMPLE
.\scripts\start_diagnostics_split.ps1 -EspPort COM6
#>
[CmdletBinding()]
param(
    [string]$EspPort = 'COM5',
    [string]$MonitorPort = 'COM11',
    [string]$AppPort = 'COM13',
    [string]$MonitorPairPort = 'COM10',
    [string]$AppPairPort = 'COM12',
    [ValidateRange(1, 4000000)]
    [int]$BaudRate = 921600,
    [string]$SetupcPath = '',
    [string]$Hub4ComPath = ''
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

function ConvertTo-PortName {
    param([string]$Port)

    $name = $Port.Trim().ToUpperInvariant()
    if ($name -notmatch '^COM[1-9][0-9]*$') {
        throw "Port '$Port' is not a valid COM port name (for example COM5)."
    }
    return $name
}

function Resolve-ToolPath {
    param(
        [string]$GivenPath,
        [string[]]$Candidates,
        [string]$ToolName
    )

    if (-not [string]::IsNullOrWhiteSpace($GivenPath)) {
        if (Test-Path -LiteralPath $GivenPath -PathType Leaf) {
            return (Resolve-Path -LiteralPath $GivenPath).Path
        }
        throw "$ToolName not found at '$GivenPath'."
    }

    foreach ($candidate in $Candidates) {
        if (-not [string]::IsNullOrWhiteSpace($candidate) -and (Test-Path -LiteralPath $candidate -PathType Leaf)) {
            return (Resolve-Path -LiteralPath $candidate).Path
        }
    }

    $command = Get-Command $ToolName -ErrorAction SilentlyContinue
    if ($null -ne $command) {
        return $command.Source
    }

    throw "$ToolName not found. Install it or pass its full path."
}

function Test-IsAdministrator {
    $identity = [Security.Principal.WindowsIdentity]::GetCurrent()
    $principal = New-Object Security.Principal.WindowsPrincipal($identity)
    return $principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)
}

function Get-Com0ComPorts {
    param([string]$ListText)

    $ports = @{}
    $currentKey = ''
    foreach ($rawLine in ($ListText -split "\r?\n")) {
        $line = $rawLine.Trim()
        if ($line -match '^(CNC[AB])(\d+)\b(.*)$') {
            $currentKey = $Matches[1] + $Matches[2]
            $rest = $Matches[3]
            if ($rest -match 'PortName=([^,\s]+)') {
                $ports[$currentKey] = $Matches[1]
            }
        } elseif ($currentKey -ne '' -and $line -match 'PortName=([^,\s]+)') {
            $ports[$currentKey] = $Matches[1]
        }
    }
    return $ports
}

function Find-Com0ComPair {
    param(
        [hashtable]$Ports,
        [string]$FirstPort,
        [string]$SecondPort
    )

    foreach ($key in $Ports.Keys) {
        if ($key -match '^CNCA(\d+)$') {
            $peerKey = 'CNCB' + $Matches[1]
            if ($Ports.ContainsKey($peerKey)) {
                $first = $Ports[$key]
                $second = $Ports[$peerKey]
                if (($first -eq $FirstPort -and $second -eq $SecondPort) -or
                    ($first -eq $SecondPort -and $second -eq $FirstPort)) {
                    return "$key <-> $peerKey"
                }
            }
        }
    }
    return $null
}

function Install-Com0ComPair {
    param(
        [string]$SetupcPath,
        [string]$FirstPort,
        [string]$SecondPort
    )

    Write-Host "Creating com0com pair $FirstPort <-> $SecondPort ..."
    & $SetupcPath install "PortName=$FirstPort" "PortName=$SecondPort"
    if ($LASTEXITCODE -ne 0) {
        throw "setupc install failed with exit code $LASTEXITCODE."
    }
}

try {
    $EspPort = ConvertTo-PortName $EspPort
    $MonitorPort = ConvertTo-PortName $MonitorPort
    $AppPort = ConvertTo-PortName $AppPort
    $MonitorPairPort = ConvertTo-PortName $MonitorPairPort
    $AppPairPort = ConvertTo-PortName $AppPairPort

    $allPorts = @($EspPort, $MonitorPort, $MonitorPairPort, $AppPort, $AppPairPort)
    if (@($allPorts | Sort-Object -Unique).Count -ne $allPorts.Count) {
        throw "All port names must be different: $($allPorts -join ', ')."
    }

    $setupcCandidates = @()
    if (-not [string]::IsNullOrWhiteSpace($env:ProgramFiles)) {
        $setupcCandidates += Join-Path $env:ProgramFiles 'com0com\setupc.exe'
    }
    $programFilesX86 = [Environment]::GetEnvironmentVariable('ProgramFiles(x86)')
    if (-not [string]::IsNullOrWhiteSpace($programFilesX86)) {
        $setupcCandidates += Join-Path $programFilesX86 'com0com\setupc.exe'
    }
    $SetupcPath = Resolve-ToolPath -GivenPath $SetupcPath -Candidates $setupcCandidates -ToolName 'setupc.exe'

    $setupcDir = Split-Path -Parent $SetupcPath
    $Hub4ComPath = Resolve-ToolPath -GivenPath $Hub4ComPath -Candidates @((Join-Path $setupcDir 'hub4com.exe')) -ToolName 'hub4com.exe'

    if ($null -ne (Get-Process -Name 'hub4com' -ErrorAction SilentlyContinue)) {
        throw 'hub4com is already running. Stop it first (Ctrl+C in its window).'
    }

    $portNames = [System.IO.Ports.SerialPort]::GetPortNames()
    if ($portNames -notcontains $EspPort) {
        $found = 'none'
        if ($portNames.Count -gt 0) {
            $found = $portNames -join ', '
        }
        throw "ESP32 port $EspPort not found. Connect the ESP32 or set -EspPort. Ports found: $found."
    }

    $listOutput = & $SetupcPath list | Out-String
    if ($LASTEXITCODE -ne 0) {
        throw "setupc list failed with exit code $LASTEXITCODE."
    }
    $comPorts = Get-Com0ComPorts -ListText $listOutput

    $pairs = @(
        @{ Name = 'monitor'; HubPort = $MonitorPairPort; AppPort = $MonitorPort },
        @{ Name = 'own app'; HubPort = $AppPairPort; AppPort = $AppPort }
    )
    $missingPairs = @()
    foreach ($pair in $pairs) {
        $existingPair = Find-Com0ComPair -Ports $comPorts -FirstPort $pair.HubPort -SecondPort $pair.AppPort
        if ($null -ne $existingPair) {
            Write-Host "com0com pair for the $($pair.Name): $($pair.HubPort) <-> $($pair.AppPort) already exists."
            continue
        }
        if (($comPorts.Values -contains $pair.HubPort) -or ($comPorts.Values -contains $pair.AppPort)) {
            throw "Port $($pair.HubPort) or $($pair.AppPort) is already part of another com0com pair. Choose other port numbers."
        }
        $missingPairs += $pair
    }

    if ($missingPairs.Count -gt 0) {
        if (-not (Test-IsAdministrator)) {
            throw 'Creating com0com pairs needs administrator rights. Run this script from an elevated PowerShell window.'
        }
        foreach ($pair in $missingPairs) {
            Install-Com0ComPair -SetupcPath $SetupcPath -FirstPort $pair.HubPort -SecondPort $pair.AppPort
        }
        $listOutput = & $SetupcPath list | Out-String
        if ($LASTEXITCODE -ne 0) {
            throw "setupc list failed with exit code $LASTEXITCODE."
        }
        $comPorts = Get-Com0ComPorts -ListText $listOutput
        foreach ($pair in $missingPairs) {
            $existingPair = Find-Com0ComPair -Ports $comPorts -FirstPort $pair.HubPort -SecondPort $pair.AppPort
            if ($null -eq $existingPair) {
                throw "The com0com pair $($pair.HubPort) <-> $($pair.AppPort) was not found after install."
            }
            Write-Host "Created com0com pair $($pair.HubPort) <-> $($pair.AppPort)."
        }
    }

    $hubArgs = @(
        '--route=All:All'
        "--baud=$BaudRate"
        '--no-ctrl-c'
        "\\.\$EspPort"
        "\\.\$MonitorPairPort"
        "\\.\$AppPairPort"
    )
    Write-Host "Starting hub4com: $EspPort <-> $MonitorPort (monitor), $AppPort (own app)."
    Write-Host 'Close the monitor and the own app before flashing. Stop hub4com before flashing.'
    Write-Host 'Keep this window open. Press Ctrl+C to stop hub4com.'
    & $Hub4ComPath @hubArgs
    exit $LASTEXITCODE
}
catch {
    [Console]::Error.WriteLine('Error: ' + $_.Exception.Message)
    exit 1
}
