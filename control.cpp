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

int modeControl() {
    modeMenu(0);
    int choice = 0;
    int command = _getch();
    while (command != 13) {
        if (command == 'w' || command == 'W')
            choice--;
        else if (command == 's' || command == 'S')
            choice++;
        else if (command == 0 || command == 224) {
            int command2 = _getch();
            switch (command2) {
            case 72: 
                choice--;
            case 80:
                choice++;
            }
        }
        if (choice < 0) choice = 0;
        else if (choice > 1) choice = 1;
        else {
            modeMenu(choice);
        }
    }
    return choice;
}

void newGame() {
    int currX = 0, currY = 0, turn, count, winX, winY;
    system("cls");
    if(modeControl == 1)
    resetData(turn, count, winX, winY);
    drawBoard(0, 0, 1, 0, 0, 0);
    processGame(currX, currY, turn, count, winX, winY, 0);
}

void conGame(char* gameName) {
    int currX = 0, currY = 0, turn, count, winX, winY;
    resetData(turn, count, winX, winY, 0, gameName);
    drawBoard(0, 0, turn, count, winX, winY);
    processGame(currX, currY, turn, count, winX, winY, 1, gameName);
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
	static int choice = 1;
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
        if(choice < 1) choice = 1;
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

void processGame(int currX, int currY, int turn, int count, int wX, int wY, int isExist, char* gameName) {
    showCursor();
    static int winX = wX, winY = wY;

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
            checkLegalMove(currX, currY);
        }
        else if(command == 27) {
            audioPlaySfx(sfxMove);
                switch(pauseGame()) {
                    case 1: 
                        drawBoard(currX, currY, turn, count, winX, winY);
                        break;
                    case 2: {
                        showCursor();
	                    drawBoard(currX, currY, turn, count, winX, winY);
                        saveGame(turn, count, winX, winY, isExist, gameName);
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
                    newGame();
                    return;
                }
                else {
                    setColor();
                    return;                   
                }
            }
            else if(checkWin(currX, currY)) {
                winPlayer(turn);
                if (turn == 1) winX++;
                else winY++;
                audioPlaySfx(sfxWin);
                hideCursor();
                if(finishGame()) {
                    newGame();
                    return;
                }
                else {
                    setColor();
                    return;                   
                }
            }
            else {
                turn = -turn;
                count++;
                stat(turn, count, winX, winY);
                goToXY(chessBoard[currX][currY].X, chessBoard[currX][currY].Y);
            }
        }
    }
}