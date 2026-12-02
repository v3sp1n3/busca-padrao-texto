# Busca de Padrão em Texto

Projeto prático da disciplina **Complexidade de Algoritmos**, com foco na implementação, refatoração, validação e comparação de algoritmos de busca de padrões em texto.

O objetivo é contar quantas vezes um padrão aparece dentro de um texto, incluindo ocorrências sobrepostas.

## Integrantes

- **Nycolas** — implementação inicial (v0 e v1), análise de complexidade e integração.
- **Alex** — desenvolvimento das versões v2 e v3.
- **João** — desenvolvimento das versões v4 e v5.
- **Arthur** — desenvolvimento da versão v6 (KMP).

## Versões implementadas

O projeto possui sete versões integradas:

| Versão | Descrição |
|---|---|
| `v0` | Implementação original de busca de padrão. |
| `v1` | Otimização dos limites de busca, evitando verificações desnecessárias. |
| `v2` | Refatoração e otimização da busca. |
| `v3` | Refatoração e otimização da busca. |
| `v4` | Algoritmo Boyer-Moore-Horspool. |
| `v5` | Algoritmo Quick Search. |
| `v6` | Algoritmo Knuth-Morris-Pratt (KMP). |

As versões são comparadas quanto à quantidade de ocorrências, número de comparações e tempo de execução.

## Compilação e execução

É necessário possuir um compilador GCC com suporte ao padrão C11.

### Windows (PowerShell)

Compile:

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

O programa realiza testes para verificar se todas as versões retornam a mesma quantidade de ocorrências.

São utilizados:

- Casos com ocorrências sobrepostas.
- Casos sem correspondência.
- Padrões maiores que o texto.
- Padrões vazios.
- Texto e padrão vazios.
- Casos com apenas um caractere.
- Testes adicionais com diferentes combinações de caracteres.

Também são executados **1.000 testes aleatórios** para verificar a equivalência entre as sete versões.

## Experimentos de desempenho

Os experimentos comparam as versões utilizando três cenários:

- `favoravel_v2`
- `favoravel_v3`
- `correspondencia`

São utilizados oito tamanhos de entrada:

`1000`, `2000`, `4000`, `8000`, `16000`, `32000`, `64000` e `128000`.

Cada experimento utiliza cinco repetições, com apresentação da mediana do número de comparações e do tempo de execução.

Os resultados são exportados para o arquivo:

`resultados.csv`

## Estrutura do projeto

```text
busca-padrao-texto/
├── .gitignore
├── README.md
├── busca_padrao_nycolas.c
├── busca_padrao_nycolas_integrado_v0_v6.c
├── resultados.csv
└── analise_complexidade_v0_v1_nycolas.docx
```

## Requisitos

- Windows, Linux ou macOS.
- GCC com suporte a C11.

No Windows, o GCC pode ser instalado por meio do [MSYS2](https://www.msys2.org/).

## Repositório

[GitHub - busca-padrao-texto](https://github.com/v3sp1n3/busca-padrao-texto)