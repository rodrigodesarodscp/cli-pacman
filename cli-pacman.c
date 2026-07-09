/*
Pacman Game is a single player 2D game where the player controls Pacman, a yellow, circular character that moves through a maze. The goal is to collect all the dots scattered around the maze while avoiding the ghosts that chase Pacman. As Pacman consumes the dots, the score increases. Power-ups allow Pacman to temporarily eat the ghosts for bonus points.

Using C language game can be designed with the below functionalities:

Move the Pacman using the W, A, S, and D keyboard keys.

    Calculate the score.
    Print the result.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/*
Variáveis de inicialização
*/
int pixels[10][18]  = { 
                            {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
                            {0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0},
                            {0,1,1,1,0,0,0,0,0,0,0,0,0,0,1,1,1,0},
                            {0,1,1,1,1,1,1,1,0,0,1,1,1,1,1,1,1,0},
                            {0,0,0,1,1,0,0,0,0,0,0,0,0,1,1,0,0,0},
                            {0,1,1,1,1,1,1,0,0,0,0,1,1,1,1,1,1,0},
                            {0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0},
                            {0,0,0,0,0,0,1,1,1,1,1,1,0,0,0,0,0,0},
                            {0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0},
                            {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
                        };

int pacX = 1;
int pacY = 1;
int ghostX = 4;
int ghostY = 14; 

int score = 0;
int gameWin = 0;
int gameOver = 0;

char keyPressed;

/*
Função que printa o labirinto em função do "pixel" definido na matriz de controlo
*/
int print_maze() {
    for (int i = 0; i <= 9; i++) {
        for (int j = 0; j <= 18; j++) {

            if (j == 18) {
                printf("\n");
            }

            if (j < 18) {
                switch (pixels[i][j])
                {
                case 0:
                    printf("#");
                    break;
                case 1:
                    printf(".");
                    break;
                case 2:
                    printf(" ");
                    break;
                case 3:
                    printf("ᱝ");
                    break;
                case 4: 
                    printf("ᗝ");
                    break;
                default:
                    break;
                }
            }
        }
    }
    printf("SCORE = %d\n", score);
    printf("CONTROLOS (w,a,s,d) / ENTER para mover\n1300 PONTOS PARA GANHAR\n");

    return 0;
}

/*
Posiciona o Fantasma no início do jogo
*/
int position_ghost(int x, int y) {
    pixels[x][y] = 4;

    return 0;
}

/*
Posiciona o Pacman no início do jogo e printa o tabuleiro inicial
*/
int position_pacman(int x, int y) {
    system("clear");
    pixels[x][y] = 3;
    print_maze();

    return 0;
}

/*
Dá update da posição do fantasma e verifica se o movimento é válido
*/
int update_ghost(int gX, int gY) {
    
    int newGhostX = gX; 
    int newGhostY = gY; 

    int r = rand() % 4; //Rand de 0 a 4
    
    //Jogada "random"
    if (r == 0){
        newGhostX = gX + 1;
    }
    else if (r == 1) {
        newGhostY = gY + 1;
    }
    else if (r == 2) {
        newGhostX = gX - 1;
    }
    else if (r == 3) {
        newGhostY = gY - 1; 
    }
                   
    //Se a nova posição for parede "reverte" a jogada
    if (pixels[newGhostX][newGhostY] == 0) {
        newGhostX = gX;
        newGhostY = gY;
    }

    pixels[gX][gY] = 1; 
    pixels[newGhostX][newGhostY] = 4;
    ghostX = newGhostX;
    ghostY = newGhostY;

    return 0;
}

/*
Função que da update da posição do Pacman
*/
int update_pacman(int pacX, int pacY, int newX, int newY) {

    if (pixels[newX][newY] == 1) {
        score += 15;
    }

    pixels[pacX][pacY] = 2;
    pixels[newX][newY] = 3;

    return 0;
}


/*
Função que dita vitória
*/
int game_win() {
    gameWin = 1;

    system("clear");
    printf("PARABÉNS, venceste!\n");
}

/*
Função que dita derrota
*/
int game_over() {
    system("clear");
    printf("GAME OVER\n");
    gameOver = 1;
    return 0;
}

/*
Função que verifica a distância entre Fantasma e Pacman se for menor ou igual a 1 (Fantasma está nos 8 quadrados circudantes do Pacman) devolve true
*/
int check_colision(int pacX, int pacY, int ghostX, int ghostY) {
    double d = (ghostX-pacX)*(ghostX-pacX) + (ghostY-pacY)*(ghostY-pacY);
    if (d <= 1) {
        return 1;
    }

    return 0;
}

/*
Principal função de fluxo de jogo
Checka input do jogador para jogada, atualiza os valores da posição do pacman consoante a jogada
Atualiza todas as posições a cada jogada

*/
int check_input() {
    int newX = pacX;
    int newY = pacY; 

    scanf("%c", &keyPressed);

    //Letra a
    if (keyPressed == 97)  {
        newY = pacY - 1;
    } 
    //Letra w
    if (keyPressed == 119) {
        newX = pacX - 1;
    } 
    //Letra s
    if (keyPressed == 115) {
        newX = pacX + 1;
    }
    //Letra d
    if (keyPressed == 100) {
        newY = pacY + 1; 
    }

    //Verificamos se nova posicao nao é parede
    if (pixels[newX][newY] == 0) {    
        newX = pacX; 
        newY = pacY;
    }

    update_pacman(pacX, pacY, newX, newY);
    update_ghost(ghostX, ghostY);
    pacX = newX;
    pacY = newY;
    
    if (check_colision(pacX, pacY, ghostX, ghostY)) {
        game_over();
        return 0;
    }

    system("clear");
    print_maze();

    if (score >= 1300) { 
        game_win();
    }
}

int main(int argc, char *argv[]) {
    position_ghost(ghostX,ghostY); 
    position_pacman(pacX, pacY);
    
    while (gameOver == 0 && gameWin == 0)
    {
        check_input();
    }

    return 0;
}
