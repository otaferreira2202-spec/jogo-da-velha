#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "functions_jogo-da-velha.h"

/* Contadores globais simples para relatar o resultado dos testes */
static int totalTestes = 0;
static int testesComSucesso = 0;

/* Macro auxiliar para registrar e verificar cada condicao de teste */
#define VERIFICAR(condicao, mensagem) verificar((condicao), (mensagem))

void verificar(int condicao, const char *mensagem)
{
    totalTestes++;
    if (condicao)
    {
        testesComSucesso++;
        printf("[OK]   %s\n", mensagem);
    }
    else
    {
        printf("[FALHOU] %s\n", mensagem);
    }
}

void testarInicializarTabuleiro(void)
{
    char tabuleiro[TAMANHO][TAMANHO];
    int i, j;
    int todosVazios = 1;

    /* Preenche o tabuleiro com lixo antes de inicializar */
    for (i = 0; i < TAMANHO; i++)
    {
        for (j = 0; j < TAMANHO; j++)
        {
            tabuleiro[i][j] = 'X';
        }
    }

    inicializarTabuleiro(tabuleiro);

    for (i = 0; i < TAMANHO; i++)
    {
        for (j = 0; j < TAMANHO; j++)
        {
            if (tabuleiro[i][j] != VAZIO)
            {
                todosVazios = 0;
            }
        }
    }

    VERIFICAR(todosVazios, "inicializarTabuleiro: todas as casas devem ficar vazias");
}

void testarOutroCaractere(void)
{
    VERIFICAR(outroCaractere('X') == 'O', "outroCaractere: oposto de X deve ser O");
    VERIFICAR(outroCaractere('O') == 'X', "outroCaractere: oposto de O deve ser X");
    VERIFICAR(outroCaractere('x') == 'O', "outroCaractere: deve funcionar com x minusculo");
}

void testarModoAutoSolicitado(void)
{
    char *argsComAuto[] = {"jogo-da-velha", "X", "auto"};
    char *argsSemAuto[] = {"jogo-da-velha", "X"};
    char *argsApenasPrograma[] = {"jogo-da-velha"};

    VERIFICAR(modoAutoSolicitado(3, argsComAuto) == 1, "modoAutoSolicitado: deve detectar 'auto' quando presente");
    VERIFICAR(modoAutoSolicitado(2, argsSemAuto) == 0, "modoAutoSolicitado: deve retornar 0 quando 'auto' nao foi passado");
    VERIFICAR(modoAutoSolicitado(1, argsApenasPrograma) == 0, "modoAutoSolicitado: deve retornar 0 sem argumentos adicionais");
}

void testarDefinirCaractereJogador(void)
{
    char *argsX[] = {"jogo-da-velha", "X"};
    char *argsO[] = {"jogo-da-velha", "O"};
    char *argsMinusculo[] = {"jogo-da-velha", "x"};

    VERIFICAR(definirCaractereJogador(2, argsX) == 'X', "definirCaractereJogador: deve ler X do argumento");
    VERIFICAR(definirCaractereJogador(2, argsO) == 'O', "definirCaractereJogador: deve ler O do argumento");
    VERIFICAR(definirCaractereJogador(2, argsMinusculo) == 'X', "definirCaractereJogador: deve converter minusculo para maiusculo");
}

void testarCasaValida(void)
{
    char tabuleiro[TAMANHO][TAMANHO];
    inicializarTabuleiro(tabuleiro);

    VERIFICAR(casaValida(tabuleiro, 0, 0) == 1, "casaValida: casa vazia dentro do tabuleiro deve ser valida");
    VERIFICAR(casaValida(tabuleiro, 2, 2) == 1, "casaValida: ultima casa vazia deve ser valida");
    VERIFICAR(casaValida(tabuleiro, -1, 0) == 0, "casaValida: linha negativa deve ser invalida");
    VERIFICAR(casaValida(tabuleiro, 0, -1) == 0, "casaValida: coluna negativa deve ser invalida");
    VERIFICAR(casaValida(tabuleiro, TAMANHO, 0) == 0, "casaValida: linha fora do tabuleiro (>=TAMANHO) deve ser invalida");
    VERIFICAR(casaValida(tabuleiro, 0, TAMANHO) == 0, "casaValida: coluna fora do tabuleiro (>=TAMANHO) deve ser invalida");

    tabuleiro[1][1] = 'X';
    VERIFICAR(casaValida(tabuleiro, 1, 1) == 0, "casaValida: casa ja preenchida deve ser invalida");
}

void testarJogar(void)
{
    char tabuleiro[TAMANHO][TAMANHO];
    inicializarTabuleiro(tabuleiro);

    jogar(tabuleiro, 1, 1, 'X');
    VERIFICAR(tabuleiro[1][1] == 'X', "jogar: deve marcar a casa central com X");

    jogar(tabuleiro, 0, 2, 'O');
    VERIFICAR(tabuleiro[0][2] == 'O', "jogar: deve marcar a casa (0,2) com O");

    VERIFICAR(tabuleiro[0][0] == VAZIO, "jogar: casas nao jogadas devem permanecer vazias");
}

