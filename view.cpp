#include <stdio.h>
#include <windows.h>
#include <wchar.h>
#include "view.h"

void hideCursor() {
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO info;
	GetConsoleCursorInfo(h, &info);
	info.bVisible = false;
	SetConsoleCursorInfo(h, &info);
}

void showCursor() {
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO info;
	GetConsoleCursorInfo(h, &info);
	info.bVisible = true;
	SetConsoleCursorInfo(h, &info);
}

void goToXY(int x, int y) {
    COORD coord = {(short) x, (short) y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void setColor(int textColor, int bgColor) {
    HANDLE hConsole = (GetStdHandle(STD_OUTPUT_HANDLE));
    SetConsoleTextAttribute(hConsole, (WORD)(bgColor << 4 | textColor));
}

void drawBoard(int currX, int currY, int turn, int count, int winX, int winY) {
    system("cls");
	for(int i = 0; i <= BOARDSIZE; ++i) {
		for(int j = 0; j <= BOARDSIZE; ++j) {
			goToXY(LEFT + 4 * j, TOP + 2 * i);
			printf("+");
			if(j < BOARDSIZE)	
				printf("---");
			if(i < BOARDSIZE) {
				goToXY(LEFT + 4 * j, TOP + 2 * i + 1);
				printf("|");
			}
		}
	}
	for(int i = 0; i < BOARDSIZE; ++i) {
		for(int j = 0; j < BOARDSIZE; ++j) {
			if(chessBoard[i][j].mark == 1) {
				goToXY(chessBoard[i][j].X, chessBoard[i][j].Y);
				setColor(4, 0);
				printf("X");
			}
			else if(chessBoard[i][j].mark == -1) {
				goToXY(chessBoard[i][j].X, chessBoard[i][j].Y);
				setColor(1, 0);
				printf("O");
			}
		}
	}

	stat(turn, count, winX, winY);
	
	goToXY(chessBoard[currX][currY].X, chessBoard[currX][currY].Y);
}

void fixConsole() {
    HWND consoleWindow = GetConsoleWindow();
    LONG style = GetWindowLong(consoleWindow, GWL_STYLE);
    style = style & ~(WS_MAXIMIZEBOX) & ~(WS_THICKFRAME);
    SetWindowLong(consoleWindow, GWL_STYLE, style);
}

void resizeConsole(int width, int height) {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	SMALL_RECT tiny = {0, 0, 1, 1};
	SetConsoleWindowInfo(hConsole, TRUE, &tiny);

	COORD coord = {(short)width, (short)height};
	SetConsoleScreenBufferSize(hConsole, coord);

	SMALL_RECT rect;
	rect.Left = 0;
	rect.Top = 0;
	rect.Right = width - 1;
	rect.Bottom = height - 1;
	SetConsoleWindowInfo(hConsole, TRUE, &rect);
}

void setFontSize(int size)
{
	CONSOLE_FONT_INFOEX cfi;
	cfi.cbSize = sizeof(cfi);
	cfi.nFont = 0;
	cfi.dwFontSize.X = 0;
	cfi.dwFontSize.Y = size;
	cfi.FontFamily = FF_DONTCARE;
	cfi.FontWeight = FW_NORMAL;
	wcscpy_s(cfi.FaceName, L"Consolas");
	SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);
}

void printChessChar(int turn) {
	setColor();
	switch(turn) {
		case 1:
			setColor(4, 0);
			printf("X");
			break;
		default:
			setColor(1, 0);
			printf("O");
    }
    setColor();
}

void winPlayer(int check) {
	setColor();
	goToXY(LEFT + 2 * 4 + 1, TOP + 3 * 4 + 1);
	for(int i = 1; i < 25; ++i) {
		printf(" ");
	}
	goToXY(chessBoard[4][3].X + 2, chessBoard[4][3].Y);
	switch(check) {
		case 1: 
			setColor(4, 0);
			printf("Nguoi choi X thang");
			break;
		case -1: 
			setColor(1, 0);
			printf("Nguoi choi O thang");
			break;
		default:
			goToXY(chessBoard[4][3].X - 1, chessBoard[4][3].Y);
			setColor();
			printf("Hai nguoi choi hoa nhau");
	}
	setColor();
}

void endMenu(int choice) {
	setColor();
	for(int i = TOP + 2 * 5; i < TOP + 2 * 7; ++i) {
    	goToXY(LEFT + 3 * 4 + 1, i);
		for(int j = 1; j < 24; ++j) {
			printf(" ");
		}
	}
	goToXY(chessBoard[5][4].X + 2, chessBoard[5][4].Y);
	printf("Choi lai");
	goToXY(chessBoard[6][5].X - 1, chessBoard[6][5].Y);
	printf("Thoat");
	if(choice) {
		setColor(0, 7);
		goToXY(chessBoard[5][4].X + 2, chessBoard[5][4].Y);
		printf("Choi lai");
	}
	else {
		setColor(0, 7);
		goToXY(chessBoard[6][5].X - 1, chessBoard[6][5].Y);
		printf("Thoat");
	}
	setColor();
}

void menu(int width, int height, int choice) {
	width = width / 2 - 6;
	height = height / 2;
	setColor();
	goToXY(width, height - 3);
	printf("Choi moi");
	goToXY(width, height - 1);
	printf("Choi tiep");
	goToXY(width, height + 1);
	printf("Cai dat");
	goToXY(width, height + 3);
	printf("Thoat");
	setColor(0, 7);
	switch(choice) {
		case 1: 
			goToXY(width, height - 3);
			printf("Choi moi");
			break;
		case 2:
			goToXY(width, height - 1);
			printf("Choi tiep");			
			break;
		case 3:
			goToXY(width, height + 1);
			printf("Cai dat");
			break;
		default:
			goToXY(width, height + 3);
			printf("Thoat");
	}
	setColor();
}

void pauseMenu(int choice) {
	setColor();
	for (int i = TOP + 2 * 4; i <= TOP + 2 * 7; ++i) {
		goToXY(LEFT + 3 * 4, i);
		for (int i = 1; i <= 25; ++i) {
			printf(" ");
		}
	}
	goToXY(chessBoard[4][4].X + 1, chessBoard[4][4].Y);
	printf("Choi tiep");
	goToXY(chessBoard[5][5].X, chessBoard[5][5].Y);
	printf("Luu");
	goToXY(chessBoard[6][5].X - 1, chessBoard[6][5].Y);
	printf("Thoat");
	if (choice == 1) {
		setColor(0, 7);
		goToXY(chessBoard[4][4].X + 1, chessBoard[4][4].Y);
		printf("Choi tiep");
	}
	else if (choice == 2) {
		setColor(0, 7);
		goToXY(chessBoard[5][5].X, chessBoard[5][5].Y);
		printf("Luu");
	}
	else if (choice == 3) {
		setColor(0, 7);
		goToXY(chessBoard[6][5].X - 1, chessBoard[6][5].Y);
		printf("Thoat");
	}
	setColor();
}

void stat(int turn, int count, int winX, int winY) {
	setColor();
	goToXY(50, 0);
    printf("Tong so nuoc: %d", count);
	goToXY(52, 2);
	printf("Luot choi: ");

	if (turn == 1) {
		setColor(4, 0);
		printf("X");

		for (int i = 0; i <= 1; ++i) {
			goToXY(120 - 2 - 19, 14 + 2 * i);
			for (int j = 0; j < 19; ++j) {
					printf(" ");
			}
		}

		goToXY(2, 14);
		printf("Nguoi choi X"); 
        goToXY(2, 16);
        printf("So lan thang: %d", winX);
	}
	else {
		setColor(1, 0);
		printf("O");

		for (int i = 0; i <= 1; ++i) {
			goToXY(2, 14 + 2 * i);
			for (int j = 0; j < 19; ++j) {
				printf(" ");
			}
		}

		goToXY(120 - 2 - 19, 14);
		printf("Nguoi choi O");
        goToXY(120 - 2 - 19, 16);
        printf("So lan thang: %d", winY);
	}
	setColor();
}

void modeMenu(int choice) {
    goToXY(0, 0);
    printf("Choi voi may");
    goToXY(0, 2);
    printf("Choi voi nguoi");

    goToXY(0, choice * 2);
    setColor(0, 7);
    if (choice == 0) {
        printf("Choi voi may");
    }
    else printf("Choi voi nguoi");
    setColor();
}
