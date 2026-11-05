// CWE-416: Use After Free (uso após liberação)
// Descrição: a sessão do usuário é liberada ao ser encerrada, mas o chamador mantém o ponteiro e o utiliza para registrar o encerramento no log. O ponteiro aponta para uma região que já foi devolvida ao alocador.
// Impacto: leitura de dados inválidos ou corrompidos. Se a região for realocada nesse intervalo, o programa passa a operar sobre dados de outro objeto, o que pode levar à execução de código arbitrário.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_USUARIO 32

typedef struct {
    int id;
    char usuario[TAM_USUARIO];
} Sessao;

Sessao *criar_sessao(int id, const char *usuario)
{
    Sessao *sessao = malloc(sizeof(Sessao));

    if (sessao == NULL) {
        return NULL;
    }
    sessao->id = id;
    snprintf(sessao->usuario, TAM_USUARIO, "%s", usuario);
    return sessao;
}

void encerrar_sessao(Sessao *sessao)
{
    free(sessao);
}

int main(void)
{
    Sessao *sessao = criar_sessao(1, "maria");

    if (sessao == NULL) {
        return 1;
    }

    encerrar_sessao(sessao);

    printf("Sessao %d encerrada para %s\n", sessao->id, sessao->usuario);
    return 0;
}
