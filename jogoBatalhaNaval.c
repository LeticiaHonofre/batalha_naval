#include <stdio.h>

#define LINHAS 5
#define COLUNAS 5

char tabuleiro_navios[LINHAS][COLUNAS];
char tabuleiro_ataque[LINHAS][COLUNAS];

int total_partes_navio = 0;

void inicializar_tabuleiros() {
    int i, j;
    total_partes_navio = 0;

    for (i = 0; i < LINHAS; i++) {
        for (j = 0; j < COLUNAS; j++) {
            tabuleiro_navios[i][j] = '~';
            tabuleiro_ataque[i][j] = '~';
        }
    }

    tabuleiro_navios[1][1] = 'N'; total_partes_navio++;
    tabuleiro_navios[2][1] = 'N'; total_partes_navio++;
    tabuleiro_navios[3][1] = 'N'; total_partes_navio++;

    tabuleiro_navios[4][3] = 'N'; total_partes_navio++;
    tabuleiro_navios[4][4] = 'N'; total_partes_navio++;
}

void mostrar_tabuleiro_ataque() {
    int i, j;
    printf("\n  ");
    for (j = 0; j < COLUNAS; j++) {
        printf("%d ", j);
    }
    printf("\n");

    for (i = 0; i < LINHAS; i++) {
        printf("%d ", i);
        for (j = 0; j < COLUNAS; j++) {
            printf("%c ", tabuleiro_ataque[i][j]);
        }
        printf("\n");
    }
}

int aplicar_tiro(int linha, int coluna) {
    if (linha >= 0 && linha < LINHAS && coluna >= 0 && coluna < COLUNAS) {
        if (tabuleiro_ataque[linha][coluna] != '~') {
            return 0;
        }

        if (tabuleiro_navios[linha][coluna] == 'N') {
            tabuleiro_ataque[linha][coluna] = 'X';
            return 1;
        } else {
            tabuleiro_ataque[linha][coluna] = 'o';
        }
    }
    return 0;
}

int habilidade_cruz(int linha_central, int coluna_central) {
    printf("\n--- Ativando Habilidade CRUZ em (%d, %d) ---\n", linha_central, coluna_central);
    int acertos = 0;

    acertos += aplicar_tiro(linha_central, coluna_central);
    acertos += aplicar_tiro(linha_central - 1, coluna_central);
    acertos += aplicar_tiro(linha_central + 1, coluna_central);
    acertos += aplicar_tiro(linha_central, coluna_central - 1);
    acertos += aplicar_tiro(linha_central, coluna_central + 1);
    
    return acertos;
}

int main() {
    int linha, coluna, escolha_acao;
    int acertos_total = 0;

    inicializar_tabuleiros();

    printf("Bem-vindo ao Batalha Naval! Tente afundar os navios inimigos.\n");

    while (acertos_total < total_partes_navio) {
        mostrar_tabuleiro_ataque();
        printf("\nNavios restantes: %d/%d\n", total_partes_navio - acertos_total, total_partes_navio);

        printf("\nEscolha sua acao:\n");
        printf("1 - Tiro Normal\n");
        printf("2 - Habilidade em Cruz\n");
        printf("Sua escolha: ");
        scanf("%d", &escolha_acao);

        printf("Digite a coordenada do alvo (linha e coluna): ");
        scanf("%d %d", &linha, &coluna);

        if (escolha_acao == 1) {
            int acerto = aplicar_tiro(linha, coluna);
            if (acerto) {
                printf("\n>>> ACERTOU! <<<\n");
                acertos_total++;
            } else {
                printf("\n>>> AGUA! <<<\n");
            }
        } else if (escolha_acao == 2) {
            int acertos_habilidade = habilidade_cruz(linha, coluna);
            if (acertos_habilidade > 0) {
                printf("\n>>> A habilidade acertou %d parte(s) de navio! <<<\n", acertos_habilidade);
                acertos_total += acertos_habilidade;
            } else {
                printf("\n>>> A habilidade so acertou a agua! <<<\n");
            }
        } else {
            printf("\nOpcao invalida! Tente novamente.\n");
        }
    }

    mostrar_tabuleiro_ataque();
    printf("\n*** PARABENS! Voce afundou todos os navios! ***\n");

    return 0;
}
