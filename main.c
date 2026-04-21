//
// Created by maxpa on 21/04/2026.
//
#include <stdio.h>
#include <string.h>

void printMaze(int maze[13][13]) {
    printf("\n");
    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 13; j++) {
            if (maze[i][j] <0 || maze[i][j] > 9) {
                printf("%d ", maze[i][j]);
            }else {
                printf(" %d ", maze[i][j]);
            }


        }
        printf("\n");
    }
    printf("\n");
}


void fillMaze(int maze[13][13]) {
    for (int i = 0; i < 13; i++) {
        maze[4][i] = 0;
        maze[6][i] = 0;
        maze[8][i] = 0;
        maze[i][4] = 0;
        maze[i][6] = 0;
        maze[i][8] = 0;
    }
    for (int i = 2; i < 11; i++) {
        maze[i][2] = 0;
        maze[i][10] = 0;
        maze[2][i] = 0;
        maze[10][i] = 0;
    }
}


void solve(int maze[13][13]) {

}


int main() {
    int maze[13][13] = {0};
    memset(maze, -1, sizeof(maze));
    fillMaze(maze);

    printMaze(maze);
    return 0;
}
