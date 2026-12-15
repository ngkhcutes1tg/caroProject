#include <conio.h>
#include <windows.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "control.h"
#include "view.h"
#include "model.h"
#include "audio.h"
#include "saveGame.h"

void moveUp(int &currX) {
    currX--;
}

void moveDown(int &currX) {
    currX++;
}

void moveLeft(int &currY) {
    currY--;
}

void moveRight(int &currY) {
    currY++;
}

void PvE() {
    int currX = 0, currY = 0, turn, count, winX, winY, mode = 1;
    do {
		resetData(turn, count, winX, winY, mode);
		drawBoard(0, 0, 1, 0, 0, 0);
    } while (processGame(currX, currY, turn, count, winX, winY, mode) == 1);
}
 
void PvP() {
    int currX = 0, currY = 0, turn, count, winX, winY, mode = 0;
    do {
		resetData(turn, count, winX, winY, mode);
		drawBoard(0, 0, 1, 0, 0, 0);
    } while (processGame(currX, currY, turn, count, winX, winY, mode) == 1);
}

void conGame(char* gameName) {
    int currX = 0, currY = 0, turn, count, winX, winY, choice, mode;
    do {
		resetData(turn, count, winX, winY, mode, 0, gameName);
		drawBoard(0, 0, turn, count, winX, winY);
        choice = processGame(currX, currY, turn, count, winX, winY, 0, 1, gameName) == 1;
    } while (choice == 1);
}

int finishGame() {
    endMenu();
    int command, command2, temp = 1;
    do {
        command = _getch();
        audioPlaySfx(sfxMove);
        if(command == 's' || command == 'S' || command == 'j' || command == 'J') {
            endMenu(0);
            temp = 0;
        } 
        else if(command == 'w' || command == 'W' || command == 'k' || command == 'K') {
            endMenu();
            temp = 1;
        }
        else if(command == 224 || command == 0) {
            command2 = _getch();
            audioPlaySfx(sfxMove);
            switch(command2) {
                case 72: 
                    endMenu(); 
                    temp = 1; 
                    break;
                default: 
                    endMenu(0); 
                    temp = 0;
            }
        }
    }
    while(command != 13);
    return temp;
}

int controlMenu(int width, int height) {
	static int choice = 0;
    menu(width, height, choice);
    while(1) {
        int command = _getch();
        if(command == 's' || command == 'S' || command == 'j' || command == 'J') {
            moveDown(choice);
        }
        else if(command == 'w' || command == 'W' || command == 'k' || command == 'K') {
            moveUp(choice);
        }
        else if(command == 0 || command == 224) {
            int command2 = _getch();
            switch(command2) {
            case 72: 
                moveUp(choice);
                break;
            case 80: 
                moveDown(choice);
            }
        }
        else if(command == 13) {
            return choice;
        } 
        if(choice < 0) choice = 0;
        else if(choice > 4) choice = 4;
        else {
            menu(width, height, choice);
            audioPlaySfx(sfxMove);
        }
    }
}

int pauseGame() {
    pauseMenu();
    hideCursor();
    int command, command2, temp = 1;
    do {
        command = _getch();
        if(command == 's' || command == 'S' || command == 'j' || command == 'J') {
            moveDown(temp);
        } 
        else if(command == 'w' || command == 'W' || command == 'k' || command == 'K') {
            moveUp(temp);
        }
        else if(command == 224 || command == 0) {
            command2 = _getch();
            switch(command2) {
                case 72: 
                    moveUp(temp);
                    break;
                default: 
                    moveDown(temp);
            }
        }
        if(temp < 1) temp = 1;
        else if(temp > 3) temp = 3;
        else {
            pauseMenu(temp);
            audioPlaySfx(sfxMove);
        }
    }
    while(command != 13);
    showCursor();
    return temp;
}

int processGame(int currX, int currY, int turn, int count, int& wX, int& wY, int mode, int isExist, char* gameName) {
    showCursor();
    int winX = wX, winY = wY, hCurrX = currX, hCurrY = currY, command;

    while(1) {
        if (mode == 1 && turn == -1) {
            hCurrX = currX;
            hCurrY = currY;
            botMove(currX, currY);
            command = 13;
        }
		else {
            command = _getch();
			if (command == 'w' || command == 'W' || command == 'k' || command == 'K') moveUp(currX);
			else if (command == 's' || command == 'S' || command == 'j' || command == 'J')
				moveDown(currX);
			else if (command == 'a' || command == 'A' || command == 'h' || command == 'H')
				moveLeft(currY);
			else if (command == 'd' || command == 'D' || command == 'l' || command == 'L')
				moveRight(currY);
			else if (command == 0 || command == 224) {
				int command2 = _getch();
				switch (command2) {
				case 72:
					moveUp(currX);
					break;
				case 80:
					moveDown(currX);
					break;
				case 75:
					moveLeft(currY);
					break;
				default:
					moveRight(currY);
				}
			}
			checkLegalMove(currX, currY);
		}
        if(command == 27) {
            audioPlaySfx(sfxMove);
			switch(pauseGame()) {
				case 1: 
					drawBoard(currX, currY, turn, count, winX, winY);
					break;
				case 2: {
					showCursor();
					drawBoard(currX, currY, turn, count, winX, winY);
					saveGame(turn, count, winX, winY, mode, isExist, gameName);
					hideCursor();
					return 2;
				}
				default:    
					hideCursor();
					return 0;
			}
        } 
        else if(command == 13 && checkLegalEnter(turn, currX, currY)) {
            printChessChar(turn);
            audioPlaySfx(sfxPlace);
            if(checkDraw()) {
                winPlayer(0);
                audioPlaySfx(sfxDraw);
                hideCursor();
                if(finishGame()) {
                    return 1;
                }
                else {
                    setColor();
                    return 0;                   
                }
            }
            else if(checkWin(currX, currY)) {
                winPlayer(turn);
                if (turn == 1) wX++;
                else wY++;
                audioPlaySfx(sfxWin);
                hideCursor();
                if(finishGame()) {
                    return 1;
                }
                else {
                    setColor();
                    return 0;                   
                }
            }
            else {
                turn = -turn;
                count++;
                stat(turn, count, winX, winY);
                if(mode == 1 && turn == 1) {
                    currX = hCurrX;
                    currY = hCurrY;
                } 
                goToXY(chessBoard[currX][currY].X, chessBoard[currX][currY].Y);
            }
        }
    }
}