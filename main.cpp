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
#define WIDTH 120 
#define HEIGHT 30 

point chessBoard[BOARDSIZE][BOARDSIZE];

int main() {
    system("cls");
    fixConsole(); 
    resizeConsole(WIDTH, HEIGHT);
    setFontSize(22);
    hideCursor();
    audioLoad();
    audioInit();
    while(1) {
        system("cls");
        switch(controlMenu(WIDTH, HEIGHT)) {
        case 0:     
            PvP();
            break;
        case 1:
            PvE();
            break;
        case 2: {
            system("cls");
            loadGame();
            gameList(0); 
            char *buffer = getGameName();
            conGame(buffer);
            free(buffer);
            buffer = NULL;
            break;
        }
        case 3: {
            int choice;
            system("cls");
            while(1) {
                choice = settingsControl();
                if (choice == 2) break;
                audioControl(choice);
            } 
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