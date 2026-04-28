#!/bin/sh
# Fast local validation for the source bundle. This does not replace makepkg.

set -eu

for required in \
  tools/obxprop/obxprop.c \
  tools/themeupdate/themeupdate.py \
  tools/openbox-evolved-doctor \
  tools/openbox-evolved-run \
  tools/openbox-evolved-setup \
  themes/easy-modern/openbox-3/themerc; do
  test -f "$required" || { echo "missing required file: $required" >&2; exit 1; }
done

PYTHON=${PYTHON:-python3}

$PYTHON -m py_compile \
  data/autostart/openbox-xdg-autostart \
  tools/themeupdate/themeupdate.py

$PYTHON - <<'PY'
import xml.etree.ElementTree as ET
for path in ('data/rc.xml', 'data/menu.xml', 'data/rc.xsd', 'data/menu.xsd'):
    ET.parse(path)
    print('xml ok:', path)
PY

sh -n \
  bootstrap \
  data/autostart/autostart.in \
  data/autostart/openbox-autostart.in \
  data/xsession/openbox-session.in \
  packaging/arch/build-local-package.sh \
  tools/openbox-evolved-doctor \
  tools/openbox-evolved-run \
  tools/openbox-evolved-setup

printf 'Openbox Evolved bundle validation passed.\n'
