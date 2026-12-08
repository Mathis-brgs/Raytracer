# 0012 — Read and write JSON with nlohmann/json

## Status

Proposed

## Context

The client's scenes are JSON files (`set.json`), and RFC part 01 keeps that format. The messages between controller and worker are JSON too (RFC part 03). So we need to read JSON, and the network part also needs to write it. C++ has no JSON in its standard library.

Options considered:

- **nlohmann/json.** One header file, MIT licence. Its objects work like the standard containers: `scene["camera"]["eye"]`, `.at("x")`, loops over arrays. It reads and writes. Last release v3.12.0 (April 2025), still maintained.
- **RapidJSON.** One folder of headers, reads and writes, but its API is lower level (allocators, `GetObject()`), harder for a team new to C++. Its last release is v1.1.0, from 2016.
- **Our own parser.** Nothing to download, but a parser to write and test in every corner case, for no gain to the client.

## Decision

We use nlohmann/json v3.12.0, its single header `json.hpp`. As for the other libraries (ADR 0011), the Dockerfile downloads it into `/opt/deps/nlohmann`, and CMake reads it from there. Code includes it as `<nlohmann/json.hpp>`.

## Consequences

- The scene reader and the network messages use the same library.
- Errors in a scene file come as exceptions with a message that names the problem.
- Everyone rebuilds their dev container once (`Rebuild Container`), then `make clean` and `make test`.
