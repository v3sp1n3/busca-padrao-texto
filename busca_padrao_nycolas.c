
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_VERSOES 4
#define NUM_REPETICOES 5
#define NUM_TAMANHOS 8
#define NUM_CENARIOS 3
#define TAM_PADRAO 64

typedef int (*Algoritmo)(char[], int, char[], int, long long *);

/* VERSAO 0 - Codigo original do professor. */
int ocorrencias_v0(char t[], int n, char p[], int m, long long *ops) {
    int total = 0;

    for (int i = 0; i < n; i++) {
        int iguais = 0;

        for (int j = 0; j < m; j++) {
            if (i + j < n && (++(*ops), t[i + j] == p[j])) {
                iguais++;
            }
        }

        if (iguais == m) {
            total++;
        }
    }

    return total;
}

/* VERSAO 1 - Elimina verificacoes desnecessarias de limite. */
int ocorrencias_v1(char t[], int n, char p[], int m, long long *ops) {
    int total = 0;

    if (m == 0) return n;

    for (int i = 0; i <= n - m; i++) {
        int iguais = 0;

        for (int j = 0; j < m; j++) {
            (*ops)++;

            if (t[i + j] == p[j]) {
                iguais++;
            }
        }

        if (iguais == m) {
            total++;
        }
    }

    return total;
}

/* VERSAO 2 - Interrompe ao encontrar o primeiro caractere diferente. */
int ocorrencias_v2(char t[], int n, char p[], int m, long long *ops) {
    int total = 0;

    if (m == 0) return n;

    for (int i = 0; i <= n - m; i++) {
        int j;

        for (j = 0; j < m; j++) {
            (*ops)++;

            if (t[i + j] != p[j]) {
                break;
            }
        }

        if (j == m) {
            total++;
        }
    }

    return total;
}

/* VERSAO 3 - Compara o padrao da direita para a esquerda. */
int ocorrencias_v3(char t[], int n, char p[], int m, long long *ops) {
    int total = 0;

    if (m == 0) return n;

    for (int i = 0; i <= n - m; i++) {
        int j = m - 1;

        while (j >= 0) {
            (*ops)++;

            if (t[i + j] != p[j]) {
                break;
            }

            j--;
        }

        if (j < 0) {
            total++;
        }
    }

    return total;
}

/* Testes de equivalencia das versoes. */
void testar(char texto[], char padrao[]) {
    int n = (int)strlen(texto);
    int m = (int)strlen(padrao);

    long long ops[NUM_VERSOES] = {0};

    int r0 = ocorrencias_v0(texto, n, padrao, m, &ops[0]);
    int r1 = ocorrencias_v1(texto, n, padrao, m, &ops[1]);
    int r2 = ocorrencias_v2(texto, n, padrao, m, &ops[2]);
    int r3 = ocorrencias_v3(texto, n, padrao, m, &ops[3]);

    printf("\nTexto: %s | Padrao: %s\n", texto, padrao);
    printf("Versao | Ocorrencias | Comparacoes\n");
    printf("v0     | %11d | %lld\n", r0, ops[0]);
    printf("v1     | %11d | %lld\n", r1, ops[1]);
    printf("v2     | %11d | %lld\n", r2, ops[2]);
    printf("v3     | %11d | %lld\n", r3, ops[3]);

    if (r0 == r1 && r1 == r2 && r2 == r3) {
        printf("Equivalencia: OK\n");
    } else {
        printf("Equivalencia: ERRO\n");
    }
}

/* Calcula a mediana de cinco contagens. */
long long mediana_long(long long valores[], int quantidade) {
    long long copia[NUM_REPETICOES];

    for (int i = 0; i < quantidade; i++) {
        copia[i] = valores[i];
    }

    for (int i = 0; i < quantidade - 1; i++) {
        for (int j = i + 1; j < quantidade; j++) {
            if (copia[i] > copia[j]) {
                long long temp = copia[i];
                copia[i] = copia[j];
                copia[j] = temp;
            }
        }
    }

    return copia[quantidade / 2];
}

/* Calcula a mediana de cinco tempos. */
double mediana_double(double valores[], int quantidade) {
    double copia[NUM_REPETICOES];

    for (int i = 0; i < quantidade; i++) {
        copia[i] = valores[i];
    }

    for (int i = 0; i < quantidade - 1; i++) {
        for (int j = i + 1; j < quantidade; j++) {
            if (copia[i] > copia[j]) {
                double temp = copia[i];
                copia[i] = copia[j];
                copia[j] = temp;
            }
        }
    }

    return copia[quantidade / 2];
}

