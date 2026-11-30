
#include <stdio.h>
#include <string.h>

/*
 * VERSAO 0 - Codigo original do professor.
 * Mantem a logica original, incluindo a verificacao de limite.
 */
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

/*
 * VERSAO 1 - Percorre somente posicoes onde o padrao cabe inteiro.
 * Remove a verificacao de limite de dentro do laco interno.
 */
int ocorrencias_v1(char t[], int n, char p[], int m, long long *ops) {
    int total = 0;

    if (m == 0) {
        return n;
    }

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

/*
 * VERSAO 2 - Interrompe a comparacao ao encontrar
 * o primeiro caractere diferente.
 */
int ocorrencias_v2(char t[], int n, char p[], int m, long long *ops) {
    int total = 0;

    if (m == 0) {
        return n;
    }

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

/*
 * VERSAO 3 - Compara o padrao da direita para a esquerda.
 * Interrompe a comparacao ao encontrar uma diferenca.
 */
int ocorrencias_v3(char t[], int n, char p[], int m, long long *ops) {
    int total = 0;

    if (m == 0) {
        return n;
    }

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

/*
 * TESTES - Compara os resultados e a quantidade
 * de comparacoes realizadas por cada versao.
 */
void testar(char texto[], char padrao[]) {
    int n = (int)strlen(texto);
    int m = (int)strlen(padrao);

    long long ops_v0 = 0;
    long long ops_v1 = 0;
    long long ops_v2 = 0;
    long long ops_v3 = 0;

    int r0 = ocorrencias_v0(texto, n, padrao, m, &ops_v0);
    int r1 = ocorrencias_v1(texto, n, padrao, m, &ops_v1);
    int r2 = ocorrencias_v2(texto, n, padrao, m, &ops_v2);
    int r3 = ocorrencias_v3(texto, n, padrao, m, &ops_v3);

    printf("\nTexto: %s | Padrao: %s\n", texto, padrao);
    printf("Versao | Ocorrencias | Comparacoes\n");
    printf("v0     | %11d | %lld\n", r0, ops_v0);
    printf("v1     | %11d | %lld\n", r1, ops_v1);
    printf("v2     | %11d | %lld\n", r2, ops_v2);
    printf("v3     | %11d | %lld\n", r3, ops_v3);

    if (r0 == r1 && r1 == r2 && r2 == r3) {
        printf("Equivalencia: OK\n");
    } else {
        printf("Equivalencia: ERRO\n");
    }
}

int main(void) {
    /* Casos de teste, incluindo ocorrencias sobrepostas. */
    testar("ABABABA", "ABA");
    testar("AAAAAA", "AAA");
    testar("AAAAA", "AAAAB");
    testar("ABC", "ABCD");
    testar("ABC", "");

    return 0;
}
