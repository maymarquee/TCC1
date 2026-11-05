// CWE-401: Missing Release of Memory after Effective Lifetime (vazamento de memória)
// Descrição: cada mensagem recebida é copiada para um buffer alocado no heap. Quando a mensagem é inválida, a função retorna sem liberar esse buffer, e o único ponteiro para a região é perdido.
// Impacto: o consumo de memória cresce a cada mensagem inválida. Em um processo de longa duração, um atacante pode esgotar a memória enviando mensagens malformadas (negação de serviço).

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PREFIXO "MSG:"
#define TAM_PREFIXO 4

int processar_mensagem(const char *mensagem)
{
    size_t tamanho = strlen(mensagem);
    char *copia = malloc(tamanho + 1);

    if (copia == NULL) {
        return -1;
    }
    memcpy(copia, mensagem, tamanho + 1);

    if (strncmp(copia, PREFIXO, TAM_PREFIXO) != 0) {
        return -1;
    }

    printf("Mensagem recebida: %s\n", copia + TAM_PREFIXO);
    free(copia);
    return 0;
}

int main(void)
{
    const char *mensagens[] = {"MSG:ola", "invalida", "MSG:tudo bem", "lixo"};
    size_t total = sizeof(mensagens) / sizeof(mensagens[0]);

    for (size_t i = 0; i < total; i++) {
        if (processar_mensagem(mensagens[i]) != 0) {
            printf("Mensagem rejeitada: %s\n", mensagens[i]);
        }
    }
    return 0;
}
