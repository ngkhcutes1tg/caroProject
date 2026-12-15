#pragma once

void moveUp(int&);
void moveDown(int&);
void moveLeft(int&);
void moveRight(int&);
int finishGame();
int pauseGame();
int controlMenu(int, int);
int processGame(int, int, int, int, int&, int&, int, int = 0, char* = 0);
void PvE();
void PvP();
void conGame(char*);