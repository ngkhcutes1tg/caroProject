#include <stdio.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "model.h"
#include "view.h"
#include "audio.h"
#include "control.h"

int resetData(int& turn, int& count, int& winX, int& winY, int&mode, int choice, char* gameName) {
	for(int i = 0; i < BOARDSIZE; ++i) {
		for(int j = 0; j < BOARDSIZE; ++j) {
			chessBoard[i][j].X = 4 * j + LEFT + 2;
			chessBoard[i][j].Y = 2 * i + TOP + 1;
			chessBoard[i][j].mark = 0;
		}
	}
	count = winX = winY = 0;
	turn = 1;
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
		fscanf_s(f, "%d", &mode);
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
		goToXY(chessBoard[currX][currY].X, chessBoard[currX][currY].Y);
	}
}

int checkDraw() {
	for(int i = 0; i < BOARDSIZE; ++i) {
		for(int j = 0; j < BOARDSIZE; ++j) {
			if(chessBoard[i][j].mark == 0) return 0;
		}
	}
	return 1;
}

int insideBoard(int x, int y) {
	return x >= 0 && x < BOARDSIZE - 1 && y >= 0 && y < BOARDSIZE - 1;
}

int checkWin(int currX, int currY) {
	int dx[] = { 1, 0, 1,  1 };
	int dy[] = { 0, 1, 1, -1 };
	int mark = chessBoard[currX][currY].mark;

	for (int d = 0; d < 4; ++d) {
		int count = 1; // tính cả ô vừa đánh

		// Đếm theo chiều dương
		int x = currX + dx[d], y = currY + dy[d];
		while (insideBoard(x, y) && chessBoard[x][y].mark == mark) {
			count++;
			x += dx[d];
			y += dy[d];
		}

		// Đếm theo chiều âm
		x = currX - dx[d];
		y = currY - dy[d];
		while (insideBoard(x, y) && chessBoard[x][y].mark == mark) {
			count++;
			x -= dx[d];
			y -= dy[d];
		}

		if (count >= 5) return 1;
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

void botMove(int& row, int& col) {
	int emptyCount = 0;

	for (int r = 0; r < BOARDSIZE; r++)
		for (int c = 0; c < BOARDSIZE; c++)
			if (chessBoard[r][c].mark == 0)
				emptyCount++;

	// Chọn số thứ tự ngẫu nhiên trong các ô trống (từ 0 đến emptyCount - 1)
	int pick = rand() % emptyCount;

	// Duyệt lại, tới ô trống thứ "pick" thì dừng
	for (int r = 0; r < BOARDSIZE; r++)
	{
		for (int c = 0; c < BOARDSIZE; c++)
		{
			if (chessBoard[r][c].mark == 0)
			{
				if (pick == 0)
				{
					goToXY(chessBoard[r][c].X, chessBoard[r][c].Y);
					row = r;
					col = c;
					return;
				}
				pick--;
			}
		}
	}
}
