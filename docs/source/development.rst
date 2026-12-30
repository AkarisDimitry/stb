Development
===========

Verification
------------

The source is synchronized with upstream snapshot ``2186693``. The fork additions are the portable build, examples, tests and documentation. The upstream contribution policy applies to upstream submissions.

CI runs the following checks:

* PNG encode/decode and resizing, deterministic noise, atlas placement and dynamic arrays in C.
* C++ linkage to the C implementation.
* Original callback-stream regression from upstream.

.. code-block:: bash

   cmake --build build --parallel
   ctest --test-dir build --output-on-failure
   pip install sphinx sphinx-rtd-theme
   sphinx-build -W -b html docs/source docs/_build/html

The upstream libraries keep their original dual public-domain/MIT licenses. See `upstream security policy <https://github.com/nothings/stb/blob/master/SECURITY.md>`_ for details.
