#!/usr/bin/env bash
set -euo pipefail

pkgname='openbox-evolved'
pkgver='3.7.3'
root_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
build_dir="${root_dir}/packaging/arch/build"
src_name="${pkgname}-${pkgver}"

rm -rf "${build_dir}"
mkdir -p "${build_dir}"

# Create the source archive expected by the PKGBUILD.  The transform keeps the
# unpacked directory name stable for makepkg.
tar \
  --exclude='./packaging/arch/build' \
  --exclude='./.git' \
  --transform "s#^$(basename "${root_dir}")#${src_name}#" \
  -C "$(dirname "${root_dir}")" \
  --zstd -cf "${build_dir}/${src_name}.tar.zst" \
  "$(basename "${root_dir}")"

cp "${root_dir}/packaging/arch/PKGBUILD" "${build_dir}/PKGBUILD"
cd "${build_dir}"
makepkg -sf
