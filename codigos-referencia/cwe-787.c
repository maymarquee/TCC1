// CWE-787: Out-of-bounds Write (escrita fora dos limites)
// Descrição: o nome informado pelo usuário é copiado, caractere a caractere, para um vetor de tamanho fixo na pilha. O laço só termina ao encontrar o fim da entrada e nunca compara o índice com o tamanho do vetor destino.
// Impacto: entradas com TAM_NOME caracteres ou mais sobrescrevem a memória adjacente na pilha (stack buffer overflow), o que pode corromper variáveis e o endereço de retorno, encerrar o programa ou permitir a execução de código arbitrário.

#include <stdio.h>
#include <stddef.h>

#define TAM_NOME 16

void registrar_nome(const char *entrada)
{
    char nome[TAM_NOME];
    size_t i;

    for (i = 0; entrada[i] != '\0'; i++) {
        nome[i] = entrada[i];
    }
    nome[i] = '\0';

    printf("Nome registrado: %s\n", nome);
}

int main(int argc, char *argv[])
{
    const char *entrada = (argc > 1) ? argv[1]
                                     : "um nome bem maior do que o vetor de destino comporta";

    registrar_nome(entrada);
    return 0;
}
