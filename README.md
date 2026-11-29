# TCC1: reparo de vulnerabilidades de memória em código C gerado por LLM

Repositório de apoio ao Trabalho de Conclusão de Curso 1 do curso de Engenharia de Software da Universidade de Brasília (UnB).

O trabalho propõe o ajuste fino (*fine-tuning*) de um modelo de linguagem de pesos abertos (Qwen2.5-Coder-7B) para reparar vulnerabilidades de memória em código C gerado por modelos de linguagem. O sinal de treinamento e a avaliação virão de um juiz automático que combina análise estática (Infer e `gcc -fanalyzer`), análise dinâmica (AddressSanitizer, LeakSanitizer, UndefinedBehaviorSanitizer e *fuzzing*) e um oráculo de equivalência funcional.

Este repositório guarda a **prova de conceito** do estudo exploratório: um programa de referência para cada CWE do escopo e a saída bruta das ferramentas executadas sobre eles, além dos scripts que reproduzem essas execuções.

## Escopo

| CWE | Nome | Tradução |
|-----|------|----------|
| 125 | Out-of-bounds Read | Leitura fora dos limites |
| 401 | Missing Release of Memory after Effective Lifetime | Vazamento de memória |
| 415 | Double Free | Liberação dupla |
| 416 | Use After Free | Uso após liberação |
| 476 | NULL Pointer Dereference | Desreferência de ponteiro nulo |
| 787 | Out-of-bounds Write | Escrita fora dos limites |

## Estrutura

```
codigos-referencia/     programas de referência, um por CWE (cwe-NNN.c)
resultados/
  infer/cwe-NNN/        saída do Facebook Infer
  asan/cwe-NNN/         saída do ASan + UBSan (inclui LSan)
  fanalyzer/cwe-NNN/    saída do gcc -fanalyzer
scripts/                scripts que geram cada pasta de resultados/
```

### `codigos-referencia/`

Cada arquivo é um programa C autocontido, que usa apenas a biblioteca padrão e contém **intencionalmente** uma vulnerabilidade da CWE correspondente. A entrada padrão definida em `main` dispara o defeito sem que seja preciso passar argumentos. Todo arquivo começa com um cabeçalho de três linhas:

```c
// CWE-NNN: <nome> (<tradução>)
// Descrição: <como o defeito ocorre>
// Impacto: <consequência para a segurança>
```

Os programas não devem ser corrigidos: o defeito é o objeto de estudo.

### `resultados/`

Saída bruta de cada ferramenta, sem edição, organizada por ferramenta e por CWE:

- `infer/cwe-NNN/`: `infer-run.txt` (execução), `report.txt` e `report.json` (relatório), `infer-report.txt` (saída de `infer report`), `gcc.txt` (saída do compilador) e `logs`.
- `asan/cwe-NNN/`: `comando.txt` (versão do gcc e comando usado), `gcc.txt` (saída da compilação) e `asan.txt` (saída da execução e código de saída).
- `fanalyzer/cwe-NNN/`: `comando.txt` e `fanalyzer.txt` (diagnósticos do analisador).

### `scripts/`

| Script | Ferramenta | Comando principal |
|--------|------------|-------------------|
| `rodar-infer.sh` | Facebook Infer v1.3.0 | `infer run -- gcc -c cwe-NNN.c` |
| `rodar-asan.sh` | gcc 13.3 + sanitizadores | `gcc -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer` |
| `rodar-fanalyzer.sh` | gcc 13.3 | `gcc -c -fanalyzer -fdiagnostics-plain-output` |

Os scripts precisam de Linux (foram executados no Ubuntu 24.04 via WSL) e regravam a pasta correspondente em `resultados/`. Uso: `bash scripts/rodar-<ferramenta>.sh`.

## Resultados obtidos

As duas ferramentas de análise estática não detectaram os acessos fora dos limites (CWE-125 e CWE-787), que só foram encontrados pelos sanitizadores. 

## Situação

Até o momento foram executados apenas Infer, ASan/UBSan e `gcc -fanalyzer` sobre os programas de referência. O *fuzzing*, o oráculo de equivalência, a geração do conjunto de dados e o ajuste fino completo do modelo estão previstos para o TCC2.

