stb
===

single-file public domain (or MIT licensed) libraries for C/C++

## Portable examples and CMake

This independently maintained fork tracks [nothings/stb](https://github.com/nothings/stb) at upstream commit [2186693](https://github.com/nothings/stb/commit/21866938dc8288aec83f31bb02e655a0d3847cd7). It provides portable C and C++ checks, a CMake interface target, and a reproducible graphics gallery.

[Documentation and examples](https://akarisdimitry.github.io/stb/) · [Upstream security policy](SECURITY.md)

![Actual stb Perlin noise, resizing and atlas packing](examples/results/graphics.gif)

### Quick start

Use a C99 compiler, C++11 for the interoperability test, and CMake 3.18 or newer.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
pip install pillow
python examples/render_gallery.py
```

For an existing CMake application, use `add_subdirectory(path/to/stb)` and link `stb::headers`. Define each library's implementation macro in exactly one translation unit:

```c
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

int width, height, channels;
unsigned char *pixels = stbi_load("image.png", &width, &height, &channels, 4);
/* Check pixels before use. */
stbi_image_free(pixels);
```

See [the shared example implementation](examples/stb_implementation.c) for image writing, historical resizing, rectangle packing, font rasterization, Perlin noise and dynamic arrays. The original upstream interface and license notices remain intact. The former root-level `stb_image_resize.h` and `stb_sprintf.h` are retained as legacy snapshots for existing consumers, with upstream's newer versions maintained in their independent repositories.

The animated gallery calls stb's actual C APIs to generate five-octave noise, pack rectangles and resample the image. The tests check PNG round trips, C++ linkage, array growth, atlas bounds and overlap, and the upstream callback-stream regression. Security limitations and contribution requirements remain as described by upstream.


Several projects have been moved to their own repositories:
* image resize: [stb_image_resize](https://github.com/nothings/stb_image_resize)
* sprintf: [stb_sprintf](https://github.com/nothings/stb_sprintf)

# This project discusses security-relevant bugs in public in Github Issues and Pull Requests, and it may take significant time for security fixes to be implemented or merged. If this poses an unreasonable risk to your project, do not use stb libraries. If you email me to report a security issue, you will be blacklisted. Security issues reported in stb_truetype will be closed without explanation.

Noteworthy:

* image loader: [stb_image.h](stb_image.h)
* image writer: [stb_image_write.h](stb_image_write.h)
* font text rasterizer: [stb_truetype.h](stb_truetype.h)
* typesafe C containers: [stb_ds.h](stb_ds.h)

Most libraries by stb, except: stb_dxt by Fabian "ryg" Giesen

<a name="stb_libs"></a>

library    | latest version | category | LoC | description | last updated
---------- | -------------- | -------- | --- | ------------|---------------
