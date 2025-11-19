#ifndef FUNKCE_H_INCLUDED
#define FUNKCE_H_INCLUDED

#define WIDTH 40
#define HEIGHT 20

#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

#define INITIAL_SPEED 150
#define SPEED_INCREMENT 10

extern int gameOver; //BOOL jestli had narazil/nenarazil
extern int* tailX; //ukazatel na poèátek pole s x souøadnicemi ocasu
extern int* tailY; //ukazatel na poèátek pole s y souøadnicemi ocasu
extern int fruitX, fruitY; //poloha ovoce
extern int level; //úroveò hry
extern int* obstacleX; //ukazatel na poèátek pole s x souøadnicemi pøekážek
extern int* obstacleY; //ukazatel na poèátek pole s y souøadnicemi pøekážek


void Setup();
void Draw();
void Input();
void Logic();
void UpdateHighScores();

#endif // FUNKCE_H_INCLUDED

