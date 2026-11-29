# Busca de Padrão em Texto

Projeto prático da disciplina **Complexidade de Algoritmos**, com foco na análise, refatoração, validação e comparação de algoritmos clássicos.

O objetivo é contar quantas vezes um padrão aparece dentro de um texto, **incluindo ocorrências sobrepostas**.

## Integrantes

- **Nycolas** — implementação inicial (`v0` e `v1`), análise de complexidade e organização do projeto.
- **Alex** — refatorações previstas: `v2` e `v3`.
- **João** — refatorações previstas: `v4` e `v5`.
- **Arthur** — refatoração prevista com KMP (`v6`).

> A divisão acima representa o planejamento atual do grupo e pode ser ajustada em conjunto.

## Estado atual do projeto

O código está sendo desenvolvido em C e, até o momento, contém duas versões:

| Versão | Descrição | Complexidade assintótica |
|---|---|---|
| `v0` | Implementação original fornecida pelo professor. Percorre todas as posições do texto e verifica os caracteres do padrão. | `Θ(n · m)` |
| `v1` | Limita a busca às posições em que o padrão cabe completamente no texto, removendo a verificação de limite de cada caractere. | `Θ((n - m + 1) · m)`, para `1 ≤ m ≤ n` |

Em que:

- `n` é o tamanho do texto;
- `m` é o tamanho do padrão.

A `v1` mantém a contagem de ocorrências sobrepostas. Para padrão vazio, também preserva o comportamento da implementação original.

## Documentação

A análise inicial das versões `v0` e `v1` está disponível no documento:

- [Análise de complexidade — versões v0 e v1](analise_complexidade_v0_v1_nycolas.docx)

O documento reúne a descrição das versões, a contagem de operações primitivas e a análise de complexidade desenvolvida para esta etapa do projeto.

## Estrutura atual

```text
busca-padrao-texto/
├── .gitignore
├── README.md
├── analise_complexidade_v0_v1_nycolas.docx
└── busca_padrao_nycolas.c
```

## Requisitos

- Windows, Linux ou macOS;
- compilador GCC com suporte a C11.

No Windows, uma opção para instalar o GCC é utilizar o [MSYS2](https://www.msys2.org/) com o pacote `mingw-w64-ucrt-x86_64-gcc`.

## Como compilar e executar

### Windows (PowerShell)

No terminal, entre na pasta do projeto e compile:

```powershell
gcc -std=c11 -Wall -Wextra -pedantic busca_padrao_nycolas.c -o busca.exe
```

Execute o programa:

```powershell
.\busca.exe
```

### Linux ou macOS

Compile:

```bash
gcc -std=c11 -Wall -Wextra -pedantic busca_padrao_nycolas.c -o busca
```

Execute:

```bash
./busca
```

## Testes disponíveis atualmente

O programa compara os resultados das versões `v0` e `v1` nos seguintes casos:

| Texto | Padrão | Resultado esperado |
|---|---|---:|
| `ABABABA` | `ABA` | 3 |
| `AAAAAA` | `AAA` | 4 |
| `AAAAA` | `AAAAB` | 0 |
| `ABC` | `ABCD` | 0 |
| `ABC` | padrão vazio | 3 |

Os dois primeiros casos verificam ocorrências sobrepostas. Os demais cobrem ausência de ocorrência, padrão maior que o texto e padrão vazio.

A saída indica `OK` quando as duas versões retornam o mesmo resultado e `DIVERGENTE` quando os resultados são diferentes.

**Importante:** esses são testes iniciais de exemplos. Eles não substituem os testes automatizados com pelo menos 1.000 entradas aleatórias e casos de borda exigidos no projeto.

## Próximas etapas

- [x] Implementar as versões iniciais `v0` e `v1`.
- [x] Documentar a análise de complexidade das versões `v0` e `v1`.
- [ ] Implementar e analisar as versões `v2` a `v6`.
- [ ] Criar testes automatizados de equivalência entre todas as versões, incluindo pelo menos 1.000 entradas aleatórias e casos de borda.
- [ ] Adicionar contador de operações primitivas e conferir os resultados com as funções de contagem.
- [ ] Medir o tempo de execução com pelo menos oito tamanhos de entrada e cinco repetições por tamanho, utilizando a mediana.
- [ ] Gerar os gráficos de desempenho e a comparação entre tempo e função de contagem.
- [ ] Finalizar o relatório em PDF e a apresentação.

## Repositório

[https://github.com/v3sp1n3/busca-padrao-texto](https://github.com/v3sp1n3/busca-padrao-texto)
