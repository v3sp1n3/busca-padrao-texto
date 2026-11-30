# Análise das versões V2 e V3 — Busca de Padrões em Texto

## 1. Objetivo

Este documento apresenta as alterações implementadas nas versões V2 e V3 do algoritmo de busca de padrões em texto, além dos experimentos realizados para comparar seu comportamento.

O objetivo foi reduzir a quantidade de comparações entre caracteres por meio da interrupção antecipada das comparações quando ocorre uma divergência.

## 2. Versão V2 — Comparação da esquerda para a direita

A versão V2 percorre o padrão da esquerda para a direita.

A principal alteração em relação à V1 é a interrupção do laço interno assim que dois caracteres são diferentes.

Quando ocorre uma divergência, não há necessidade de continuar comparando os demais caracteres daquela posição do texto.

**Comportamento:**

- Inicia a comparação pelo primeiro caractere do padrão.
- Avança enquanto os caracteres forem iguais.
- Interrompe a comparação ao encontrar uma divergência.
- Registra uma ocorrência quando todos os caracteres correspondem.

Essa alteração evita comparações desnecessárias, principalmente quando a divergência ocorre no início do padrão.

## 3. Versão V3 — Comparação da direita para a esquerda

A versão V3 utiliza a mesma estratégia de interrupção antecipada da V2, mas altera a direção da comparação.

O algoritmo começa pelo último caractere do padrão e segue em direção ao primeiro.

**Comportamento:**

- Inicia a comparação pelo último caractere do padrão.
- Retrocede enquanto os caracteres forem iguais.
- Interrompe a comparação ao encontrar uma divergência.
- Registra uma ocorrência quando todos os caracteres correspondem.

Essa estratégia tende a ser vantajosa quando a divergência ocorre próximo ao final do padrão.

## 4. Comparação entre V2 e V3

As duas versões possuem a mesma finalidade e preservam o resultado da busca. A diferença está na ordem em que os caracteres são comparados.

| Característica         | V2                    | V3                    |
| ---------------------- | --------------------- | --------------------- |
| Direção                | Esquerda para direita | Direita para esquerda |
| Interrupção antecipada | Sim                   | Sim                   |
| Melhor cenário testado | Divergência no início | Divergência no final  |
| Pior caso              | Θ(n × m)              | Θ(n × m)              |

As versões não possuem uma superioridade absoluta. O desempenho depende da distribuição dos caracteres e da posição em que ocorrem as divergências.

## 5. Metodologia dos experimentos

Foram utilizados os seguintes parâmetros:

- Oito tamanhos de texto: 1.000, 2.000, 4.000, 8.000, 16.000, 32.000, 64.000 e 128.000 caracteres.
- Padrão com 64 caracteres.
- Cinco repetições para cada versão e cenário.
- Mediana dos tempos e das contagens de comparações.
- Medição de tempo com a função `clock()` da biblioteca padrão de C.

Foram definidos três cenários:

### 5.1. Cenário favorável à V3

O texto é preenchido com caracteres `A`, enquanto o padrão contém 63 caracteres `A` seguidos de `B`.

Como a divergência está no último caractere, a V3 consegue interromper a comparação após uma única comparação por posição válida.

### 5.2. Cenário favorável à V2

O texto é preenchido com caracteres `A`, enquanto o padrão começa com `B`, seguido de 63 caracteres `A`.

Como a divergência está no primeiro caractere, a V2 consegue interromper a comparação após uma única comparação por posição válida.

### 5.3. Cenário de correspondência completa

Tanto o texto quanto o padrão são preenchidos com caracteres `A`.

Nesse cenário, todas as comparações necessárias são realizadas, pois não existe divergência.

## 6. Resultados dos experimentos

Com tamanho de texto igual a 1.000 caracteres, foram obtidos os seguintes resultados:

| Cenário                  | V2 — Comparações | V3 — Comparações |
| ------------------------ | ---------------: | ---------------: |
| Favorável à V3           |           59.968 |              937 |
| Favorável à V2           |              937 |           59.968 |
| Correspondência completa |           59.968 |           59.968 |

Os resultados demonstram que a direção da comparação influencia diretamente a quantidade de operações realizadas.

No cenário favorável à V3, a versão V3 realiza muito menos comparações. No cenário favorável à V2, ocorre o comportamento inverso.

Na correspondência completa, as duas versões realizam a mesma quantidade de comparações.

Com o aumento do tamanho do texto, essa diferença também cresce. Para o tamanho de 128.000 caracteres:

| Cenário                  | V2 — Comparações | V3 — Comparações |
| ------------------------ | ---------------: | ---------------: |
| Favorável à V3           |        8.187.968 |          127.937 |
| Favorável à V2           |          127.937 |        8.187.968 |
| Correspondência completa |        8.187.968 |        8.187.968 |

## 7. Análise da complexidade

Considerando:

- `n`: tamanho do texto;
- `m`: tamanho do padrão.

As versões V2 e V3 percorrem as posições válidas do texto e realizam comparações até encontrar uma divergência ou completar o padrão.

**Melhor cenário:** quando a primeira comparação realizada em cada posição já encontra uma divergência, o algoritmo realiza uma comparação por posição candidata. Nos cenários construídos, isso resulta em Θ(n) comparações, considerando o padrão de tamanho fixo utilizado nos experimentos.

**Pior cenário:** quando todas as comparações precisam ser realizadas em cada posição candidata, a quantidade de comparações pode chegar a Θ(n × m).

Portanto, as versões V2 e V3 continuam possuindo complexidade de pior caso Θ(n × m). A melhoria está na redução de comparações em cenários específicos, e não na alteração da complexidade assintótica de pior caso.

## 8. Observações sobre a medição de tempo

Os tempos foram medidos utilizando `clock()`, com lotes de execuções de pelo menos 0,1 segundo e cinco amostras por versão e cenário.

A medição inclui o custo da instrumentação utilizada para contar comparações. Por isso, os tempos representam o desempenho do algoritmo instrumentado, e não necessariamente o tempo de uma versão sem contadores.

Pequenas variações entre os tempos são esperadas devido às condições de execução do computador.

A análise das comparações entre caracteres é utilizada como uma métrica complementar, pois permite observar diretamente o efeito da interrupção antecipada.

## 9. Arquivos produzidos

- `busca_padrao_nycolas.c`: implementação dos algoritmos e experimentos.
- `resultados.csv`: resultados das medições, contendo 96 registros.
- `gerar_graficos.py`: script auxiliar para geração dos gráficos.
- `graficos/`: diretório com os seis gráficos gerados.

## 10. Conclusão

As versões V2 e V3 demonstraram que a interrupção antecipada das comparações pode reduzir significativamente o trabalho realizado pelo algoritmo.

A V2 apresenta vantagem quando a divergência está no início do padrão, enquanto a V3 apresenta vantagem quando a divergência está no final.

Os experimentos também demonstraram que, em situações de correspondência completa, as duas versões realizam a mesma quantidade de comparações.

Assim, a escolha da direção de comparação influencia o desempenho prático, embora ambas mantenham a mesma complexidade de pior caso.

**Responsabilidade desta etapa:** implementação e análise das versões V2 e V3, experimentos, contagem de comparações, medições de tempo e geração dos gráficos.
