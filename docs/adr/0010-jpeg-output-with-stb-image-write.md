# 0010 — Save images as JPEG with stb_image_write

## Status

Accepted

## Context

The client's screening room only opens JPEG files, so `make run` must write a JPEG. Like PNG, JPEG is too much work to write ourselves, so we use a library. We judge the options as in [ADR 0007](0007-png-output-with-lodepng.md): licence, nothing to install, fits our CMake build, simple interface, still maintained. We also need to read the file back in a test.

We compared four options (checked on 29 Nov 2026):

- **LodePNG.** Already in the project, but it writes PNG only.
- **libjpeg-turbo** (https://github.com/libjpeg-turbo/libjpeg-turbo). The reference library, fast, BSD-style licences (IJG and BSD 3-clause), active (release 3.2.1). A large library with its own build, not in our dev container, and a C API that takes many calls to save one image.
- **TooJpeg** (https://github.com/stbrumme/toojpeg). One `.cpp` and one `.h`, zlib licence. It writes JPEG only, through a callback called for every byte. Last change in January 2023. It cannot read a JPEG, so the test would need a second library.
- **stb_image_write** (https://github.com/nothings/stb). One header, public domain or MIT, our choice. Already compared in ADR 0007. One call saves a JPEG: `stbi_write_jpg(path, width, height, 3, bytes, quality)`. The same repository has `stb_image.h`, which reads JPEG, for the test. A C API with raw pointers.

## Decision

We save JPEG files with stb_image_write, and the test reads them back with stb_image. CMake downloads the stb repository with `FetchContent`. stb has no releases, so we pin one commit: `6b5799bae8a1fe3792691ef4b72ae26434c3e799` (19 Nov 2026, stb_image_write v1.19, stb_image v2.34).

Only `src/io/jpeg_saver.cpp` uses stb_image_write. It sits behind `ImageSaver`, like `PngSaver`. `raytracer_core` links stb as `PRIVATE`. JPEG quality is 95 out of 100.

## Consequences

- `make run` writes a file the screening room opens.
- Nothing is added to the dev container; the first configure needs internet access, as for Catch2 and LodePNG.
- JPEG loses a little detail, so the JPEG tests compare colours with a margin, not exactly.
- Writing and reading come from the same library, so a test could miss a bug both share. The test checks values worked out by hand, not only that the file opens.
- Upgrading stb means changing the pinned commit on purpose.
- The PNG saver stays. A new format is still one new class behind `ImageSaver`.
