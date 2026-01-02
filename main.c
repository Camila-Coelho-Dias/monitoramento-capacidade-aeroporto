#include <stdio.h>
#include <stdlib.h>

// Definição das Constantes
#define MAX_N 100
#define MAX_TEMPO 1000

// Macro para Debugging
#ifdef DEBUG
    #define LOG(fmt, ...) fprintf(stderr, "[DEBUG] " fmt, ##__VA_ARGS__)
#else
    #define LOG(fmt, ...) // Não faz nada
#endif

// Função de comparação para o qsort
int comparar(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

// Modularização da lógica pura isolada do I/O
int calcular_lotacao_maxima(int n, int *entradas, int *saidas) {
    // Ordenação necessária para o algoritmo
    qsort(entradas, n, sizeof(int), comparar);
    qsort(saidas, n, sizeof(int), comparar);

    int i = 0, j = 0;
    int atuais = 0, maximo = 0;

    LOG("Iniciando varredura com %d passageiros...\n", n);

    while (i < n) {
        // Se entrada < saida: Alguém entra
        if (entradas[i] < saidas[j]) {
            atuais++;
            if (atuais > maximo) maximo = atuais;
            LOG("T=%d: Entrou. Sala: %d (Max: %d)\n", entradas[i], atuais, maximo);
            i++;
        } 
        // Se entrada >= saida: Alguém sai (prioridade para liberar vaga)
        else {
            atuais--;
            LOG("T=%d: Saiu.   Sala: %d\n", saidas[j], atuais);
            j++;
        }
    }
    return maximo;
}

int main() {
    int n;

    // Leitura e Validação de N
    if (scanf("%d", &n) != 1) return 0;
    if (n < 1 || n > MAX_N) {
        fprintf(stderr, "Erro: N fora dos limites (1-%d).\n", MAX_N);
        return 1;
    }

    int *entradas = (int *)malloc(n * sizeof(int));
    int *saidas = (int *)malloc(n * sizeof(int));

    if (!entradas || !saidas) {
        fprintf(stderr, "Erro de memoria.\n");
        return 1;
    }

    // Leitura das Entradas
    for (int i = 0; i < n; i++) {
        scanf("%d", &entradas[i]);
        if (entradas[i] < 1 || entradas[i] > MAX_TEMPO) {
            fprintf(stderr, "Erro: Tempo invalido na entrada.\n");
            free(entradas); free(saidas); return 1;
        }
    }

    // Leitura das Saídas
    for (int i = 0; i < n; i++) {
        scanf("%d", &saidas[i]);
        if (saidas[i] < 1 || saidas[i] > MAX_TEMPO) {
            fprintf(stderr, "Erro: Tempo invalido na saida.\n");
            free(entradas); free(saidas); return 1;
        }
    }

    // Chamada da função da lógica de negócio
    int resultado = calcular_lotacao_maxima(n, entradas, saidas);

    // Saída estrita conforme enunciado
    printf("%d\n", resultado);

    free(entradas);
    free(saidas);
    return 0;
}