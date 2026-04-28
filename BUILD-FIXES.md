# Openbox Evolved 3.7.3 — Arch/GLib build fixes

This bundle contains targeted build fixes for the failure reported during Arch Linux packaging.

## Fixed

- `openbox/keyboard.c`
  - Added the missing `#include "debug.h"` so `ob_debug()` is declared before use.
  - This resolves the fatal compiler error:
    - `implicit declaration of function ‘ob_debug’`

- `openbox/actions/if.c`
  - Replaced the deprecated direct call to `g_pattern_match_string()` with a compatibility macro.
  - Uses `g_pattern_spec_match_string()` on GLib 2.70+.
  - Falls back to `g_pattern_match_string()` on older GLib versions.

- `openbox/client.c`
  - Replaced deprecated direct calls to `g_pattern_match()` with a local compatibility helper.
  - Uses `g_pattern_spec_match()` on GLib 2.70+.
  - Falls back to `g_pattern_match()` on older GLib versions.
  - Added `#include <string.h>` for explicit `strlen()` declaration.
  - Centralized per-application pattern matching through `client_pattern_match()`.

## Included helper file

- `arch-build-fixes.patch`
  - Unified diff of the source changes above.

## Notes

The execution environment used to prepare this bundle does not include the full Openbox build dependency stack, especially GLib development pkg-config metadata and gettext `autopoint`, so the complete `./bootstrap && ./configure && make` build could not be executed here. The patched files directly address the fatal error and the GLib deprecation warnings shown in the supplied Arch build log.

## 2026-04-27 - Arch build fix pass 2

Fixed the next build failure reported after the first patch set:

- `tools/obxprop/obxprop.c:7:10: fatal error: glib.h: No such file or directory`
  - Root cause: `tools/obxprop/obxprop` was listed in `bin_PROGRAMS`, but did not have target-specific `CPPFLAGS`/`LDADD`, so the generated Automake rule compiled it without `$(GLIB_CFLAGS)` and linked it without `$(GLIB_LIBS)`/`$(X_LIBS)`.
  - Fix: added `tools_obxprop_obxprop_CPPFLAGS`, `tools_obxprop_obxprop_LDADD`, and `tools_obxprop_obxprop_SOURCES` to `Makefile.am`.

Additional warning cleanups from the same log:

- Replaced deprecated `g_memdup()` uses in `obrender/` with an `rr_memdup()` compatibility wrapper that maps to `g_memdup2()` on GLib >= 2.68 and falls back to `g_memdup()` on older GLib.
- Updated `obt/xml.c` for libxml2 const-correct `xmlGetLastError()` handling.
- Updated `obt/prop.c` to avoid the compiler warning about a possible return of a local address while preserving the existing single-string return semantics.

Patch file included: `arch-build-fixes-v2.patch`.

## 2026-04-27 - Arch build fix pass 3

Fixed the bootstrap/autotools failure reported after the second patch set:

- `configure.ac:254: error: required file 'version.h.in' not found`
  - Root cause: `configure.ac` generates `version.h` via `AC_CONFIG_FILES([version.h])`, but the root template `version.h.in` was missing from the source bundle.
  - Fix: added root-level `version.h.in` defining `OPENBOX_VERSION` from `@OB_VERSION@`.
  - Fix: added `version.h.in` to `dist_noinst_DATA` in `Makefile.am` so source distributions keep the template.

Autotools modernization applied in the same pass:

- Replaced the deprecated global Automake variable `INCLUDES` with `AM_CPPFLAGS`.
- Replaced obsolete `AC_HELP_STRING` usages with `AS_HELP_STRING`.
- Replaced obsolete `AC_TRY_LINK` checks in `m4/x11.m4` with `AC_LINK_IFELSE` and `AC_LANG_PROGRAM`.

Patch file included: `arch-build-fixes-v3.patch`.

## 2026-04-27 - Bundle completeness pass 4

- Restored the missing `tools/` tree required by `Makefile.am`: `tools/obxprop/obxprop.c`, `tools/themeupdate/themeupdate.py`, `tools/openbox-evolved-run`, `tools/openbox-evolved-setup`, and `tools/openbox-evolved-doctor`.
- Added and wired the `easy-modern` theme as the default Openbox Evolved theme.
