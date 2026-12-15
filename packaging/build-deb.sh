#!/bin/sh
# Gera dist/picbinder-carometro_<versão>_amd64.deb (Debian 13 ou mais novo)
set -e
cd "$(dirname "$0")/.."
VERSION="$(sed -n 's/^project(picbinder-carometro VERSION \([0-9.]*\).*/\1/p' CMakeLists.txt)"
cmake -S . -B build-deb -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr >/dev/null
cmake --build build-deb -j"$(nproc)"
PKG=build-deb/pkg
rm -rf "$PKG"
DESTDIR="$PWD/$PKG" cmake --install build-deb --strip >/dev/null
install -Dm644 LICENSE "$PKG/usr/share/doc/picbinder-carometro/copyright"
cat recursos/LICENCA-FONTE.txt >> "$PKG/usr/share/doc/picbinder-carometro/copyright"
mkdir -p "$PKG/DEBIAN" dist
cat > "$PKG/DEBIAN/control" <<CTRL
Package: picbinder-carometro
Version: $VERSION
Architecture: amd64
Maintainer: Alexandre Ferreira <picbinder.app@gmail.com>
Installed-Size: $(du -sk "$PKG/usr" | cut -f1)
Depends: libc6, libstdc++6, libqt6widgets6 (>= 6.8), libqt6gui6 (>= 6.8), libqt6core6t64 (>= 6.8)
Recommends: qt6-wayland, qt6-translations-l10n
Section: graphics
Priority: optional
Homepage: https://github.com/alexandreafz/PicBinder-Carometro
Description: class photo rosters in PDF (PicBinder Carometro)
 Creates one PDF per class from a student list (.xlsx, .ods or .csv) and the
 photos, matched by student ID. Works with photos taken in PicBinder.
CTRL
dpkg-deb --root-owner-group --build "$PKG" "dist/picbinder-carometro_${VERSION}_amd64.deb" >/dev/null
echo ">> dist/picbinder-carometro_${VERSION}_amd64.deb"
