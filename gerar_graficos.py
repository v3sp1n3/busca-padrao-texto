
import csv
import os
import matplotlib.pyplot as plt

ARQUIVO_CSV = "resultados.csv"
PASTA_GRAFICOS = "graficos"

VERSOES = ["v0", "v1", "v2", "v3"]

CENARIOS = {
    "favoravel_v3": "Cenario favoravel a V3",
    "favoravel_v2": "Cenario favoravel a V2",
    "correspondencia": "Cenario de correspondencia completa"
}


def carregar_resultados():
    if not os.path.exists(ARQUIVO_CSV):
        raise FileNotFoundError(
            f"Arquivo {ARQUIVO_CSV} nao encontrado. "
            "Execute primeiro o programa em C."
        )

    resultados = []

    with open(ARQUIVO_CSV, "r", newline="", encoding="utf-8") as arquivo:
        leitor = csv.DictReader(arquivo)

        colunas_necessarias = {
            "tamanho",
            "cenario",
            "versao",
            "mediana_comparacoes",
            "mediana_tempo_ms"
        }

        if not leitor.fieldnames or not colunas_necessarias.issubset(
            set(leitor.fieldnames)
        ):
            raise ValueError("O CSV nao possui as colunas esperadas.")

        for linha in leitor:
            resultados.append({
                "tamanho": int(linha["tamanho"]),
                "cenario": linha["cenario"],
                "versao": linha["versao"],
                "comparacoes": int(linha["mediana_comparacoes"]),
                "tempo": float(linha["mediana_tempo_ms"])
            })

    if not resultados:
        raise ValueError("O arquivo CSV esta vazio.")

    return resultados


def gerar_grafico(resultados, cenario, titulo, campo, eixo_y, nome_arquivo):
    plt.figure(figsize=(10, 6))

    dados_cenario = [
        item for item in resultados
        if item["cenario"] == cenario
    ]

    if not dados_cenario:
        print(f"Aviso: nenhum dado encontrado para {cenario}.")
        plt.close()
        return

    for versao in VERSOES:
        dados_versao = sorted(
            [
                item for item in dados_cenario
                if item["versao"] == versao
            ],
            key=lambda item: item["tamanho"]
        )

        if not dados_versao:
            continue

        tamanhos = [item["tamanho"] for item in dados_versao]
        valores = [item[campo] for item in dados_versao]

        plt.plot(
            tamanhos,
            valores,
            marker="o",
            linewidth=2,
            label=versao.upper()
        )

    plt.title(titulo)
    plt.xlabel("Tamanho do texto (n)")
    plt.ylabel(eixo_y)
    plt.legend(title="Versoes")
    plt.grid(True, linestyle="--", alpha=0.5)
    plt.tight_layout()

    caminho = os.path.join(PASTA_GRAFICOS, nome_arquivo)
    plt.savefig(caminho, dpi=300)
    plt.close()

    print(f"Grafico gerado: {caminho}")


def main():
    os.makedirs(PASTA_GRAFICOS, exist_ok=True)

    resultados = carregar_resultados()

    print("===== GERACAO DE GRAFICOS =====")
    print(f"Registros carregados: {len(resultados)}")

    for cenario, descricao in CENARIOS.items():
        gerar_grafico(
            resultados,
            cenario,
            f"Comparacao de comparacoes - {descricao}",
            "comparacoes",
            "Numero de comparacoes de caracteres",
            f"comparacoes_{cenario}.png"
        )

        gerar_grafico(
            resultados,
            cenario,
            f"Comparacao de tempo - {descricao}",
            "tempo",
            "Tempo mediano (ms)",
            f"tempo_{cenario}.png"
        )

    print("\nProcesso concluido!")
    print(f"Os graficos estao na pasta: {PASTA_GRAFICOS}")


if __name__ == "__main__":
    main()
