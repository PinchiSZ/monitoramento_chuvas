/*
 * Monitoramento de chuvas por bairro
 * Experiência Prática III - Algoritmos e Pensamento Computacional
 *
 * Lê uma matriz chuva[DIAS][BAIRROS] com os mm de chuva de cada bairro em
 * cada dia, calcula totais e médias por bairro, encontra o dia mais chuvoso
 * e o bairro mais afetado, e exibe tabelas, resumo e um heatmap (bônus).
 *
 * Compilar: gcc -std=c99 -Wall -Wextra chuvas.c -o chuvas
 */

#include <stdio.h>
#include <stdlib.h>   /* strtod */
#include <string.h>   /* strcspn */
#include <ctype.h>    /* isspace */

/* ---------- Constantes ---------- */

#define DIAS        7       /* período analisado: linhas da matriz */
#define BAIRROS     4       /* bairros monitorados: colunas da matriz */
#define TAM_NOME    30      /* tamanho máximo do nome de cada bairro */
#define TAM_LINHA   64      /* buffer para a leitura de cada entrada */
#define CHUVA_MIN   0.0     /* mm: valor mínimo aceito */
#define CHUVA_MAX   300.0   /* mm: limite de sanidade para uma medição diária */

/* ---------- Entrada de dados ---------- */

/* Lê uma linha inteira com fgets e remove o '\n'.
   Se a linha for maior que o buffer, descarta o resto para não
   misturar com a próxima leitura. Retorna 0 se a entrada acabou. */
static int lerLinha(char *linha, int tam) {
    size_t n;
    int c;

    if (fgets(linha, tam, stdin) == NULL) {
        return 0;
    }

    n = strcspn(linha, "\n");
    if (linha[n] == '\n') {
        linha[n] = '\0';
    } else {
        while ((c = getchar()) != '\n' && c != EOF) {
            ;
        }
    }
    return 1;
}

/* Converte texto em real. Aceita vírgula ou ponto como separador decimal.
   Retorna 1 somente se o texto inteiro for um número válido. */
static int textoParaReal(char *texto, double *resultado) {
    char *fim;
    char *p;
    double v;

    for (p = texto; *p != '\0'; p++) {
        if (*p == ',') {
            *p = '.';
        }
    }

    v = strtod(texto, &fim);
    while (isspace((unsigned char)*fim)) {
        fim++;
    }
    if (fim == texto || *fim != '\0') {
        return 0;
    }
    *resultado = v;
    return 1;
}

/* Pede um real até que ele esteja dentro de [min, max].
   Entradas inválidas são rejeitadas e o mesmo campo é pedido de novo.
   Retorna 0 se a entrada acabar antes de um valor válido. */
static int lerRealNaFaixa(const char *rotulo, double min, double max, double *valor) {
    char linha[TAM_LINHA];
    double v;

    for (;;) {
        printf("%s", rotulo);
        if (!lerLinha(linha, TAM_LINHA)) {
            return 0;
        }

        if (!textoParaReal(linha, &v)) {
            printf("  Erro: digite um número válido (ex.: 12,5).\n");
        } else if (!(v >= min && v <= max)) {   /* também rejeita NaN e inf */
            printf("  Erro: o valor deve estar entre %.2f e %.2f.\n", min, max);
        } else {
            *valor = v;
            return 1;
        }
    }
}

/* Preenche a matriz dia por dia (linha) e bairro por bairro (coluna).
   Retorna 0 se a entrada acabar antes da coleta completa. */
static int lerDados(double chuva[DIAS][BAIRROS], char nomes[BAIRROS][TAM_NOME]) {
    int i, j;
    char rotulo[TAM_NOME + 32];

    printf("\n--- Coleta de dados (%d dias x %d bairros) ---\n", DIAS, BAIRROS);
    printf("Informe os mm de chuva. Use vírgula ou ponto nos decimais.\n\n");

    for (i = 0; i < DIAS; i++) {
        for (j = 0; j < BAIRROS; j++) {
            /* i e j começam em 0, então o usuário vê i + 1 */
            snprintf(rotulo, sizeof rotulo, "Dia %d - %s (mm): ", i + 1, nomes[j]);
            if (!lerRealNaFaixa(rotulo, CHUVA_MIN, CHUVA_MAX, &chuva[i][j])) {
                return 0;
            }
        }
    }

    printf("\nDados registrados com sucesso.\n");
    return 1;
}

/* ---------- Regras de negócio ---------- */

