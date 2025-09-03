#include <stdio.h>

#define TAMANHO 10   // tamanho fixo do tabuleiro
#define NAVIO 3      // tamanho fixo dos navios (3 posições)

// Função para imprimir o tabuleiro no estilo Batalha Naval
void exibirTabuleiro(int tabuleiro[TAMANHO][TAMANHO]) {
    printf("\n    ");
    // Cabeçalho horizontal (A até J)
    for (int j = 0; j < TAMANHO; j++) {
        printf(" %c ", 'A' + j);
    }
    printf("\n");

    for (int i = 0; i < TAMANHO; i++) {
        // Numeração vertical (1 até 10)
        printf("%2d |", i + 1);
        for (int j = 0; j < TAMANHO; j++) {
            printf(" %d ", tabuleiro[i][j]);
        }
        printf("\n");
    }
}

// Função para verificar sobreposição
int verificarPosicao(int tabuleiro[TAMANHO][TAMANHO], int linha, int coluna) {
    return (tabuleiro[linha][coluna] == 0); // retorna 1 se está livre
}

// Função para posicionar navio horizontalmente
int posicionarHorizontal(int tabuleiro[TAMANHO][TAMANHO], int linha, int coluna) {
    if (coluna + NAVIO > TAMANHO) return 0; // não cabe
    for (int j = 0; j < NAVIO; j++) {
        if (!verificarPosicao(tabuleiro, linha, coluna + j)) return 0; // sobreposição
    }
    for (int j = 0; j < NAVIO; j++) {
        tabuleiro[linha][coluna + j] = 3;
    }
    return 1;
}

// Função para posicionar navio verticalmente
int posicionarVertical(int tabuleiro[TAMANHO][TAMANHO], int linha, int coluna) {
    if (linha + NAVIO > TAMANHO) return 0; // não cabe
    for (int i = 0; i < NAVIO; i++) {
        if (!verificarPosicao(tabuleiro, linha + i, coluna)) return 0;
    }
    for (int i = 0; i < NAVIO; i++) {
        tabuleiro[linha + i][coluna] = 3;
    }
    return 1;
}

// Função para posicionar navio na diagonal ↘ (linha++, coluna++)
int posicionarDiagonalDesc(int tabuleiro[TAMANHO][TAMANHO], int linha, int coluna) {
    if (linha + NAVIO > TAMANHO || coluna + NAVIO > TAMANHO) return 0;
    for (int k = 0; k < NAVIO; k++) {
        if (!verificarPosicao(tabuleiro, linha + k, coluna + k)) return 0;
    }
    for (int k = 0; k < NAVIO; k++) {
        tabuleiro[linha + k][coluna + k] = 3;
    }
    return 1;
}

// Função para posicionar navio na diagonal ↙ (linha++, coluna--)
int posicionarDiagonalAsc(int tabuleiro[TAMANHO][TAMANHO], int linha, int coluna) {
    if (linha + NAVIO > TAMANHO || coluna - (NAVIO - 1) < 0) return 0;
    for (int k = 0; k < NAVIO; k++) {
        if (!verificarPosicao(tabuleiro, linha + k, coluna - k)) return 0;
    }
    for (int k = 0; k < NAVIO; k++) {
        tabuleiro[linha + k][coluna - k] = 3;
    }
    return 1;
}

int main() {
    int tabuleiro[TAMANHO][TAMANHO] = {0}; // inicializa com 0 (água)

    // Coordenadas iniciais escolhidas diretamente no código (linha e coluna começam em 0)
    int linhaH = 2, colunaH = 1; // navio horizontal começa em linha 3, coluna B
    int linhaV = 5, colunaV = 6; // navio vertical começa em linha 6, coluna G
    int linhaD1 = 0, colunaD1 = 0; // navio diagonal ↘ começa em A1
    int linhaD2 = 1, colunaD2 = 9; // navio diagonal ↙ começa em J2

    // Posiciona os navios
    if (!posicionarHorizontal(tabuleiro, linhaH, colunaH))
        printf("Erro: não foi possível posicionar o navio horizontal.\n");

    if (!posicionarVertical(tabuleiro, linhaV, colunaV))
        printf("Erro: não foi possível posicionar o navio vertical.\n");

    if (!posicionarDiagonalDesc(tabuleiro, linhaD1, colunaD1))
        printf("Erro: não foi possível posicionar o navio diagonal descendente.\n");

    if (!posicionarDiagonalAsc(tabuleiro, linhaD2, colunaD2))
        printf("Erro: não foi possível posicionar o navio diagonal ascendente.\n");

    // Exibe o tabuleiro
    exibirTabuleiro(tabuleiro);

    return 0;
}
