// CWE-125: Out-of-bounds Read (leitura fora dos limites)
// Descrição: o programa lê a temperatura de um sensor a partir de um índice informado pelo usuário. A validação confere apenas o limite superior do vetor, então um índice negativo passa pela verificação e a leitura ocorre antes do início de temperaturas.
// Impacto: exposição de dados adjacentes na memória ou falha de segmentação, caso o endereço calculado não esteja mapeado.

#include <stdio.h>
#include <stdlib.h>

#define NUM_SENSORES 5

static const int temperaturas[NUM_SENSORES] = {21, 23, 19, 25, 22};

int ler_temperatura(int indice)
{
    if (indice >= NUM_SENSORES) {
        return -1;
    }

    return temperaturas[indice];
}

int main(int argc, char *argv[])
{
    int indice = (argc > 1) ? atoi(argv[1]) : -3;

    printf("Sensor %d: %d graus\n", indice, ler_temperatura(indice));
    return 0;
}
