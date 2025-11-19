#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include "funkce.h"

int gameOver;
int score;
int* tailX;
int* tailY;
int tailLength;
int fruitX, fruitY;
int headX, headY;
int direction;
int prevX, prevY;
int level;
int numObstacles;
int* obstacleX;
int* obstacleY;
int numHighScores = 5;

void Setup() {
    srand(time(NULL)); //nastavení náhodného generátoru
    gameOver = 0; //hra na 0 základnì bìží
    score = 0; //skóre zaèíná na 0
    direction = RIGHT; //výchozí smìr vpravo
    headX = WIDTH / 2; //had zaèíná v polovinì šíøky
    headY = HEIGHT / 2; //i výšky
    fruitX = rand() % WIDTH; //náhodná pozice pro ovoce
    fruitY = rand() % HEIGHT;
    tailLength = 0; //zaèátek bez ocasu
    level = 1;

    // nastavení pøekážek
    numObstacles = (WIDTH + HEIGHT) / 2; // poèet pøekážek
    obstacleX = (int*)malloc(numObstacles * sizeof(int)); // alokace pamìti pro x souøadnice
    obstacleY = (int*)malloc(numObstacles * sizeof(int)); // alokace pamìti pro y souøadnice

    for (int i = 0; i < numObstacles; i++) {//náhodné rozestavení pøekážek
        obstacleX[i] = rand() % WIDTH;
        int init_row = rand() % HEIGHT;
        if (init_row != HEIGHT/2) {obstacleY[i] = init_row;}//horizontálu kde had zaèíná nechávám volnou aby se hráè mohl rozkoukat
    }
}

void Draw() {
    system("cls"); // vycisti konzoli
    int i, j;

    printf("                                       ____\n"); //ascii art
    printf("                 _                    / . .\\\n");
    printf(" ___ _ __   __ _| | _____             \\  ---<\n");
    printf("/ __| '_ \\ / _` | |/ / _ \\             \\  /\n");
    printf("\\__ \\ | | | (_| |   <  __/   __________/ /\n");
    printf("|___/_| |_|\\__,_|_|\\_\\___|-=:___________/\n");

    //vrchní okraj
    printf("+");
    for (i = 0; i < WIDTH; i++)
        printf("-");
    printf("+\n");

    //boèná okraje
    for (i = 0; i < HEIGHT; i++) {
        printf("|"); // levý
        for (j = 0; j < WIDTH; j++) {
            if (i == headY && j == headX)
                printf("O"); // hlava hada
            else if (i == fruitY && j == fruitX)
                printf("8"); // ovoce
            else {
                int printObstacle = 0;
                for (int k = 0; k < numObstacles; k++) { //forloop dale osetruje aby se ocas nevytiskl na misto prednasky
                    if (obstacleX[k] == j && obstacleY[k] == i) {
                        printf("X"); // pøekážky
                        printObstacle = 1;
                        break;
                    }
                }
                if (printObstacle == 0) {
                    int printTail = 0;
                    for (int k = 0; k < tailLength; k++) {
                        if (tailX[k] == j && tailY[k] == i) {
                            printf("o"); // tisk hadiho ocasu
                            printTail = 1;
                            break;
                        }
                    }
                    if (printTail == 0)
                        printf(" ");
                }
            }
        }
        printf("|"); // pravý
        printf("\n");
    }

    // spodní okraj
    printf("+");
    for (i = 0; i < WIDTH; i++)
        printf("-");
    printf("+\n");

    // výpis informací o høe
    printf("\n");
    printf("Score: %d\tLevel: %d\n", score, level);
    printf("High Scores:\n");
    FILE* file = fopen("highscores.txt", "r"); // výpis informací ze souboru
    if (file != NULL) {
        int rank = 1;
        int currentScore;
        while (fscanf(file, "%d", &currentScore) != EOF && rank <= numHighScores) {
            printf("%d. %d\n", rank, currentScore);
            rank++;
        }
        fclose(file);
    } else {
        printf("No high scores yet!\n"); //v pripade ze hru jeste nikdo predtim nehral
    }
    printf("\nPress 'x' to quit.\n"); //informace o moznosti ukonceni
}

