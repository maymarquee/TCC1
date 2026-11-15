#!/bin/bash
# Roda o Facebook Infer em cada programa de codigos-referencia/ e salva a saída em
# resultados/infer/cwe-NNN/, na mesma estrutura usada até agora:
#   gcc.txt                  saída de `gcc -c` (compilação sem o Infer)
#   infer-run.txt            saída de `infer run -- gcc -c cwe-NNN.c`
#   infer-report.txt         saída de `infer report`
#   infer-report-issues.txt  cópia de infer-report.txt (nos resultados originais os dois
#                            arquivos tinham conteúdo idêntico)
#   report.txt, report.json  copiados de infer-out/
#   logs                     copiado de infer-out/logs
# Cada CWE é analisado num diretório temporário contendo apenas o seu .c.
# Precisa de Linux com gcc e Infer (testado com Infer v1.3.0).
# Uso: bash scripts/rodar-infer.sh [diretório de saída]
set -u
REPO=$(cd "$(dirname "$0")/.." && pwd)
SAIDA=$(realpath -m "${1:-$REPO/resultados/infer}")

if ! command -v infer > /dev/null; then
    echo "infer não encontrado no PATH" >&2
    exit 1
fi

for src in "$REPO"/codigos-referencia/cwe-*.c; do
    nome=$(basename "$src" .c)
    out="$SAIDA/$nome"
    tmp=$(mktemp -d)
    echo "== $nome"

    mkdir -p "$out"
    cp "$src" "$tmp/$nome.c"
    cd "$tmp"
    gcc -c "$nome.c" > "$out/gcc.txt" 2>&1
    rm -f "$nome.o"
    infer run -- gcc -c "$nome.c" > "$out/infer-run.txt" 2>&1
    infer report > "$out/infer-report.txt" 2>&1
    cp "$out/infer-report.txt" "$out/infer-report-issues.txt"
    cp infer-out/report.txt infer-out/report.json infer-out/logs "$out/"

    cd "$REPO"
    rm -rf "$tmp"
done