/* Para cada bairro (coluna), soma os dias (linhas) e calcula a média.
   O acumulador é zerado antes de cada coluna para não vazar entre bairros. */
static void calcularTotais(double chuva[DIAS][BAIRROS],
                           double totalBairro[BAIRROS],
                           double mediaBairro[BAIRROS]) {
    int i, j;

    for (j = 0; j < BAIRROS; j++) {
        totalBairro[j] = 0.0;
        for (i = 0; i < DIAS; i++) {
            totalBairro[j] += chuva[i][j];
        }
        mediaBairro[j] = totalBairro[j] / DIAS;   /* double / int = double */
    }
}

/* Encontra o bairro com maior total acumulado e o dia com maior soma de
   chuva entre todos os bairros. A comparação é estrita (>), então em caso
   de empate fica o primeiro índice encontrado. */
static void encontrarExtremos(double chuva[DIAS][BAIRROS],
                              double totalBairro[BAIRROS],
                              int *diaMaisChuvoso,
                              int *bairroMaisAfetado) {
    int i, j;
    double maiorTotalBairro;
    double maiorTotalDia = -1.0;   /* soma de chuva nunca é negativa */
    double somaDia;

    /* busca de máximo em totalBairro, guardando o índice */
    *bairroMaisAfetado = 0;
    maiorTotalBairro = totalBairro[0];
    for (j = 1; j < BAIRROS; j++) {
        if (totalBairro[j] > maiorTotalBairro) {
            maiorTotalBairro = totalBairro[j];
            *bairroMaisAfetado = j;
        }
    }

    /* soma os bairros de cada linha e guarda o índice do maior total */
    *diaMaisChuvoso = 0;
    for (i = 0; i < DIAS; i++) {
        somaDia = 0.0;
        for (j = 0; j < BAIRROS; j++) {
            somaDia += chuva[i][j];
        }
        if (somaDia > maiorTotalDia) {
            maiorTotalDia = somaDia;
            *diaMaisChuvoso = i;
        }
    }
}

/* Faixas de classificação (proposta, ainda a confirmar):
   0 mm: sem chuva | abaixo de 5 mm: fraca | de 5 a 25 mm: moderada
   acima de 25 mm: forte */
static const char *classificarChuva(double mm) {
    if (mm == 0.0) {
        return "sem chuva";
    } else if (mm < 5.0) {
        return "fraca";
    } else if (mm <= 25.0) {
        return "moderada";
    } else {
        return "forte";
    }
}

/* ---------- Interface ---------- */

static void exibirCabecalho(void) {
    printf("==============================================\n");
    printf("     MONITORAMENTO DE CHUVAS POR BAIRRO\n");
    printf("==============================================\n");
    printf("Este programa registra os mm de chuva de cada bairro\n");
    printf("ao longo de %d dias e gera um resumo do período.\n", DIAS);
}

/* Cabeçalho comum às tabelas: coluna do dia e um nome por bairro */
static void imprimirCabecalhoColunas(char nomes[BAIRROS][TAM_NOME]) {
    int j;

    printf("%-8s", "Dia");
    for (j = 0; j < BAIRROS; j++) {
        printf("%-14s", nomes[j]);
    }
    printf("\n");
}

/* Tabela com os valores de chuva. Índice 0 aparece como dia 1. */
static void exibirTabela(double chuva[DIAS][BAIRROS], char nomes[BAIRROS][TAM_NOME]) {
    int i, j;

    printf("\n========== CHUVA DIÁRIA (mm) ==========\n");
    imprimirCabecalhoColunas(nomes);

    for (i = 0; i < DIAS; i++) {
        printf("%-8d", i + 1);
        for (j = 0; j < BAIRROS; j++) {
            printf("%-14.2f", chuva[i][j]);
        }
        printf("\n");
    }
}

/* Tabela com a classificação de cada célula. Calculada na hora da
   exibição, sem guardar uma matriz extra. */
static void exibirClassificacoes(double chuva[DIAS][BAIRROS], char nomes[BAIRROS][TAM_NOME]) {
    int i, j;

    printf("\n========== CLASSIFICAÇÃO POR DIA ==========\n");
    imprimirCabecalhoColunas(nomes);

    for (i = 0; i < DIAS; i++) {
        printf("%-8d", i + 1);
        for (j = 0; j < BAIRROS; j++) {
            printf("%-14s", classificarChuva(chuva[i][j]));
        }
        printf("\n");
    }
}

