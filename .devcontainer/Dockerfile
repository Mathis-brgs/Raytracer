# Same toolchain for everyone, on macOS, Linux and Windows.
# Ubuntu 24.04 fixes the compiler and CMake versions (GCC 13, CMake 3.28).
FROM ubuntu:24.04

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        build-essential \
        cmake \
        ninja-build \
        gdb \
        git \
        curl \
        ca-certificates \
    && rm -rf /var/lib/apt/lists/*

# The libraries the build needs, at pinned versions, so that `make build` needs no internet.
# CMakeLists.txt reads them from /opt/deps. See docs/adr/0011-libraries-in-the-image.md.
RUN mkdir -p /opt/deps/catch2 /opt/deps/lodepng /opt/deps/stb /opt/deps/nlohmann/nlohmann \
    && curl -fsSL https://github.com/catchorg/Catch2/archive/refs/tags/v3.7.1.tar.gz \
        | tar -xz --strip-components=1 -C /opt/deps/catch2 \
    && curl -fsSL https://github.com/lvandeve/lodepng/archive/7b2893e35891c0c85bee5595caafaf3c2044b409.tar.gz \
        | tar -xz --strip-components=1 -C /opt/deps/lodepng \
    && curl -fsSL https://github.com/nothings/stb/archive/6b5799bae8a1fe3792691ef4b72ae26434c3e799.tar.gz \
        | tar -xz --strip-components=1 -C /opt/deps/stb \
    && curl -fsSL -o /opt/deps/nlohmann/nlohmann/json.hpp \
        https://github.com/nlohmann/json/releases/download/v3.12.0/json.hpp

# The code runs as an ordinary user, not root. Ubuntu's image already has one.
USER ubuntu
