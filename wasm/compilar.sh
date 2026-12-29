#!/bin/sh
# Necesita clang y wasm-ld (LLVM). Genera nucleo.wasm a partir de nucleo.c
clang --target=wasm32 -O3 -msimd128 -ffast-math -nostdlib -fno-builtin-memset -Wl,--no-entry -Wl,--strip-all -Wl,--export-memory -Wl,--max-memory=1073741824 -o nucleo.wasm nucleo.c