/* Resumo por bairro e destaques do período */
static void exibirResumo(double chuva[DIAS][BAIRROS],
                         double totalBairro[BAIRROS],
                         double mediaBairro[BAIRROS],
                         char nomes[BAIRROS][TAM_NOME],
                         int diaMaisChuvoso,
                         int bairroMaisAfetado) {
    int j;
    double totalDia = 0.0;

    printf("\n========== RESUMO POR BAIRRO ==========\n");
    printf("%-14s%-14s%-14s\n", "Bairro", "Total (mm)", "Média (mm)");
    for (j = 0; j < BAIRROS; j++) {
        printf("%-14s%-14.2f%-14.2f\n", nomes[j], totalBairro[j], mediaBairro[j]);
    }

    /* soma os bairros do dia mais chuvoso para mostrar o total daquela linha */
    for (j = 0; j < BAIRROS; j++) {
        totalDia += chuva[diaMaisChuvoso][j];
    }

    printf("\nBairro mais afetado: %s (%.2f mm no período)\n",
           nomes[bairroMaisAfetado], totalBairro[bairroMaisAfetado]);
    printf("Dia mais chuvoso:    dia %d (%.2f mm somados em todos os bairros)\n",
           diaMaisChuvoso + 1, totalDia);
}

/* BÔNUS: heatmap de intensidade no terminal.
   Cada célula vira um bloco de 4 caracteres escolhido pela intensidade
   relativa ao maior valor da matriz. */
static void exibirHeatmap(double chuva[DIAS][BAIRROS], char nomes[BAIRROS][TAM_NOME]) {
    static const char RAMPA[] = " .:-=+*#%@";   /* do menor para o maior */
    int niveis = (int)sizeof(RAMPA) - 1;         /* 10 caracteres, sem o '\0' */
    double maior = 0.0;
    double mm;
    int i, j, k, idx;
    char bloco[5];

    /* o maior valor da matriz vira a intensidade máxima ('@') */
    for (i = 0; i < DIAS; i++) {
        for (j = 0; j < BAIRROS; j++) {
            if (chuva[i][j] > maior) {
                maior = chuva[i][j];
            }
        }
    }

    printf("\n========== HEATMAP DE INTENSIDADE (bônus) ==========\n");
    imprimirCabecalhoColunas(nomes);

    for (i = 0; i < DIAS; i++) {
        printf("%-8d", i + 1);
        for (j = 0; j < BAIRROS; j++) {
            mm = chuva[i][j];
            idx = 0;
            if (maior > 0.0) {
                /* escala linear: 0 mm -> índice 0, maior valor -> último índice */
                idx = (int)((mm / maior) * (niveis - 1) + 0.5);
            }
            if (mm > 0.0 && idx == 0) {
                idx = 1;   /* qualquer chuva aparece pelo menos como '.' */
            }
            for (k = 0; k < 4; k++) {
                bloco[k] = RAMPA[idx];
            }
            bloco[4] = '\0';
            printf("%-14s", bloco);
        }
        printf("\n");
    }
    printf("Legenda: ' ' = sem chuva, '.' = chuva fraca, '@' = maior valor do período\n");
}

/* ---------- Programa principal ---------- */

int main(void) {
    double chuva[DIAS][BAIRROS];
    double totalBairro[BAIRROS];
    double mediaBairro[BAIRROS];
    char nomeBairro[BAIRROS][TAM_NOME] = {"Centro", "Norte", "Sul", "Leste"};
    int diaMaisChuvoso = 0;
    int bairroMaisAfetado = 0;

    exibirCabecalho();

    /* 1. Leitura: preenche a matriz com validação */
    if (!lerDados(chuva, nomeBairro)) {
        printf("\nEntrada encerrada antes do fim da coleta. Nada foi processado.\n");
        return 1;
    }

    /* 2. Processamento: totais e médias por bairro */
    calcularTotais(chuva, totalBairro, mediaBairro);

    /* 3. Busca de extremos: bairro mais afetado e dia mais chuvoso */
    encontrarExtremos(chuva, totalBairro, &diaMaisChuvoso, &bairroMaisAfetado);

    /* 4. Saída: tabelas, resumo e heatmap (bônus) */
    exibirTabela(chuva, nomeBairro);
    exibirClassificacoes(chuva, nomeBairro);
    exibirResumo(chuva, totalBairro, mediaBairro, nomeBairro,
                 diaMaisChuvoso, bairroMaisAfetado);
    exibirHeatmap(chuva, nomeBairro);

    printf("\nMonitoramento concluído. Obrigado!\n");
    return 0;
}