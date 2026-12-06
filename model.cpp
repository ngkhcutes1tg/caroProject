#include <stdio.h>
#include <windows.h>
#include <string.h>
#include "model.h"
#include "view.h"
#include "audio.h"

int resetData(int &currX, int& currY, int& turn, int& count, int& winX, int& winY, int choice, char gameName[]) {
	for(int i = 0; i < BOARDSIZE; ++i) {
		for(int j = 0; j < BOARDSIZE; ++j) {
			chessBoard[i][j].X = 4 * j + LEFT + 2;
			chessBoard[i][j].Y = 2 * i + TOP + 1;
			chessBoard[i][j].mark = 0;
		}
	}
	currX = 0;
	currY = 0;
	turn = 1;
	count = 0;
	winX = 0;
	winY = 0;
	if(!choice) {
		char path[128];
		snprintf(path, sizeof(path), "savedGame\\%s", gameName);
		FILE* f = NULL;
		errno_t err = fopen_s(&f, path, "rt");
		if(err != 0 || f == NULL) {
			printf("Loi mo file");
			return 0;
		}
		for(int i = 0; i < BOARDSIZE; ++i) {
			for(int j = 0; j < BOARDSIZE; ++j) {
				fscanf_s(f, "%d", &chessBoard[i][j].mark);	
			}
		}
		fscanf_s(f, "%d", &turn);
		fscanf_s(f, "%d", &count);
		fscanf_s(f, "%d", &winX);
		fscanf_s(f, "%d", &winY);
		fclose(f);
	}
	return 1;
}

void checkLegalMove(int &currX, int &currY) {
	if (currX < 0 || currX > BOARDSIZE - 1 || currY < 0 || currY > BOARDSIZE - 1) {
		if (currX < 0) currX = 0;
		else if (currX > BOARDSIZE - 1) currX = BOARDSIZE - 1;
		if (currY < 0) currY = 0;
		else if (currY > BOARDSIZE - 1) currY = BOARDSIZE - 1;
	}
	else {
		audioPlaySfx(sfxMove);
	}
	goToXY(chessBoard[currX][currY].X, chessBoard[currX][currY].Y);
}

int checkDraw() {
	for(int i = 0; i < BOARDSIZE; ++i) {
		for(int j = 0; j < BOARDSIZE; ++j) {
			if(chessBoard[i][j].mark == 0) return 0;
		}
	}
	return 1;
}

int checkWin(int currX, int currY) {
	int h[] = {0, 0, -1, 1, -1, 1, -1, 1};
	int k[] = {1, -1, 0, 0, -1, 1, 1, -1};
	for(int i = 0; i < 8; ++i) {
		int ver = currY + h[i], hor = currX + k[i];
		if(currX >= 0 && currX < BOARDSIZE && currY >= 0 && currY < BOARDSIZE && chessBoard[currX][currY].mark == chessBoard[hor][ver].mark) {
			int count = 0, ver2 = 0, hor2 = 0, flag = 1;
			if(i % 2 == 0) {
				ver2 = currY + h[i + 1];
				hor2 = currX + k[i + 1];
				flag = 0;
			}
			int j = 0;
			while(j < 4 && count < 4) {
				if(ver >= 0 && ver < BOARDSIZE && hor >= 0 && hor < BOARDSIZE && chessBoard[currX][currY].mark == chessBoard[hor][ver].mark) {
					count++;
					ver += h[i];
					hor += k[i];
				}
				if(i % 2 == 0 && ver2 >= 0 && ver2 < BOARDSIZE && hor2 >= 0 && hor2 < BOARDSIZE && chessBoard[currX][currY].mark == chessBoard[hor2][ver2].mark) {
					count++;
					ver2 += h[i + 1];
					hor2 += k[i + 1];
				}
				j++;
			}	
			if(count == 4) {
				return 1;
			}
		}
	}
	return 0;
}

int checkLegalEnter(int turn, int currX, int currY) {
    if(chessBoard[currX][currY].mark == 0) {
        chessBoard[currX][currY].mark = turn;
        return 1;
    }
    return 0;
}