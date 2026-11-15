#!/bin/bash
# Roda ASan + UBSan em cada programa de codigos-referencia/ e salva a saída em
# resultados/asan/cwe-NNN/ (comando.txt, gcc.txt, asan.txt).
# Precisa de Linux com gcc (o gcc do MinGW no Windows não suporta ASan).
# Uso: bash scripts/rodar-asan.sh
set -u
REPO=$(cd "$(dirname "$0")/.." && pwd)
TMP=$(mktemp -d)
FLAGS="-g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer"

for src in "$REPO"/codigos-referencia/cwe-*.c; do
    nome=$(basename "$src" .c)
    out="$REPO/resultados/asan/$nome"
    mkdir -p "$out"
    cp "$src" "$TMP/$nome.c"
    cd "$TMP"
    {
        echo "\$ gcc --version"; gcc --version | head -1
        echo "\$ gcc $FLAGS $nome.c -o $nome"
    } > "$out/comando.txt"
    gcc $FLAGS "$nome.c" -o "$nome" > "$out/gcc.txt" 2>&1
    ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 ./"$nome" > "$out/asan.txt" 2>&1
    echo "codigo de saida: $?" >> "$out/asan.txt"
    # deixa os caminhos do log relativos ao diretório temporário
    sed -i "s#$TMP/##g" "$out/asan.txt"
done
rm -rf "$TMP"
