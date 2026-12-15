#pragma once

int resetData(int&, int&, int&, int&, int&, int = 1, char* = 0);
void checkLegalMove(int&, int&);
int insideBoard(int, int);
int checkWin(int, int);
int checkDraw();
int checkLegalEnter(int, int, int);
void botMove(int&, int&);