#!/bin/bash
# Run on a Mac from the SDL2Game folder (the one containing src/, include/, assets/)
# Needs: brew install mingw-w64
set -e
SDL=SDL2-2.32.10
if [ ! -d "/tmp/$SDL" ]; then
  curl -fL "https://github.com/libsdl-org/SDL/releases/download/release-2.32.10/SDL2-devel-2.32.10-mingw.tar.gz" | tar xz -C /tmp
fi
S="/tmp/$SDL/x86_64-w64-mingw32"

rm -rf Playable && mkdir Playable
x86_64-w64-mingw32-g++ -std=c++17 -O2 -s \
  -include cmath -include algorithm -include cstdint \
  src/*.cpp src/*/*.cpp src/Scene/*/*.cpp \
  -Iinclude -I"$S/include/SDL2" -L"$S/lib" -o Playable/Game.exe \
  -static -lmingw32 -lSDL2main -lSDL2 -mwindows \
  -ldinput8 -ldxguid -ldxerr8 -luser32 -lgdi32 -lwinmm -limm32 -lole32 \
  -loleaut32 -lshell32 -lsetupapi -lversion -luuid
cp -R assets Playable/
echo "Done: zip the Playable folder"
