#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "funkce.h"

int main() {
    //podmínka pro opakovaný bìh hry
    int playAgain = 1;

    //zneviditelnìní kurzoru
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO ConCurInf;
    ConCurInf.dwSize = 10;
    ConCurInf.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &ConCurInf);

    //alokace pamìti pro ocas
    tailX = (int*)malloc(1000 * sizeof(int));
    tailY = (int*)malloc(1000 * sizeof(int));

    while (playAgain) {
        Setup();
        while (!gameOver) {
            Draw();
            Input();
            Logic();
            Sleep(INITIAL_SPEED - SPEED_INCREMENT * (level - 1)); // nastavení rychlosti hry
        }
        Draw();
        UpdateHighScores();

        // otázka pro uživatele, zdali chce hrát znovu nebo ne
        //1 - chce, 0 - neche, cokoliv jiného - program se ho zeptá znovu, bere jen pøeddefinované hodnoty 1 a 0
        int validInput = 0;
        while (!validInput) {
            printf("Play again? (1 = Yes, 0 = No): ");
            if (scanf("%d", &playAgain) == 1) {
                if (playAgain == 0 || playAgain == 1)
                    validInput = 1;
                else
                    printf("Invalid input. Please enter 0 or 1.\n");
            } else {
                printf("Invalid input. Please enter 0 or 1.\n");
                while (getchar() != '\n'); //vyèištìní bufferu pro znak
            }
        }
    }

    //uvolnìní alokované pamìti
    free(tailX);
    free(tailY);
    free(obstacleX);
    free(obstacleY);

    //zviditelnìní kurzoru
    ConCurInf.bVisible = TRUE;
    SetConsoleCursorInfo(hOut, &ConCurInf);

    return 0;
}

