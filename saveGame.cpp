#define GAME_PATH "savedGame\\" 
#define GAME_LIST "gameList.txt"
#include "view.h"
#include "saveGame.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>

static char *setName() {
    goToXY(LEFT + 1, TOP + 5 * 2 + 1);
	for (int i = 0; i < 47; ++i) {
		printf(" ");
	}
	char name[51];
    goToXY(LEFT + 1, TOP + 5 * 2 + 1);
    printf("Nhap ten: ");
    if(!fgets(name, 51, stdin)) {
    	printf("Loi nhap ten hoac ten qua dai");
    	return NULL;
    }
    if(name[0] == '\0') {
    	printf("Ten game khong hop le");
    	return NULL;
    }
    char *buffer = _strdup(name);
    if(buffer == NULL) return NULL;
  	return buffer; 
}

static void setList(char *name) {
	FILE* f = NULL;
	errno_t err = fopen_s(&f, GAME_LIST, "a");
	if (err != 0 || f == NULL) {
		printf("Khong luu duoc game!\n");
		return;
	}
	fprintf(f, "%s", name);
	fclose(f);
}

static void setPath(char *name, int turn, int count, int winX, int winY, int mode) {
	char fullPath[62];
	name[strcspn(name, "\r\n")] = '\0';
	snprintf(fullPath, sizeof(fullPath), "%s%s", GAME_PATH, name);	
	FILE* f = NULL;
	errno_t err = fopen_s(&f, fullPath, "wt");
	if(err != 0 || f == NULL) {
		printf("Luu file game that bai!");
		system("pause");
		return;
	}
	for(int i = 0; i < BOARDSIZE; ++i) {
		for(int j = 0; j < BOARDSIZE; ++j) {
			fprintf(f, "%d ", chessBoard[i][j].mark);
		}
		fprintf(f, "\n");
	}
	fprintf(f, "%d\n", turn);
	fprintf(f, "%d\n", count);
	fprintf(f, "%d\n", winX);
	fprintf(f, "%d", winY);
	fprintf(f, "%d", mode);
	fclose(f);
}

void saveGame(int turn, int count, int winX, int winY, int mode, int isExist, char* gameName) {
	if (!isExist) {
		char *name = setName();
		setList(name);
		setPath(name, turn, count, winX, winY, mode);
		free(name);
		name = NULL;
	}
	else {
		setPath(gameName, turn, count, winX, winY, mode);
	}
}