void Input() {
    if (_kbhit()) { //byla stisknuta klavesa?
        switch (_getch()) { //v pripade ze ano tak jeji hodnota
            case 'w':
                if (direction != DOWN)
                    direction = UP;
                break;
            case 's':
                if (direction != UP)
                    direction = DOWN;
                break;
            case 'a':
                if (direction != RIGHT)
                    direction = LEFT;
                break;
            case 'd':
                if (direction != LEFT)
                    direction = RIGHT;
                break;
            case 'x':
                gameOver = 1; //jeli gameOver nastaveno na 1 nefunguje whileloop v main a hra se ukonci
                break;
        }
    }
}

void Logic() {
    prevX = tailX[0]; //prepis 1. clenu ocasu do docasne promenne
    prevY = tailY[0];
    tailX[0] = headX; //1. clen ocasu jde misto hlavy
    tailY[0] = headY;
    int i, tmpX, tmpY; //deklarace dalsi docasne promenne
    for (i = 1; i < tailLength; i++) { //loop probiha pro cely ocas
        tmpX = tailX[i]; //i-ty clen ocasu se ulozi do 2. docasne promenne
        tmpY = tailY[i];
        tailX[i] = prevX; //nova pozice i-teho clenu je 1. docasna promenna
        tailY[i] = prevY;
        prevX = tmpX; //ulozeni 2. docasne promenne do 1.
        prevY = tmpY;
    }

    // posun hlavy o pozici doleva/doprava/nahoru ci dolu, pri stisku jine klavesy se nestane nic
    switch (direction) {
        case UP:
            headY--;
            break;
        case DOWN:
            headY++;
            break;
        case LEFT:
            headX--;
            break;
        case RIGHT:
            headX++;
            break;
        default:
            break;
    }

    // hledani kolize s okrajem
    if (headX < 0 || headX >= WIDTH || headY < 0 || headY >= HEIGHT)
        gameOver = 1; //jeli gameOver nastaveno na 1 nefunguje whileloop v main a hra se ukonci

    // hledani kolize s ocasem, vsemi jeho dily (forloop)
    for (i = 0; i < tailLength; i++) {
        if (tailX[i] == headX && tailY[i] == headY)
            gameOver = 1; //jeli gameOver nastaveno na 1 nefunguje whileloop v main a hra se ukonci
    }

    // hledani kolize s prekazkou
    for (i = 0; i < numObstacles; i++) {
        if (headX == obstacleX[i] && headY == obstacleY[i])
            gameOver = 1; //jeli gameOver nastaveno na 1 nefunguje whileloop v main a hra se ukonci
        if (obstacleX[i] == fruitX && obstacleY[i] == fruitY)
            gameOver = 0; //ovoce ma schopnost docasne nahradit prekazku
    }

    // snedl had ovoce?
    if (headX == fruitX && headY == fruitY) {
        score += 10; //jestli ano pripise skore
        if (score % 50 == 0) {
            level++; //pripadna inkrementace levelu po 50
            if (level > 5)
                level = 5; // maximalni level je nastaven na 5
        }
        fruitX = rand() % WIDTH; // ovoce se opet premisti na nahodnou pozici
        fruitY = rand() % HEIGHT;
        tailLength++; //prodlouzeni hada
    }
}

void UpdateHighScores() {
    FILE* file = fopen("highscores.txt", "r+");
    if (file != NULL) {
        // nacteni existujicich skore do pole
        int existingScores[numHighScores];
        int numExistingScores = 0;
        int currentScore;

        while (fscanf(file, "%d", &currentScore) != EOF && numExistingScores < numHighScores) {
            existingScores[numExistingScores] = currentScore;
            numExistingScores++;
        }

        fclose(file);

        // na konec pole se prida jeste aktualni skore (ma 6 mist)
        existingScores[numExistingScores] = score;
        numExistingScores++;

        // bubblesort skore
        for (int i = 0; i < numExistingScores - 1; i++) {
            for (int j = i + 1; j < numExistingScores; j++) {
                if (existingScores[i] < existingScores[j]) {
                    int temp = existingScores[i];
                    existingScores[i] = existingScores[j];
                    existingScores[j] = temp;
                }
            }
        }

        // nejvyssich 5 skore napisu zpet do souboru
        file = fopen("highscores.txt", "w");
        for (int i = 0; i < (numExistingScores > numHighScores ? numHighScores : numExistingScores); i++) { //vypis skore do konzole
            fprintf(file, "%d\n", existingScores[i]);
        }
        fclose(file);
        printf("Game over\n"); //hra skoncila s nejakym skore, takze jeste vypis game over
    }
}

