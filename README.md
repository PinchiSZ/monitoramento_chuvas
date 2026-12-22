# Monitoramento de chuvas por bairro

<img src="https://flagcdn.com/w20/br.png" width="16" height="11" alt="BR"> **PT** &nbsp;·&nbsp; <img src="https://flagcdn.com/w20/gb.png" width="16" height="11" alt="GB"> [EN-GB](README.en-GB.md)

# 🌧️ Monitoramento de chuvas por bairro

Programa em C que registra a chuva diária (mm) de 4 bairros durante 7 dias e gera um resumo do período.

Projeto desenvolvido na **Experiência Prática III** da disciplina de Algoritmos e Pensamento Computacional.

## Funcionalidades

- Entrada de dados com validação (de 0 a 300 mm, com vírgula ou ponto)
- Total e média de chuva por bairro
- Identificação do bairro mais afetado e do dia mais chuvoso
- Classificação diária da chuva
- Heatmap de intensidade no terminal (bônus)

| Classificação | Chuva (mm) |
|---|---|
| Sem chuva | 0 |
| Fraca | acima de 0 e abaixo de 5 |
| Moderada | de 5 a 25 |
| Forte | acima de 25 |

## Como executar

Com GCC:

```bash
gcc -std=c99 -Wall -Wextra main.c -o chuvas
./chuvas
```

Com CMake (3.10 ou superior):

```bash
mkdir build
cd build
cmake ..
cmake --build .
./monitoramento_chuvas
```

No Windows, o executável tem a extensão `.exe` e, com o Visual Studio, fica na pasta `Debug`. Se os acentos aparecerem errados, execute `chcp 65001` antes do programa.

## Sobre o projeto

Projeto acadêmico criado para treinar **modelagem de dados**: como representar dias, bairros e medições em vetores e matrizes. Não usa banco de dados.

## Estrutura

```
.
├── main.c
├── CMakeLists.txt
├── .gitignore
├── README.md
└── README.en-GB.md
```

## Decisões de implementação

- Matriz `chuva[DIAS][BAIRROS]`: cada linha é um dia e cada coluna é um bairro.
- Constantes (`#define`) para as dimensões e os limites.
- Funções separadas para entrada, cálculo e exibição.
- A classificação é calculada na exibição, sem uma matriz extra.
- Em caso de empate, vale o primeiro bairro ou dia encontrado.

## Saída parcial esperada

Entrada: em todos os dias, exceto o 3, informe `10`, `2`, `0` e `4` (Centro, Norte, Sul e Leste). No dia 3, informe `30`, `20`, `5` e `15`.

```
========== RESUMO POR BAIRRO ==========
Bairro        Total (mm)    Média (mm)
Centro        90.00         12.86
Norte         32.00         4.57
Sul           5.00          0.71
Leste         39.00         5.57

Bairro mais afetado: Centro (90.00 mm no período)
Dia mais chuvoso:    dia 3 (70.00 mm somados em todos os bairros)
```

## O que aprendi

- Organizar dados relacionados em uma matriz e percorrê-la por linhas ou colunas.
- Zerar acumuladores no momento certo para não misturar resultados.
- Validar a entrada antes de processar os dados.
- Dividir o programa em funções com responsabilidades claras.

## Conceitos praticados

- Matrizes e vetores
- Laços aninhados
- Funções e passagem de parâmetros
- Validação de entrada com `fgets` e `strtod`
- Busca do maior valor
- C99 standard (ISO/IEC 9899:1999)
- CMake documentation: https://cmake.org/documentation/
