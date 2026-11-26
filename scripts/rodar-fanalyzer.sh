#!/bin/bash
# Roda o analisador estático do GCC (-fanalyzer) em cada programa de
# codigos-referencia/ e salva a saída em resultados/fanalyzer/cwe-NNN/
# (comando.txt, fanalyzer.txt).
# Precisa de Linux com gcc >= 13 (o -Wanalyzer-out-of-bounds surgiu no GCC 13).
# Uso: bash scripts/rodar-fanalyzer.sh
set -u
REPO=$(cd "$(dirname "$0")/.." && pwd)
TMP=$(mktemp -d)
FLAGS="-c -fanalyzer -fdiagnostics-plain-output"

for src in "$REPO"/codigos-referencia/cwe-*.c; do
    nome=$(basename "$src" .c)
    out="$REPO/resultados/fanalyzer/$nome"
    mkdir -p "$out"
    cp "$src" "$TMP/$nome.c"
    cd "$TMP"
    {
        echo "\$ gcc --version"; gcc --version | head -1
        echo "\$ gcc $FLAGS $nome.c -o $nome.o"
    } > "$out/comando.txt"
    gcc $FLAGS "$nome.c" -o "$nome.o" > "$out/fanalyzer.txt" 2>&1
    echo "codigo de saida: $?" >> "$out/fanalyzer.txt"
done
rm -rf "$TMP"
