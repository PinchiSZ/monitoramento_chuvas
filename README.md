# Monitoramento de chuvas por bairro

<img src="https://flagcdn.com/w20/br.png" width="16" height="11" alt="BR"> **PT** &nbsp;·&nbsp; <img src="https://flagcdn.com/w20/gb.png" width="16" height="11" alt="GB"> [EN-GB](README.en-GB.md)

Programa em C que lê uma matriz de chuva (7 dias × 4 bairros), calcula totais e médias por bairro, identifica o dia mais chuvoso e o bairro mais afetado e exibe tabelas, classificação e um heatmap no terminal.

Trabalho da disciplina Algoritmos e Pensamento Computacional (Experiência Prática III).

## O que o programa faz

- lê `chuva[7][4]` com validação de faixa (0 a 300 mm) e aceita vírgula ou ponto como separador decimal
- soma os dias de cada bairro e calcula a média do período
- encontra o bairro com maior total acumulado e o dia com maior soma entre os bairros
- exibe a tabela de chuva diária, a classificação por dia, o resumo por bairro e um heatmap de intensidade (bônus)

Classificação usada: 0 mm sem chuva; abaixo de 5 mm fraca; de 5 a 25 mm moderada; acima de 25 mm forte.

## Compilação

Com GCC:

```bash
gcc -std=c99 -Wall -Wextra main.c -o chuvas
```

Com CMake:

```bash
cmake -S . -B build
cmake --build build
```

## Execução

```bash
./chuvas
```

O programa pede os valores dia a dia, bairro a bairro. Exemplo de entrada (7 dias × 4 bairros):

```text
Dia 1 - Centro (mm): 12,5
Dia 1 - Norte (mm): 0
Dia 1 - Sul (mm): 3.2
Dia 1 - Leste (mm): 28
...
```

Saída parcial esperada:

```text
========== CHUVA DIÁRIA (mm) ==========
Dia     Centro        Norte         Sul           Leste
1       12.50         0.00          3.20          28.00
...

========== RESUMO POR BAIRRO ==========
Bairro        Total (mm)    Média (mm)
Centro        ...
Norte         ...
Sul           ...
Leste         ...

Bairro mais afetado: ...
Dia mais chuvoso:    dia ... (... mm somados em todos os bairros)

========== HEATMAP DE INTENSIDADE (bônus) ==========
...
```

## Estrutura

```text
.
├── CMakeLists.txt
├── main.c
├── .gitignore
├── README.md
└── README.en-GB.md
```

## Decisões de implementação

- a leitura usa `fgets` e descarta o resto da linha quando o buffer estoura, para não misturar entradas
- `textoParaReal` aceita vírgula e ponto e rejeita texto que não seja número inteiro válido
- a comparação de máximo é estrita (`>`), então em caso de empate fica o primeiro índice encontrado
- o heatmap usa uma rampa de 10 caracteres (` .:-=+*#%@`) escalada pelo maior valor da matriz; qualquer chuva maior que zero aparece pelo menos como `.`

## Limitações

- os limites da classificação (5 mm e 25 mm) são uma proposta didática, não uma norma meteorológica
- o programa não persiste dados; a matriz existe só em memória durante a execução
- sem testes automatizados; a validação é feita por execução manual
- o heatmap assume terminal com largura suficiente para 4 colunas de 14 caracteres

## Referências

- C99 standard (ISO/IEC 9899:1999)
- CMake documentation: https://cmake.org/documentation/
