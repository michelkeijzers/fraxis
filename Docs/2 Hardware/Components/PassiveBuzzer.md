# PASSIVE BUZZER

## Type
A passive electromagnetic (coil) buzzer is used and driven with a PWM signal to generate different frequencies.

## Power on 5V
The buzzer is powered from the **5 V** rail rather than **3.3 V** for higher output/drive capability and to keep buzzer current off the 3.3 V rail. Because ESP32-S3 GPIOs output **3.3 V** logic, a low-side transistor switch is used between the buzzer and GND, with a current-limiting base/gate resistor and a pull-down resistor to GND.

## Transistor
Any small-signal NPN transistor or logic-level N-channel MOSFET rated for at least **200–500 mA** works well (for a MOSFET, ensure it turns on sufficiently at **3.3 V** gate drive).
* **Example (NPN):** **2N2222** (rated up to ~600–800 mA), which handles ~120 mA peak current with margin.
* **Resistors:** Typically **1 kΩ** base resistor for an NPN (or **100–330 Ω** gate resistor for a logic-level MOSFET), plus a **10 kΩ** pull-down resistor to GND to keep the switch off during reset/boot.
* Always verify the exact transistor pinout from its datasheet before wiring.

## Current
With a **41.3 Ω** coil at **5 V**:
* **Peak current (on-pulse):** ~**121 mA** ($5\text{ V} / 41.3\ \Omega$).
* **Average current (at 50% PWM duty cycle):** ~**60 mA**.

## No Parallel Resistor
A parallel bleed resistor is not needed because the internal coil provides a DC discharge path when the transistor turns off.

## Flyback Diode
Multimeter measurement across the two buzzer pins reads **41.3 Ω**, confirming an **electromagnetic (coil)** passive buzzer rather than a piezo element.
* Place a flyback diode (such as a **1N4148**, **1N400x**, or small Schottky diode like **1N5819**) reverse-biased across the buzzer pins: **cathode (band) to +5 V** and **anode to the transistor collector/drain**.