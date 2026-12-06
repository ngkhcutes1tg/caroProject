#include "control.h"
#include "settings.h"
#include "view.h"
#include "audio.h"
#include <conio.h>
#include <stdio.h>
#include <windows.h>

void settingsMenu(int choice) {
	int music = audioGetMusicVolume() / 10, sfx = audioGetSfxVolume() / 10, musicMuted = audioIsMusicMuted(), sfxMuted = audioIsMusicMuted();

	goToXY(0, 0);
	printf("Am luong nhac nen: |");
	for(int i = 1; i <= 10; ++i) {
		if (i <= music) setColor(0, 2);
		else setColor();
		printf(" ");
	}
	setColor();
	printf("|  ");
	if (!musicMuted)
		printf("Tat nhac nen");
	else printf("Bat nhac nen");

	goToXY(0, 2);
	printf("Am luong hieu ung am thanh: |");
	for (int i = 1; i <= 10; ++i) {
		if (i <= sfx) setColor(0, 2);
		else setColor();
		printf(" ");
	}
	setColor();
	printf("|  ");
	if (!sfxMuted)
		printf("Tat am thanh");
	else printf("Bat am thanh");
	
	goToXY(0, 4);
	printf("Thoat");

	goToXY(0, choice * 2);
	setColor(0, 7);

	if (choice == 0) {
		printf("Am luong nhac nen: |");
		for(int i = 1; i <= 10; ++i) {
			if (i <= music) setColor(0, 2);
			else setColor(0, 7);
			printf(" ");
		}
		setColor(0, 7);
		printf("|  ");
		if (!musicMuted)
			printf("Tat nhac nen\n");
		else printf("Bat nhac nen");
	}
	else if(choice == 1) {
		printf("Am luong hieu ung am thanh: |");
		for (int i = 1; i <= 10; ++i) {
			if (i <= sfx) setColor(0, 2);
			else setColor(0, 7);
			printf(" ");
		}
		setColor(0, 7);
		printf("|  ");
		if (!sfxMuted) 
			printf("Tat am thanh\n");
		else printf("Tat am thanh\n");
	}
	else printf("Thoat");
	setColor();
}

int settingsControl(int boundary, void (*print)(int)) {
	int choice = 0;
	int command = 0;
	print(command);
	do {
		command = _getch();
		if (command == 'w' || command == 'W' || command == 'k' || command == 'K' || command == 'a' || command == 'A') moveUp(choice);
		else if (command == 's' || command == 'S' || command == 'j' || command == 'J' || command == 'd' || command == 'D') moveDown(choice);
		else if (command == 0 || command == 0 == 224) {
			int command2 = _getch();
			switch (command2) {
			case 72:
			case 75:
				moveUp(choice);
				break;
			default:
				moveDown(choice);
			}
		}
		if (choice < 0) choice = 0;
		else if (choice > boundary) choice = boundary;
		else print(choice);
	} while (command != 13);
	return choice;
}

//void musicSetting(int choice) {
//	int music = audioGetMusicVolume() / 10;
//	goToXY(0, 0);
//
//	printf("Am luong nhac nen: |");
//	for(int i = 1; i <= 10; ++i) {
//		if (i <= music) setColor(0, 7);
//		else setColor();
//		printf(" ");
//	}
//	setColor();
//	printf("|  ");
//
//	printf("Tat nhac nen\n");
//
//	setColor(0, 7);
//
//	if (choice == 0) {
//		goToXY(0, 0);
//		printf("Am luong nhac nen: |");
//		for(int i = 1; i <= 10; ++i) {
//			if (i <= music) setColor(0, 7);
//			else setColor();
//			printf(" ");
//		}
//		setColor(0, 7);
//		printf("|  ");
//	}
//	else {
//		goToXY(strlen("Am luong nhac nen: |") + 10 + strlen("|  "), 0);
//		printf("Tat nhac nen");
//	}
//
//	setColor(0, 7);
//}
//
//void sfxSetting(int choice) {
//	int sfx = audioGetSfxVolume() / 10;
//	goToXY(0, 1);
//
//	printf("Am luong hieu ung am thanh: |");
//	for(int i = 1; i <= 10; ++i) {
//		if (i <= sfx) setColor(2, 7);
//		else setColor();
//		printf(" ");
//	}
//	setColor();
//	printf("|  ");
//
//	printf("Tat am thanh\n");
//
//	setColor(0, 7);
//
//	if (choice == 0) {
//		goToXY(0, 1);
//		printf("Am luong hieu ung am thanh: |");
//		for (int i = 1; i <= 10; ++i) {
//			if (i <= sfx) setColor(2, 7);
//			else setColor();
//			printf(" ");
//		}
//		setColor(0, 7);
//		printf("|  ");
//	}
//	else {
//		goToXY(strlen("Am luong hieu ung am thanh: |") + 10 + strlen("|  "), 1);
//		printf("Tat am thanh");
//	}
//	setColor();
//}
//

