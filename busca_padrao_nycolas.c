
#include <stdio.h>
#include <string.h>

/* VERSAO 0: codigo original fornecido pelo professor.
   A logica foi mantida; apenas o nome da funcao foi alterado
   para permitir comparar as versoes no mesmo programa. */
int ocorrencias_v0(char t[], int n, char p[], int m) {
    int total = 0;

    for (int i = 0; i < n; i++) {
        int iguais = 0;

        for (int j = 0; j < m; j++) {
            if (i + j < n && t[i + j] == p[j]) {
                iguais++;
            }
        }

        if (iguais == m) {
            total++;
        }
    }

    return total;
}

/* VERSAO 1: percorre somente posicoes onde o padrao cabe inteiro.
   Assim, o teste i + j < n deixa de ser necessario. */
int ocorrencias_v1(char t[], int n, char p[], int m) {
    int total = 0;

    if (m == 0) {
        return n;
    }

    for (int i = 0; i <= n - m; i++) {
        int iguais = 0;

        for (int j = 0; j < m; j++) {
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

/* VERSAO 2: interrompe a comparacao assim que encontra
   um caractere diferente entre texto e padrao. */
int ocorrencias_v2(char t[], int n, char p[], int m) {
    int total = 0;

    if (m == 0) {
        return n;
    }

    for (int i = 0; i <= n - m; i++) {
        int j;

        for (j = 0; j < m; j++) {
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

/* VERSAO 3: compara o padrao da direita para a esquerda.
   Interrompe a comparacao ao encontrar o primeiro caractere
   diferente, começando pelo final do padrao. */
int ocorrencias_v3(char t[], int n, char p[], int m) {
    int total = 0;

    if (m == 0) {
        return n;
    }

    for (int i = 0; i <= n - m; i++) {
        int j = m - 1;

        while (j >= 0 && t[i + j] == p[j]) {
            j--;
        }

        if (j < 0) {
            total++;
        }
    }

    return total;
}

/* TESTES: compara os resultados de todas as versoes. */
void testar(char texto[], char padrao[]) {
    int n = (int)strlen(texto);
    int m = (int)strlen(padrao);

    int resultado_v0 = ocorrencias_v0(texto, n, padrao, m);
    int resultado_v1 = ocorrencias_v1(texto, n, padrao, m);
    int resultado_v2 = ocorrencias_v2(texto, n, padrao, m);
    int resultado_v3 = ocorrencias_v3(texto, n, padrao, m);

    printf("Texto: %-10s | Padrao: %-6s | v0: %d | v1: %d | v2: %d | v3: %d | %s\n",
           texto, padrao,
           resultado_v0, resultado_v1,
           resultado_v2, resultado_v3,
           (resultado_v0 == resultado_v1 &&
            resultado_v1 == resultado_v2 &&
            resultado_v2 == resultado_v3)
                ? "OK" : "DIVERGENTE");
}

int main(void) {
    /* Inclui ocorrencias sobrepostas e casos de borda. */
    testar("ABABABA", "ABA");
    testar("AAAAAA", "AAA");
    testar("AAAAA", "AAAAB");
    testar("ABC", "ABCD");
    testar("ABC", "");

    return 0;
}
