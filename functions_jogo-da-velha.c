#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "functions_jogo-da-velha.h"

void inicializarTabuleiro(char tabuleiro[TAMANHO][TAMANHO])
{
    int i, j;
    for (i = 0; i < TAMANHO; i++)
    {
        for (j = 0; j < TAMANHO; j++)
        {
            tabuleiro[i][j] = VAZIO;
        }
    }
}

void imprimirTabuleiro(char tabuleiro[TAMANHO][TAMANHO])
{
    int i, j;
    for (i = 0; i < TAMANHO; i++)
    {
        for (j = 0; j < TAMANHO; j++)
        {
            printf("|  %c  ", tabuleiro[i][j]);
        }
        printf("|\n");
    }
}

char outroCaractere(char caractere)
{
    if (toupper(caractere) == 'X')
    {
        return 'O';
    }
    return 'X';
}

int modoAutoSolicitado(int argc, char *argv[])
{
    int i;
    for (i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "auto") == 0)
        {
            return 1;
        }
    }
    return 0;
}

char definirCaractereJogador(int argc, char *argv[])
{
    char caractere;
    int leituraOk;

    if (argc > 1 && strcmp(argv[1], "auto") != 0)
    {
        caractere = toupper(argv[1][0]);
    }
    else
    {
        do
        {
            printf("Escolha seu caractere (X ou O): ");
            leituraOk = scanf(" %c", &caractere);
            if (leituraOk != 1)
            {
                printf("\nEntrada invalida ou encerrada. Finalizando o programa.\n");
                exit(1);
            }
            caractere = toupper(caractere);
        } while (caractere != 'X' && caractere != 'O');
    }

    return caractere;
}

int casaValida(char tabuleiro[TAMANHO][TAMANHO], int linha, int coluna)
{
    if (linha < 0 || linha >= TAMANHO || coluna < 0 || coluna >= TAMANHO)
    {
        return 0;
    }
    if (tabuleiro[linha][coluna] != VAZIO)
    {
        return 0;
    }
    return 1;
}

void lerJogadaHumano(char tabuleiro[TAMANHO][TAMANHO], int *linha, int *coluna)
{
    int linhaDigitada, colunaDigitada;
    int valido;
    int leituraOk;

    do
    {
        printf("Informe a linha (1 a %d): ", TAMANHO);
        leituraOk = scanf(" %d", &linhaDigitada);
        if (leituraOk != 1)
        {
            /* Entrada invalida ou fim de arquivo (EOF): encerra o programa
               para evitar um laço infinito de leitura. */
            printf("\nEntrada invalida ou encerrada. Finalizando o programa.\n");
            exit(1);
        }

        printf("Informe a coluna (1 a %d): ", TAMANHO);
        leituraOk = scanf(" %d", &colunaDigitada);
        if (leituraOk != 1)
        {
            printf("\nEntrada invalida ou encerrada. Finalizando o programa.\n");
            exit(1);
        }

        *linha = linhaDigitada - 1;
        *coluna = colunaDigitada - 1;

        valido = casaValida(tabuleiro, *linha, *coluna);
        if (!valido)
        {
            printf("Jogada invalida. Tente novamente.\n");
        }
    } while (!valido);
}

void gerarJogadaAleatoria(char tabuleiro[TAMANHO][TAMANHO], int *linha, int *coluna)
{
    int valido;

    do
    {
        *linha = rand() % TAMANHO;
        *coluna = rand() % TAMANHO;
        valido = casaValida(tabuleiro, *linha, *coluna);
    } while (!valido);
}

void jogar(char tabuleiro[TAMANHO][TAMANHO], int linha, int coluna, char caractere)
{
    tabuleiro[linha][coluna] = caractere;
}

int verificarVitoria(char tabuleiro[TAMANHO][TAMANHO], char caractere)
{
    int i;

    /* Verifica linhas e colunas */
    for (i = 0; i < TAMANHO; i++)
    {
        if (tabuleiro[i][0] == caractere && tabuleiro[i][1] == caractere && tabuleiro[i][2] == caractere)
        {
            return 1;
        }
        if (tabuleiro[0][i] == caractere && tabuleiro[1][i] == caractere && tabuleiro[2][i] == caractere)
        {
            return 1;
        }
    }

    /* Verifica diagonais */
    if (tabuleiro[0][0] == caractere && tabuleiro[1][1] == caractere && tabuleiro[2][2] == caractere)
    {
        return 1;
    }
    if (tabuleiro[0][2] == caractere && tabuleiro[1][1] == caractere && tabuleiro[2][0] == caractere)
    {
        return 1;
    }

    return 0;
}

int tabuleiroCompleto(char tabuleiro[TAMANHO][TAMANHO])
{
    int i, j;
    for (i = 0; i < TAMANHO; i++)
    {
        for (j = 0; j < TAMANHO; j++)
        {
            if (tabuleiro[i][j] == VAZIO)
            {
                return 0;
            }
        }
    }
    return 1;
}
