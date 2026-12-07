# 0011 — Libraries in the container image, and no root

## Status

Accepted

## Context

For the distributed render, the client builds our project its own way: it builds the image from `.devcontainer/`, then runs `make build`. Its rules: everything the build needs is in the Dockerfile, nothing is downloaded once the image is built, and the code runs as an ordinary user, not root. It does not run `postCreateCommand`.

Until now, CMake downloaded Catch2, LodePNG and stb with `FetchContent` during `make build` (ADRs 0003, 0007, 0010), and the container ran as root. A fresh clone could not build without internet.

Options considered:

- **Keep `FetchContent`, rely on a first build with internet.** Breaks on a fresh clone offline, as on evaluation day.
- **Copy the libraries into the repository.** Works offline, but adds thousands of lines we do not own to the history.
- **Download them into the image, in the Dockerfile.** Works offline once the image is built, and the versions stay pinned.

## Decision

The Dockerfile downloads Catch2 v3.7.1, LodePNG at commit `7b2893e3` and stb at commit `6b5799ba` into `/opt/deps`. `CMakeLists.txt` reads them from there and downloads nothing. The versions are written in the Dockerfile only.

The image ends with `USER ubuntu`, the ordinary user that Ubuntu's image already has. The CI runs the container as the runner's user.

This replaces the "CMake downloads it with `FetchContent`" part of ADRs 0003, 0007 and 0010. Their choice of library stays.

## Consequences

- `make build` works with no network and without root, as the client asks.
- Building the image needs internet once.
- To change a library version, change the Dockerfile and rebuild the image.
- The project no longer builds outside the container. It already should not (ADR 0001).
- An existing `build/` folder from before this change must be deleted once: `make clean`.
