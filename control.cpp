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

void newGame(int &currX, int &currY, int &turn) {
    resetData(currX, currY, turn);
    drawBoard();
    processGame(currX, currY, turn);
}

void conGame(int &currX, int&currY, int &turn, char gameName[]) {
    resetData(currX, currY, turn, 0, gameName);
    drawBoard();
    processGame(currX, currY, turn);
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

int controlMenu() {
	static int choice = 1;
    menu(choice);
    while(1) {
        int command = _getch();
        audioPlaySfx(sfxMove);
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
        if(choice < 1) choice = 1;
        else if(choice > 4) choice = 4;
        else {
            menu(choice);
        }
    }
}

int pauseGame() {
    pauseMenu();
    hideCursor();
    int command, command2, temp = 1;
    do {
        command = _getch();
        audioPlaySfx(sfxMove);
        if(command == 's' || command == 'S' || command == 'j' || command == 'J') {
            moveDown(temp);
        } 
        else if(command == 'w' || command == 'W' || command == 'k' || command == 'K') {
            moveUp(temp);
        }
        else if(command == 224 || command == 0) {
            command2 = _getch();
            audioPlaySfx(sfxMove);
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
        pauseMenu(temp);
    }
    while(command != 13);
    showCursor();
    return temp;
}

void processGame(int &currX, int &currY, int &turn) {
    showCursor();
    while(1) {
        int command = _getch();
        if(command != 27 && command != 13) {
            if(command == 'w' || command == 'W' || command == 'k' || command == 'K') moveUp(currX);
            else if(command == 's' || command == 'S' || command == 'j' || command == 'J') 
                moveDown(currX);
            else if(command == 'a' || command == 'A' || command == 'h' || command == 'H')
                moveLeft(currY);
            else if(command == 'd' || command == 'D' || command == 'l' || command == 'L')
                moveRight(currY);
            else if(command == 0 || command == 224) {
                int command2 = _getch();
                switch(command2) {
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
            audioPlaySfx(sfxMove);
            checkLegalMove(currX, currY);
        }
        else if(command == 27) {
            audioPlaySfx(sfxMove);
                switch(pauseGame()) {
                    case 1: 
                        drawBoard();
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
                        break;
                    case 2: {
                        showCursor();
                        saveGame(turn);
                        hideCursor();
                        return;
                    }
                    default:    
                        hideCursor();
                        return;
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
                    newGame(currX, currY, turn);
                    return;
                }
                else {
                    setColor();
                    return;                   
                }
            }
            else if(checkWin(currX, currY)) {
                winPlayer(turn);
                audioPlaySfx(sfxWin);
                hideCursor();
                if(finishGame()) {
                    newGame(currX, currY, turn);
                    return;
                }
                else {
                    setColor();
                    return;                   
                }
            }
            else turn = -turn;
        }
    }
}