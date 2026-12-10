#pragma once
#define BOARDSIZE 12
#define LEFT 36
#define TOP 4

typedef struct{int X, Y, mark;} point;
extern point chessBoard[BOARDSIZE][BOARDSIZE];

void goToXY(int, int);
void showCursor();
void hideCursor();
void setColor(int = 7, int = 0);
void drawBoard(int, int, int, int, int, int);
void fixConsole();
void resizeConsole(int, int);
void setFontSize(int);
void printChessChar(int);
void winPlayer(int);
void endMenu(int = 1);
void menu(int, int, int = 1);
void pauseMenu(int = 1);
void stat(int, int, int, int);
void modeMenu(int);