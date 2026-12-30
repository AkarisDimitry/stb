User guide
==========

Build the examples
------------------

Use CMake 3.18+, C99 and C++11.

.. code-block:: bash

   cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
   cmake --build build --parallel
   ctest --test-dir build --output-on-failure

Single-header integration
-------------------------

Each selected header uses an implementation macro in exactly one translation unit. Include the header elsewhere without its implementation macro.

.. code-block:: c

   #define STB_IMAGE_IMPLEMENTATION
   #include "stb_image.h"

For CMake consumers, ``stb::headers`` supplies the repository include directory. Preserve the upstream license notices. Consult the upstream security policy for image and font handling. The root resize and sprintf headers retain deprecated compatibility versions; their maintained versions live in separate upstream repositories.
