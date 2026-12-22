# Rain monitoring by neighbourhood

<img src="https://flagcdn.com/w20/br.png" width="16" height="11" alt="BR"> [PT](README.md) &nbsp;·&nbsp; <img src="https://flagcdn.com/w20/gb.png" width="16" height="11" alt="GB"> **EN-GB**

A C program that reads a rain matrix (7 days × 4 neighbourhoods), computes totals and averages per neighbourhood, finds the wettest day and the most affected neighbourhood, and prints tables, a classification and a terminal heatmap.

Coursework for Algorithms and Computational Thinking (Practical Experience III).

## What the program does

- reads `chuva[7][4]` with range validation (0 to 300 mm) and accepts comma or dot as decimal separator
- sums the days for each neighbourhood and computes the period average
- finds the neighbourhood with the highest accumulated total and the day with the highest sum across neighbourhoods
- prints the daily rain table, the daily classification, the per-neighbourhood summary and an intensity heatmap (bonus)

Classification: 0 mm no rain; below 5 mm light; 5 to 25 mm moderate; above 25 mm heavy.

## Build

With GCC:

```bash
gcc -std=c99 -Wall -Wextra main.c -o chuvas
```

With CMake:

```bash
cmake -S . -B build
cmake --build build
```

## Run

```bash
./chuvas
```

The program prompts day by day, neighbourhood by neighbourhood. Example input (7 days × 4 neighbourhoods):

```text
Dia 1 - Centro (mm): 12,5
Dia 1 - Norte (mm): 0
Dia 1 - Sul (mm): 3.2
Dia 1 - Leste (mm): 28
...
```

Partial expected output:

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

## Structure

```text
.
├── CMakeLists.txt
├── main.c
├── .gitignore
├── README.md
└── README.en-GB.md
```

## Implementation notes

- input uses `fgets` and discards the remainder of the line when the buffer overflows, so reads do not mix
- `textoParaReal` accepts comma and dot and rejects text that is not a valid number
- max comparison is strict (`>`), so ties keep the first index found
- the heatmap uses a 10-character ramp (` .:-=+*#%@`) scaled by the matrix maximum; any rain above zero appears at least as `.`

## Limitations

- the classification thresholds (5 mm and 25 mm) are a didactic proposal, not a meteorological standard
- the program does not persist data; the matrix lives in memory during the run
- no automated tests; validation is by manual execution
- the heatmap assumes a terminal wide enough for 4 columns of 14 characters

## References

- C99 standard (ISO/IEC 9899:1999)
- CMake documentation: https://cmake.org/documentation/
