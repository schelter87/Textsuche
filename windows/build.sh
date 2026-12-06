#!/bin/sh
# Baut Textsuche.exe (portabler Windows-Starter) mit MinGW-w64.
# Builds Textsuche.exe (portable Windows launcher) with MinGW-w64.
set -e
cd "$(dirname "$0")"
cp ../index.html app.html
x86_64-w64-mingw32-windres -c 65001 res.rc -O coff -o res.o
x86_64-w64-mingw32-gcc -municode -mwindows -DUNICODE -D_UNICODE -Os -s -Wall \
  -o ../Textsuche.exe main.c res.o -lshell32 -ladvapi32
rm -f app.html res.o
echo "OK: ../Textsuche.exe"
