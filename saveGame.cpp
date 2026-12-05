#define GAME_PATH "savedGame\\" 
#define GAME_LIST "gameList.txt"
#include "view.h"
#include "saveGame.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>

static char *setName() {
	for(int i = TOP + 2 * 4; i <= TOP + 2 * 7; ++i) {
	    goToXY(LEFT + 4 * 2, i);
	    for(int i = 1; i <= 33; ++i) {
	        printf(" ");
	    }
	}
	char name[51];
    goToXY(LEFT + 4 * 2, TOP + 5 * 2 + 1);
    printf("Nhap ten: ");
    if(!fgets(name, 51, stdin)) {
    	printf("Loi nhap ten hoac ten qua dai");
    	return NULL;
    }
    if(name[0] == '\0') {
    	printf("Ten game khong hop le");
    	system("pause");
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
	}
	fprintf(f, "%s", name);
	fclose(f);
}

static void setPath(char *name, int turn) {
	char fullPath[62];
	name[strcspn(name, "\r\n")] = '\0';
	snprintf(fullPath, sizeof(fullPath), "%s%s", GAME_PATH, name);	
	printf("%s\n", fullPath);
	system("pause");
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
	fprintf(f, "%d", turn);
	fclose(f);
}

void saveGame(int turn) {
	char *name = setName();
	setList(name);
	setPath(name, turn);
	free(name);
	name = NULL;
}