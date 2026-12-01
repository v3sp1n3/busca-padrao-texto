# Análise das versões V4 e V5 — Busca de padrões em texto

## Objetivo e escolha dos algoritmos

V2 e V3 comparam o padrão nos dois sentidos e param na primeira divergência, mas ainda testam cada posição candidata do texto. V4 e V5 dão o próximo passo: usam tabelas de deslocamento para pular posições que não podem iniciar uma ocorrência. V4 usa Boyer–Moore–Horspool; V5 usa Quick Search (Sunday). Essa progressão preserva a busca direta por ocorrências e não antecipa a estratégia de prefixos da V6/KMP.

## V4 — Boyer–Moore–Horspool

V4 compara cada janela da direita para a esquerda. Em caso de divergência ou de correspondência, consulta o caractere alinhado ao último caractere do padrão. A tabela registra a distância da ocorrência mais à direita desse caractere no padrão, ignorando a última posição; para caracteres ausentes, o deslocamento é `m`.

O deslocamento mínimo é uma posição, permitindo contar ocorrências sobrepostas. A tabela tem 256 entradas, indexadas com `unsigned char`.

## V5 — Quick Search (Sunday)

V5 compara cada janela da esquerda para a direita. Depois da tentativa, consulta o caractere imediatamente após a janela. A tabela calcula o deslocamento para alinhar a ocorrência mais à direita desse caractere no padrão; se ele não aparecer, o avanço é `m + 1`. A busca só consulta esse caractere quando ele existe no texto.

## Contagem de comparações

O parâmetro `ops` soma uma operação a cada comparação entre caractere do texto e caractere do padrão. A preparação das tabelas percorre caracteres do padrão sem compará-los; portanto, não altera esse contador. A métrica mantém o padrão usado nas versões V0–V3.

## Complexidade

Considere `n` o tamanho do texto, `m` o tamanho do padrão e alfabeto de bytes fixo (256 símbolos).

| Versão | Pré-processamento | Busca no melhor caso | Busca no pior caso | Espaço auxiliar |
|---|---:|---:|---:|---:|
| V4 — Horspool | Θ(m + 256) | Θ(n/m), quando cada tentativa permite salto de `m` | O(n · m) | Θ(256) |
| V5 — Quick Search | Θ(m + 256) | Θ(n/(m + 1)), quando cada tentativa permite salto de `m + 1` | O(n · m) | Θ(256) |

Esses melhores casos descrevem entradas que produzem os maiores saltos em todas as tentativas. Para qualquer entrada, podem existir até `n - m + 1` janelas e cada uma pode comparar até `m` caracteres; por isso o limite geral da busca é O(n · m). A preparação das tabelas é linear em `m`; 256 é constante para bytes.

Para padrão vazio, as funções preservam a semântica já adotada (retornam `n`). Se `m > n`, retornam zero.

## Testes de equivalência

O programa compara V0–V5 em exemplos com sobreposição, divergência, padrão maior que o texto, padrão vazio, texto vazio, padrão unitário e prefixos repetidos. Também executa 1.000 casos aleatórios reproduzíveis com alfabeto `ABC`, confrontando V1–V5 com V0. Qualquer divergência faz o programa terminar com código diferente de zero.

## Limite desta entrega

Os experimentos CSV e gráficos já existentes continuam comparando V0–V3. A atualização experimental de todas as versões deve ocorrer depois da integração da V6, conforme a divisão do projeto.
