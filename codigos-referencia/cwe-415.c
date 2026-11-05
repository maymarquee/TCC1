// CWE-415: Double Free (liberação dupla)
// Descrição: a função libera o buffer ao detectar um conteúdo vazio e depois desvia para o bloco de limpeza, que libera o mesmo ponteiro novamente.
// Impacto: corrupção das estruturas internas do alocador, que pode encerrar o programa de forma abrupta ou permitir a execução de código arbitrário.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_BUFFER 64

int gerar_relatorio(const char *conteudo)
{
    int status = 0;
    char *buffer = malloc(TAM_BUFFER);

    if (buffer == NULL) {
        return -1;
    }

    if (strlen(conteudo) == 0) {
        free(buffer);
        status = -1;
        goto fim;
    }

    snprintf(buffer, TAM_BUFFER, "Relatorio: %s", conteudo);
    printf("%s\n", buffer);

fim:
    free(buffer);
    return status;
}

int main(int argc, char *argv[])
{
    const char *conteudo = (argc > 1) ? argv[1] : "";

    if (gerar_relatorio(conteudo) != 0) {
        printf("Falha ao gerar o relatorio\n");
    }
    return 0;
}
