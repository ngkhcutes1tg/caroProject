#define GAME_PATH "savedGame/"
#include "loadGame.h" 
#include "view.h"
#include "control.h"
#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <stdlib.h>

static char s[10][51];
static int n = 0;

void loadGame() {
	FILE* f = NULL;
	errno_t err = fopen_s(&f, "gameList.txt", "rt");

	if(err != 0 || f == NULL) {
		printf("Khong the mo file danh sach game!");
		return;
	}
	n = 0;
	while(fgets(s[n], sizeof(s[n]), f) != NULL) {
		n++;
	}
	for(int i = 0; i < n; ++i) {
		printf("%s", s[i]);
	}
	fclose(f);
}

void gameList(int choice) {
	for(int i = 0; i < n; ++i) {
		goToXY(0, i);
		printf("%s", s[i]);
	}
	goToXY(0, choice);
	setColor(0, 7);
	s[choice][strlen(s[choice])] = '\0';
	printf("%s", s[choice]);
	setColor();
}

int gameListControl() {
	int choice = 0;
	int command;	
	do {
		command = _getch();
		if(command == 'w' || command == 'W' || command == 'k' || command == 'K')
			moveUp(choice);
		else if(command == 's'|| command == 'S'|| command == 'j'|| command == 'J')
			moveDown(choice);
		else if(command == 0 || command == 224) {
			int command2 = _getch();
			switch(command2) {
			case 72:
				moveUp(choice);
				break;
			default:
				moveDown(choice);
			}
		}
		if(choice < 0) choice = 0;
		else if(choice > n - 1) choice = n - 1;
		else gameList(choice);
	}
	while(command != 13);
	return choice;
}

char* getGameName() {
	int choice = gameListControl();
	char *kq = _strdup(s[choice]);
	if (kq == NULL) return NULL;
	kq[strcspn(kq, "\n")] = '\0';
	return kq;
}