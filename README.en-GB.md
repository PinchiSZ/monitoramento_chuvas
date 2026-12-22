# Rain monitoring by neighbourhood

<img src="https://flagcdn.com/w20/br.png" width="16" height="11" alt="BR"> [PT](README.md) &nbsp;·&nbsp; <img src="https://flagcdn.com/w20/gb.png" width="16" height="11" alt="GB"> **EN-GB**

# 🌧️ Neighbourhood rainfall monitoring

A C program that records daily rainfall (mm) for 4 neighbourhoods over 7 days and produces a summary of the period.

This project was developed for **Practical Experience III** of the Algorithms and Computational Thinking module.

The program's interface is in Portuguese.

## Features

- Validated data entry (0 to 300 mm, with a comma or a full stop)
- Total and average rainfall per neighbourhood
- Identification of the worst-affected neighbourhood and the rainiest day
- Daily rainfall classification
- Intensity heatmap in the terminal (bonus)

| Classification | Rainfall (mm) |
|---|---|
| No rain | 0 |
| Light | above 0 and below 5 |
| Moderate | 5 to 25 |
| Heavy | above 25 |

## How to run it

With GCC:

```bash
gcc -std=c99 -Wall -Wextra main.c -o chuvas
./chuvas
```

With CMake (3.10 or later):

```bash
mkdir build
cd build
cmake ..
cmake --build .
./monitoramento_chuvas
```

On Windows, the executable has the `.exe` extension and, with Visual Studio, is placed in the `Debug` folder. If accented characters display incorrectly, run `chcp 65001` before the program.

## About the project

An academic project created to practise **data modelling**: how to represent days, neighbourhoods and measurements in arrays and matrices. It does not use a database.

## Structure

```
.
├── main.c
├── CMakeLists.txt
├── .gitignore
├── README.md
└── README.en-GB.md
```

## Implementation decisions

- A `chuva[DIAS][BAIRROS]` matrix: each row is a day and each column is a neighbourhood.
- Constants (`#define`) for dimensions and limits.
- Separate functions for input, calculation and display.
- Classifications are worked out at display time, with no extra matrix.
- In a tie, the first neighbourhood or day found is chosen.

## Expected partial output

Input: on every day except day 3, enter `10`, `2`, `0` and `4` (Centro, Norte, Sul and Leste). On day 3, enter `30`, `20`, `5` and `15`.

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

## What I learnt

- Organising related data in a matrix and traversing it by rows or columns.
- Resetting accumulators at the right time so results do not mix.
- Validating input before processing data.
- Splitting a program into functions with clear responsibilities.

## Concepts practised

- Two-dimensional and one-dimensional arrays
- Nested loops
- Functions and parameter passing
- Input validation with `fgets` and `strtod`
- Finding the maximum value
## References

- C99 standard (ISO/IEC 9899:1999)
- CMake documentation: https://cmake.org/documentation/
