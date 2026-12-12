# BruceOS libjpeg-turbo fork

This started as the `espressif/libjpeg-turbo` registry package, version
`3.1.1~2` -- an ESP-IDF component wrapper (`CMakeLists.upstream.txt` [sic,
see below], `idf_component.yml`, `dummy.c`, ...) around a nested, untouched
copy of upstream https://github.com/libjpeg-turbo/libjpeg-turbo. It's forked
here (instead of left as a plain managed dependency) for one patch:

`src/jmorecfg.h` undefines `BLOCK_SMOOTHING_SUPPORTED`.

Progressive-JPEG decoding always needs a full-image virtual coefficient
array per component, but only a small "resident window" of it has to be an
actual contiguous heap allocation at once (the rest streams through a
backing store). `jdcoefct.c`'s `_jinit_d_coef_controller()` sizes that
window as `v_samp_factor` rows -- multiplied by 5 whenever
`BLOCK_SMOOTHING_SUPPORTED` is compiled in and the image is progressive,
"just in case" block smoothing gets turned on for that decode. BruceOS
never turns it on: `core/image/jpg/jpg.c` sets `do_block_smoothing = FALSE`
unconditionally on its one decode call site. On memory-constrained boards
(no PSRAM, a few tens of KB of contiguous internal RAM) that 5x pad was the
difference between a progressive JPEG's minimum resident window fitting in
the largest free block and not -- see the "jpg not loading" investigation
this fork came out of.

## 8-bit only: `WITH_12BIT` / `WITH_16BIT`

libjpeg-turbo 3.x always builds its decoder and encoder three times, once
per data precision (`src/wrapper/*-8.c`, `*-12.c`, `*-16.c`), and the shared
code (`jdmaster.c`, `jcinit.c`, `jdtrans.c`) picks one by the image's
precision, so all three are linked in. BruceOS only reads with
`jpeg_read_scanlines()`, the 8-bit call, which refuses 12- and 16-bit images
anyway: the other two copies (about 49 KB of flash on the ESP32-S3) could
never run, and its screens are 16-bit colour, so there is nothing to show
the extra precision on.

Two CMake options, both on by default as upstream, leave them out:

- `CMakeLists.upstream.txt`: `WITH_12BIT` and `WITH_16BIT` drop the
  `-12.c` / `-16.c` wrapper sources and define `NO_12BIT_SAMPLES` /
  `NO_16BIT_SAMPLES`.
- `src/jprecision.h` (new): under those, the shared code's calls to the
  dropped modules' init functions become the `JERR_BAD_PRECISION` error, and
  `JMAX_PRECISION` / `JMAX_LOSSY_PRECISION` give the highest precision left.
- `src/jdinput.c`, `src/jcmaster.c`: refuse precisions above those, as they
  already refused unsupported ones -- so a 12- or 16-bit image fails at
  `jpeg_read_header()` / `jpeg_start_compress()` with the same error as
  before, just earlier.
- `CMakeLists.txt` (the ESP-IDF wrapper) passes both as `FALSE`.

8-bit lossless JPEG (SOF3) still works. Re-vendoring: re-apply these files'
changes too.

Everything else is untouched upstream source.

## Layout

This directory used to be `components/espressif__libjpeg-turbo/libjpeg-turbo/`
(itself nested one level inside `components/espressif__libjpeg-turbo/`,
Espressif's original ESP-IDF wrapper directory). Both the nesting and the
wrapper directory are gone: everything was flattened and moved up to
`components/libjpeg-turbo/` directly, so this single directory can become
the root of a real fork of upstream libjpeg-turbo, consumable directly as a
git-sourced ESP-IDF managed component (the same way `components/wasm-micro-runtime`
sources from a fork -- see its `idf_component.yml` `git:`/`version:`
dependency for the pattern this is meant to follow).

That flattening created one name collision: upstream's own top-level
`CMakeLists.txt` (its native, non-ESP-IDF build script) and Espressif's
ESP-IDF wrapper `CMakeLists.txt` (`idf_component_register()` +
`ExternalProject_Add`) can't both be named `CMakeLists.txt` in the same
directory. Upstream's was renamed to `CMakeLists.upstream.txt`; the wrapper
kept the `CMakeLists.txt` name ESP-IDF requires at a component root.
Because `ExternalProject_Add` can't be pointed at a differently-named
project file, the wrapper stages a copy of this whole directory under the
build dir at configure time with `CMakeLists.upstream.txt` restored to
`CMakeLists.txt`, and builds *that* copy -- see the `SHADOW_SRC_DIR` block
near the top of `CMakeLists.txt`. Nothing here is otherwise touched by that
mechanism; it only affects where the nested `cmake` invocation runs from.

`README.esp-idf.md` is Espressif's original component README (renamed for
the same reason -- it collided with upstream's own `README.md`, which stays
untouched at its usual name).

## Re-vendoring

Re-fetch `espressif/libjpeg-turbo` into a scratch `managed_components/`,
re-apply the `jmorecfg.h` change above, then redo this flattening (move the
wrapper's `CMakeLists.txt`/`idf_component.yml`/`dummy.c`/etc. down into the
nested `libjpeg-turbo/` folder, rename both colliding files as described
above) if bumping the pinned version.
