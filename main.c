//
// Created by maxpa on 21/04/2026.
//
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <process.h>

#include <windows.h>

int printThreatNum;
void printMazeColored(int maze[13][13]) {
    // Enable ANSI support for older Windows 10 versions
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    printf("\n");
    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 13; j++) {
            if (maze[i][j] == -1) {
                // wall = grey
                printf("\x1b[48;5;240m  \x1b[0m");
            } else if (maze[i][j] == 67) {
                // Path  = green
                printf("\x1b[48;5;46m  \x1b[0m");
            } else if (maze[i][j] == 1 || maze[i][j] == -2) {
                // start or end = red
                printf("\x1b[48;5;196m  \x1b[0m");
            } else if (maze[i][j] == 0) {
                // random path = white
                printf("\x1b[48;5;255m  \x1b[0m");
            } else {
                // path explored
                printf("\x1b[48;5;117m  \x1b[0m");
            }
        }
        printf("\n");
    }
    printf("\n");
}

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

//async printing due to it taking 200ms per matrix print compared to 0.01ms per solve
unsigned __stdcall printerThread(int matrix[13][13]) {
    while (1) {
        while (printThreatNum != 2) {
            //printf("waiting with printing until matrix is unlocked or ready\n");
        }
        printMazeColored(matrix);
        printThreatNum = 0;
    }

}

void solveMaze(int maze[13][13], int* isLocked) {
    /*
     *Solves the maze. Set the start of the path as 1. The end as -2. the blocked spots as -1 and the rest as 0;
     */
    *isLocked = 1;
    int end = 0;
    int found = 0;
    for(int i = 1; i < 13*13; i++) {
        for (int y = 0; y < 13; y++) {
            for (int x = 0; x < 13; x++) {
                if (maze[y][x] == i) {
                    if(x>0){
                        if(maze[y][x-1] == -2){
                            found = 1;
                        }
                        if(maze[y][x-1] == 0){
                            maze[y][x-1] = i+1;
                        }
                    }
                    if(x<12){
                        if(maze[y][x+1] == -2){
                            found = 1;
                        }
                        if(maze[y][x+1] == 0){
                            maze[y][x+1] = i+1;
                        }
                    }
                    if(y>0){
                        if(maze[y-1][x] == -2){
                            found = 1;
                        }
                        if(maze[y-1][x] == 0){
                            maze[y-1][x] = i+1;
                        }
                    }
                    if(y<12){
                        if(maze[y+1][x] == -2){
                            found = 1;
                        }
                        if(maze[y+1][x] == 0){
                            maze[y+1][x] = i+1;
                        }
                    }
                    if(found == 1){
                        end = i;
                    }
                }
            }
        }
        if(found) break;
    }


    //turn the path into 67
    int solved = 0;
    //turn the shortest path into 67s
    for (int y = 0; y < 13; y++) {
        for (int x = 0; x < 13; x++) {
            if (maze[y][x] == -2 && !solved) {

                int last = -1;
                int curx = x;
                int cury = y;

                // Find the adjacent cell that holds the final step count (end)
                if (curx > 0 && maze[cury][curx - 1] == end) {
                    last = end;
                    maze[cury][curx - 1] = 67;
                    curx -= 1;
                } else if (curx < 12 && maze[cury][curx + 1] == end) {
                    last = end;
                    maze[cury][curx + 1] = 67;
                    curx += 1;
                } else if (cury > 0 && maze[cury - 1][curx] == end) {
                    last = end;
                    maze[cury - 1][curx] = 67;
                    cury -= 1;
                } else if (cury < 12 && maze[cury + 1][curx] == end) {
                    last = end;
                    maze[cury + 1][curx] = 67;
                    cury += 1;
                }


                while(!solved) {
                    if(cury > 0 && maze[cury-1][curx] == last-1){
                        last = maze[cury-1][curx];
                        maze[cury-1][curx] = 67;
                        cury -= 1;
                    }else if(cury < 12 && maze[cury+1][curx] == last-1){
                        last = maze[cury+1][curx];
                        maze[cury+1][curx] = 67;
                        cury += 1;
                    }else if(curx > 0 && maze[cury][curx-1] == last-1){
                        last = maze[cury][curx-1];
                        maze[cury][curx-1] = 67;
                        curx -= 1;
                    }else if(curx < 12 && maze[cury][curx+1] == last-1){
                        last = maze[cury][curx+1];
                        maze[cury][curx+1] = 67;
                        curx += 1;
                    }

                    if(last == 2) {
                        solved = 1;
                    }
                }
            }
            if(solved) break;
        }
        if(solved) break;
    }


    *isLocked = 2;
}




void addBlockades(int maze[13][13]) {

}
void setGoal(int* maze, int x, int y) {
    for (int i = 0; i < 13*13; i++) {
        if (*(maze + i) == -2) {
            *(maze+i) = 0;
        }
    }
    (maze + y*13)[x] = -2;
}

void setCarLocation(int* maze, int x, int y) {
    for (int i = 0; i < 13*13; i++) {
        if (*(maze + i) == 1) {
            *(maze+i) = 0;
        }
    }
    (maze + y*13)[x] = 1;
}
int main() {

    printThreatNum = 0;
    HANDLE hThread;
    unsigned threadID;
    LARGE_INTEGER frequency;
    LARGE_INTEGER start, end;
    int carX=2, carY= 2;
    int carDirection = 0; // 0 is up. 1 is right. 2 is down. 3 is left
    int carNextDirection = 0;

    // Get the ticks per second of the system timer
    QueryPerformanceFrequency(&frequency);

    //access maze as maze[y][x]
    int running = 1;
    int mazeUpdated = 1;
    int maze[13][13] = {0};
    memset(maze, -1, sizeof(maze));
    fillMaze(maze);
    hThread = (HANDLE) _beginthreadex(NULL, 0, &printerThread, maze, 0, &threadID);
    while (running) {
        if (!mazeUpdated) {
            continue;
        }
        QueryPerformanceCounter(&start);
        mazeUpdated = 0;



        setGoal(maze[0], 9, 10);
        setCarLocation(maze[0], carX, carY);




        addBlockades(maze);



        solveMaze(maze, &printThreatNum);


        QueryPerformanceCounter(&end);
        double interval = (double) (end.QuadPart - start.QuadPart) / frequency.QuadPart;
        printf("Time to solve maze: %f seconds (%f ms)\n", interval, interval * 1000.0);

    }


    return 0;
}