/* Mede o tempo medio de um lote de execucoes. */
double medir_tempo(Algoritmo algoritmo, char texto[], int n,
                   char padrao[], int m) {
    volatile int resultado = 0;
    int execucoes = 0;

    clock_t inicio = clock();
    clock_t fim;

    do {
        long long ops = 0;

        resultado += algoritmo(texto, n, padrao, m, &ops);
        execucoes++;

        fim = clock();

    } while ((double)(fim - inicio) / CLOCKS_PER_SEC < 0.1);

    (void)resultado;

    double tempo_total =
        (double)(fim - inicio) / CLOCKS_PER_SEC;

    return (tempo_total * 1000.0) / execucoes;
}

/* Executa experimentos em tres cenarios e gera resultados.csv. */
void executar_experimentos(void) {
    const int tamanhos[NUM_TAMANHOS] = {
        1000, 2000, 4000, 8000,
        16000, 32000, 64000, 128000
    };

    const char *nomes[NUM_VERSOES] = {
        "v0", "v1", "v2", "v3"
    };

    const char *cenarios[NUM_CENARIOS] = {
        "favoravel_v3",
        "favoravel_v2",
        "correspondencia"
    };

    Algoritmo algoritmos[NUM_VERSOES] = {
        ocorrencias_v0,
        ocorrencias_v1,
        ocorrencias_v2,
        ocorrencias_v3
    };

    FILE *arquivo = fopen("resultados.csv", "w");

    if (arquivo == NULL) {
        printf("Erro ao criar resultados.csv\n");
        return;
    }

    fprintf(arquivo,
        "tamanho,cenario,versao,mediana_comparacoes,mediana_tempo_ms\n");

    printf("\n===== EXPERIMENTOS COM TRES CENARIOS =====\n");

    for (int t = 0; t < NUM_TAMANHOS; t++) {
        int n = tamanhos[t];

        char *texto = malloc((size_t)n + 1);

        if (texto == NULL) {
            printf("Erro ao alocar memoria.\n");
            fclose(arquivo);
            return;
        }

        memset(texto, 'A', (size_t)n);
        texto[n] = '\0';

        char padroes[NUM_CENARIOS][TAM_PADRAO + 1];

        /* Divergencia no final: favorece v3. */
        memset(padroes[0], 'A', TAM_PADRAO - 1);
        padroes[0][TAM_PADRAO - 1] = 'B';
        padroes[0][TAM_PADRAO] = '\0';

        /* Divergencia no inicio: favorece v2. */
        padroes[1][0] = 'B';
        memset(padroes[1] + 1, 'A', TAM_PADRAO - 1);
        padroes[1][TAM_PADRAO] = '\0';

        /* Correspondencia completa. */
        memset(padroes[2], 'A', TAM_PADRAO);
        padroes[2][TAM_PADRAO] = '\0';

        for (int c = 0; c < NUM_CENARIOS; c++) {
            long long comparacoes[NUM_VERSOES][NUM_REPETICOES];
            double tempos[NUM_VERSOES][NUM_REPETICOES];

            for (int v = 0; v < NUM_VERSOES; v++) {
                for (int r = 0; r < NUM_REPETICOES; r++) {
                    long long ops = 0;

                    algoritmos[v](
                        texto, n, padroes[c], TAM_PADRAO, &ops
                    );

                    comparacoes[v][r] = ops;

                    tempos[v][r] = medir_tempo(
                        algoritmos[v],
                        texto,
                        n,
                        padroes[c],
                        TAM_PADRAO
                    );
                }
            }

            printf("\nTamanho: %d | Cenario: %s\n",
                   n, cenarios[c]);

            printf("Versao | Mediana comparacoes | Mediana tempo (ms)\n");

            for (int v = 0; v < NUM_VERSOES; v++) {
                long long med_ops =
                    mediana_long(comparacoes[v], NUM_REPETICOES);

                double med_tempo =
                    mediana_double(tempos[v], NUM_REPETICOES);

                printf("%-6s | %19lld | %.6f\n",
                       nomes[v], med_ops, med_tempo);

                fprintf(arquivo, "%d,%s,%s,%lld,%.6f\n",
                        n, cenarios[c], nomes[v],
                        med_ops, med_tempo);
            }
        }

        free(texto);
    }

    fclose(arquivo);

    printf("\nArquivo resultados.csv gerado com sucesso!\n");
}

int main(void) {
    printf("===== TESTES DE EQUIVALENCIA =====\n");

    testar("ABABABA", "ABA");
    testar("AAAAAA", "AAA");
    testar("AAAAA", "AAAAB");
    testar("ABC", "ABCD");
    testar("ABC", "");

    executar_experimentos();

    return 0;
}
