# Container image with KiCad 10 for the design rule checks.
# Built and published by .github/workflows/kicad-image.yml to GHCR.
# Change KICAD_VERSION when a new KiCad version is needed.

FROM ubuntu:24.04

ARG KICAD_VERSION=10.0
ENV DEBIAN_FRONTEND=noninteractive

# software-properties-common is only needed to add the KiCad PPA.
# It is removed again so it does not stay in the image.
RUN apt-get update \
    && apt-get install --yes --no-install-recommends software-properties-common \
    && add-apt-repository --yes "ppa:kicad/kicad-${KICAD_VERSION}-releases" \
    && apt-get update \
    && apt-get install --yes --no-install-recommends \
        kicad \
        kicad-symbols \
        kicad-footprints \
    && apt-get purge --yes --auto-remove software-properties-common \
    && rm -rf /var/lib/apt/lists/* \
    && kicad-cli version
