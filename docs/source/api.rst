API reference
=============

Representative public interfaces
--------------------------------

* ``stbi_load`` reads images and ``stbi_image_free`` releases pixels.
* ``stbi_write_png`` encodes PNG from an interleaved image.
* ``stbir_resize_uint8`` resamples the historical byte image API.
* ``stbrp_init_target`` and ``stbrp_pack_rects`` place rectangles into an atlas.
* ``stb_perlin_fbm_noise3`` calculates multi-octave fractal noise.
* ``arrput``, ``arrlen`` and ``arrfree`` manage typed dynamic arrays.
* ``stbtt_BakeFontBitmap`` rasterizes characters from a TrueType font.

The source headers contain detailed upstream API documentation and implementation requirements. The fork's CMake example implementation instantiates these selected libraries once.
