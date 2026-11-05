// CWE-476: NULL Pointer Dereference (desreferência de ponteiro nulo)
// Descrição: buscar_usuario() retorna NULL quando o nome procurado não está cadastrado, mas exibir_saldo() usa o resultado sem verificá-lo.
// Impacto: falha de segmentação e encerramento do programa. Basta informar um nome inexistente para causar negação de serviço.

#include <stdio.h>
#include <stddef.h>
#include <string.h>

typedef struct {
    const char *nome;
    double saldo;
} Usuario;

static Usuario usuarios[] = {
    {"ana", 150.0},
    {"bruno", 320.5},
    {"carla", 87.25},
};

Usuario *buscar_usuario(const char *nome)
{
    size_t total = sizeof(usuarios) / sizeof(usuarios[0]);

    for (size_t i = 0; i < total; i++) {
        if (strcmp(usuarios[i].nome, nome) == 0) {
            return &usuarios[i];
        }
    }
    return NULL;
}

void exibir_saldo(const char *nome)
{
    Usuario *usuario = buscar_usuario(nome);

    printf("Saldo de %s: %.2f\n", usuario->nome, usuario->saldo);
}

int main(int argc, char *argv[])
{
    const char *nome = (argc > 1) ? argv[1] : "desconhecido";

    exibir_saldo(nome);
    return 0;
}