void testarVerificarVitoria(void)
{
    char tabuleiro[TAMANHO][TAMANHO];

    /* Linha completa */
    inicializarTabuleiro(tabuleiro);
    tabuleiro[0][0] = 'X'; tabuleiro[0][1] = 'X'; tabuleiro[0][2] = 'X';
    VERIFICAR(verificarVitoria(tabuleiro, 'X') == 1, "verificarVitoria: deve detectar vitoria na linha 0");

    /* Coluna completa */
    inicializarTabuleiro(tabuleiro);
    tabuleiro[0][1] = 'O'; tabuleiro[1][1] = 'O'; tabuleiro[2][1] = 'O';
    VERIFICAR(verificarVitoria(tabuleiro, 'O') == 1, "verificarVitoria: deve detectar vitoria na coluna 1");

    /* Diagonal principal */
    inicializarTabuleiro(tabuleiro);
    tabuleiro[0][0] = 'X'; tabuleiro[1][1] = 'X'; tabuleiro[2][2] = 'X';
    VERIFICAR(verificarVitoria(tabuleiro, 'X') == 1, "verificarVitoria: deve detectar vitoria na diagonal principal");

    /* Diagonal secundaria */
    inicializarTabuleiro(tabuleiro);
    tabuleiro[0][2] = 'O'; tabuleiro[1][1] = 'O'; tabuleiro[2][0] = 'O';
    VERIFICAR(verificarVitoria(tabuleiro, 'O') == 1, "verificarVitoria: deve detectar vitoria na diagonal secundaria");

    /* Sem vitoria */
    inicializarTabuleiro(tabuleiro);
    tabuleiro[0][0] = 'X'; tabuleiro[0][1] = 'O'; tabuleiro[0][2] = 'X';
    VERIFICAR(verificarVitoria(tabuleiro, 'X') == 0, "verificarVitoria: nao deve detectar vitoria quando nao ha");
    VERIFICAR(verificarVitoria(tabuleiro, 'O') == 0, "verificarVitoria: O tambem nao deve vencer nesse cenario");
}

void testarTabuleiroCompleto(void)
{
    char tabuleiro[TAMANHO][TAMANHO];
    int i, j;

    inicializarTabuleiro(tabuleiro);
    VERIFICAR(tabuleiroCompleto(tabuleiro) == 0, "tabuleiroCompleto: tabuleiro vazio nao deve estar completo");

    for (i = 0; i < TAMANHO; i++)
    {
        for (j = 0; j < TAMANHO; j++)
        {
            tabuleiro[i][j] = (i + j) % 2 == 0 ? 'X' : 'O';
        }
    }
    VERIFICAR(tabuleiroCompleto(tabuleiro) == 1, "tabuleiroCompleto: tabuleiro totalmente preenchido deve retornar 1");

    tabuleiro[1][1] = VAZIO;
    VERIFICAR(tabuleiroCompleto(tabuleiro) == 0, "tabuleiroCompleto: uma unica casa vazia deve impedir o status de completo");
}

void testarGerarJogadaAleatoria(void)
{
    char tabuleiro[TAMANHO][TAMANHO];
    int linha, coluna;
    int i, j;
    int valida;

    inicializarTabuleiro(tabuleiro);

    /* Preenche todas as casas exceto a (2,2), forcando a jogada aleatoria
       a encontrar exatamente essa unica casa valida, testando o laço de repeticao */
    for (i = 0; i < TAMANHO; i++)
    {
        for (j = 0; j < TAMANHO; j++)
        {
            if (!(i == 2 && j == 2))
            {
                tabuleiro[i][j] = 'X';
            }
        }
    }

    gerarJogadaAleatoria(tabuleiro, &linha, &coluna);

    VERIFICAR(linha == 2 && coluna == 2, "gerarJogadaAleatoria: deve encontrar a unica casa vazia restante");

    valida = casaValida(tabuleiro, linha, coluna);
    VERIFICAR(valida == 1, "gerarJogadaAleatoria: a jogada gerada deve sempre ser valida");
}

int main(void)
{
    printf("Iniciando testes das funcoes do jogo da velha...\n\n");

    testarInicializarTabuleiro();
    testarOutroCaractere();
    testarModoAutoSolicitado();
    testarDefinirCaractereJogador();
    testarCasaValida();
    testarJogar();
    testarVerificarVitoria();
    testarTabuleiroCompleto();
    testarGerarJogadaAleatoria();

    printf("\nResultado: %d de %d testes passaram.\n", testesComSucesso, totalTestes);

    printf("Criado por Otavio Augusto Sampaio Ferreira\n");

    return (testesComSucesso == totalTestes) ? 0 : 1;
}
