# Busca de Padrão em Texto

Projeto prático desenvolvido para a disciplina **Complexidade de Algoritmos**, com foco na implementação, análise e comparação de diferentes algoritmos de busca de padrões em texto, utilizando a linguagem C.

O objetivo é identificar quantas vezes um determinado padrão aparece dentro de um texto, considerando também as ocorrências sobrepostas.

## Integrantes

- **Nycolas:** implementação inicial (v0 e v1), análise de complexidade e integração.
- **Alex:** desenvolvimento das versões v2 e v3.
- **João:** desenvolvimento das versões v4 e v5.
- **Arthur:** desenvolvimento da versão v6 (KMP).

## Versões implementadas

O projeto possui sete versões integradas, que utilizam diferentes estratégias para localizar padrões em textos.

| Versão | Algoritmo / Estratégia | Descrição |
|---|---|---|
| v0 | Busca ingênua | Verifica o padrão em todas as posições possíveis do texto. |
| v1 | Busca ingênua otimizada | Limita a busca às posições em que o padrão cabe completamente no texto. |
| v2 | Parada antecipada | Interrompe a comparação de uma posição assim que encontra uma divergência. |
| v3 | Comparação da direita para a esquerda | Realiza as comparações começando pelo último caractere do padrão. |
| v4 | Boyer-Moore-Horspool | Utiliza uma tabela de deslocamentos para avançar mais posições durante a busca. |
| v5 | Quick Search (Sunday) | Utiliza o caractere seguinte à janela atual para determinar o deslocamento. |
| v6 | Knuth-Morris-Pratt (KMP) | Utiliza uma tabela de prefixos para evitar comparações desnecessárias. |

Todas as versões são comparadas considerando a quantidade de ocorrências encontradas, as comparações contabilizadas e o tempo de execução.

## Requisitos

- Windows, Linux ou macOS.
- Compilador GCC com suporte ao padrão C11.

No Windows, uma opção para instalar o GCC é utilizar o [MSYS2](https://www.msys2.org/).

## Compilação e execução

### Windows (PowerShell)

Compile a implementação integrada:

```powershell
gcc -std=c11 -Wall -Wextra -pedantic busca_padrao_nycolas_integrado_v0_v6.c -o integracao.exe
```

Execute:

```powershell
.\integracao.exe
```

### Linux

Compile:

```bash
gcc -std=c11 -Wall -Wextra -pedantic busca_padrao_nycolas_integrado_v0_v6.c -o integracao
```

Execute:

```bash
./integracao
```

## Testes de equivalência

A implementação integrada realiza testes para verificar se todas as sete versões encontram a mesma quantidade de ocorrências.

São considerados casos como:

- Ocorrências sobrepostas.
- Padrões inexistentes no texto.
- Padrões maiores que o texto.
- Padrões vazios.
- Texto e padrão vazios.
- Textos com caracteres repetidos.
- Diferentes combinações de caracteres.

Além dos casos definidos manualmente, são executados **1.000 testes aleatórios de equivalência** entre as versões.

## Experimentos de desempenho

Os experimentos têm como objetivo comparar o comportamento dos algoritmos em diferentes cenários e tamanhos de entrada.

### Cenários utilizados

- `favoravel_v2`: cenário elaborado para observar o comportamento da estratégia v2.
- `favoravel_v3`: cenário elaborado para observar o comportamento da estratégia v3.
- `correspondencia`: cenário com correspondências entre texto e padrão.

### Tamanhos de entrada

São utilizados oito tamanhos de texto:

`1000`, `2000`, `4000`, `8000`, `16000`, `32000`, `64000` e `128000`.

Cada experimento é executado cinco vezes, utilizando a mediana dos resultados para reduzir a influência de variações pontuais.

### Métricas analisadas

- **Comparações:** quantidade de comparações de caracteres contabilizadas durante a execução.
- **Tempo de execução:** tempo medido por meio da função `clock()` da biblioteca padrão do C.

Na versão KMP, a contagem também considera as comparações realizadas durante a construção da tabela de prefixos. Essa diferença deve ser considerada ao interpretar os resultados entre os algoritmos.

## Resultados

Os dados dos experimentos são armazenados no arquivo `resultados.csv`.

O arquivo reúne os resultados das versões, tamanhos de entrada e cenários utilizados, permitindo comparar a quantidade de comparações e o tempo de execução.

Os gráficos e análises complementares estão disponíveis nos arquivos de documentação do projeto.

## Estrutura do projeto

- `busca_padrao_nycolas.c`: implementação inicial das versões v0 e v1.
- `busca_padrao_nycolas_integrado_v0_v6.c`: implementação integrada das versões v0 a v6, testes e experimentos.
- `resultados.csv`: dados dos experimentos.
- `README.md`: documentação geral do projeto.

## Repositório

[GitHub — busca-padrao-texto](https://github.com/v3sp1n3/busca-padrao-texto)