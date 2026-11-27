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

    /* Preserva o comportamento da v0 para padrao vazio. */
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

void testar(char texto[], char padrao[]) {
    int n = (int)strlen(texto);
    int m = (int)strlen(padrao);

    int resultado_v0 = ocorrencias_v0(texto, n, padrao, m);
    int resultado_v1 = ocorrencias_v1(texto, n, padrao, m);

    printf("Texto: %-10s | Padrao: %-6s | v0: %d | v1: %d | %s\n",
           texto, padrao, resultado_v0, resultado_v1,
           (resultado_v0 == resultado_v1) ? "OK" : "DIVERGENTE");
}

int main(void) {
    /* Inclui ocorrencias sobrepostas e casos de borda. */
    testar("ABABABA", "ABA");  /* 3 ocorrencias sobrepostas */
    testar("AAAAAA", "AAA");   /* 4 ocorrencias sobrepostas */
    testar("AAAAA", "AAAAB");  /* nenhuma ocorrencia */
    testar("ABC", "ABCD");     /* padrao maior que o texto */
    testar("ABC", "");         /* preserva a semantica da v0 */

    return 0;
}
