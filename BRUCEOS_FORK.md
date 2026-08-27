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
