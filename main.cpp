#include "view.h"
#include "model.h"
#include "control.h"
#include "audio.h"
#include "loadGame.h"
#include "settings.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <conio.h>
#include <stdlib.h>

int currX, currY, turn;
point chessBoard[BOARDSIZE][BOARDSIZE];

int main() {
    system("cls");
    fixConsole(); 
    resizeConsole(WIDTH, HEIGHT);
    setFontSize(26);
    hideCursor();
    audioLoad();
    audioInit();
    while(1) {
        system("cls");
        switch(controlMenu()) {
        case 1:     
            newGame(currX, currY, turn);
            break;
        case 2: {
            system("cls");
            loadGame();
            gameList(0); 
            char *buffer = getGameName();
            conGame(currX, currY, turn, buffer);
            free(buffer);
            buffer = NULL;
            break;
        }
        case 3: {
            int choice = settingsControl(2, settingsMenu);
		    break;
        }
        default:
            system("cls");
            showCursor();
            audioSave();
            audioShutdown();
            return 0;
        }
    }
}