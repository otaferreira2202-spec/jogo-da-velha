#ifndef FUNCTIONS_JOGO_DA_VELHA_H
#define FUNCTIONS_JOGO_DA_VELHA_H

#define TAMANHO 3
#define VAZIO ' '

/* Inicializa todas as casas do tabuleiro com o caractere VAZIO */
void inicializarTabuleiro(char tabuleiro[TAMANHO][TAMANHO]);

/* Imprime o tabuleiro no formato:
   |     | X |     |
   |     |     |     |
   |     |     |     |
*/
void imprimirTabuleiro(char tabuleiro[TAMANHO][TAMANHO]);

/* Define o caractere do jogador humano.
   Se argc > 1, usa argv[1] (validando que seja 'X' ou 'O', maiusculo ou minusculo).
   Caso contrario, pergunta ao usuario via teclado.
   Retorna o caractere escolhido em maiusculo. */
char definirCaractereJogador(int argc, char *argv[]);

/* Retorna o caractere oposto ao informado (se for 'X' retorna 'O' e vice-versa) */
char outroCaractere(char caractere);

/* Verifica se o modo automatico foi solicitado via argumentos de linha de comando.
   Procura pela palavra "auto" entre os argumentos. Retorna 1 se encontrado, 0 caso contrario. */
int modoAutoSolicitado(int argc, char *argv[]);

/* Verifica se a posicao (linha, coluna) e valida:
   - linha e coluna devem estar entre 0 e TAMANHO-1
   - a casa correspondente deve estar vazia
   Retorna 1 se valida, 0 caso contrario. */
int casaValida(char tabuleiro[TAMANHO][TAMANHO], int linha, int coluna);

/* Pergunta ao jogador humano a linha e a coluna onde deseja jogar.
   Repete a pergunta até que uma jogada valida seja informada.
   Os valores de linha e coluna sao devolvidos via os ponteiros recebidos,
   sempre na faixa interna 0..TAMANHO-1 (a funcao converte a entrada do usuario,
   que e digitada na faixa 1..TAMANHO, para a faixa interna). */
void lerJogadaHumano(char tabuleiro[TAMANHO][TAMANHO], int *linha, int *coluna);

/* Gera aleatoriamente uma linha e uma coluna validas para a jogada do computador
   (ou para o modo automatico). Repete a geracao until obter uma casa valida.
   Os valores sao devolvidos via os ponteiros recebidos, na faixa interna 0..TAMANHO-1. */
void gerarJogadaAleatoria(char tabuleiro[TAMANHO][TAMANHO], int *linha, int *coluna);

/* Realiza a jogada: marca a casa (linha, coluna) do tabuleiro com o caractere informado.
   Nao faz nenhuma validacao; assume que a jogada ja foi validada anteriormente. */
void jogar(char tabuleiro[TAMANHO][TAMANHO], int linha, int coluna, char caractere);

/* Verifica se o caractere informado venceu o jogo, ou seja, se preencheu
   uma linha, uma coluna ou uma diagonal inteira com esse caractere.
   Retorna 1 se houve vitoria, 0 caso contrario. */
int verificarVitoria(char tabuleiro[TAMANHO][TAMANHO], char caractere);

/* Verifica se o tabuleiro esta completamente preenchido (sem nenhuma casa vazia).
   Retorna 1 se estiver completo, 0 caso contrario. */
int tabuleiroCompleto(char tabuleiro[TAMANHO][TAMANHO]);

#endif