#include "control.h"
#include "settings.h"
#include "view.h"
#include "audio.h"
#include <conio.h>
#include <stdio.h>
#include <windows.h>
#define TOP 
#define LEFT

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
		printf("Tat nhac");
	else printf("Bat nhac");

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
		printf("Tat tieng");
	else printf("Bat tieng");
	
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
			printf("Tat nhac");
		else printf("Bat nhac");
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
			printf("Tat tieng\n");
		else printf("Tat tieng\n");
	}
	else printf("Thoat");
	setColor();
}

int settingsControl() {
	int choice = 0;
	int command = 0;

	settingsMenu(command);
	do {
		command = _getch();
		if (command == 'w' || command == 'W' || command == 'k' || command == 'K') moveUp(choice);
		else if (command == 's' || command == 'S' || command == 'j' || command == 'J') moveDown(choice);
		else if (command == 0 || command == 224) {
			int command2 = _getch();
			switch (command2) {
			case 72:
				moveUp(choice);
				break;
			case 80:
				moveDown(choice);
				break;
			}
		}
		if (choice < 0) choice = 0;
		else if (choice > 3) choice = 3;
		else settingsMenu(choice);
	} while (command != 13);
	return choice;
}

void audioMenu(int type, int choice, int audioVolume, int audioMuted, char* audioType, char* mutedType) {
	audioVolume /= 10;
	goToXY(0, 2 * type);

	setColor();
	printf("%s", audioType);
	for(int i = 1; i <= 10; ++i) {
		if (i <= audioVolume) setColor(0, 2);
		else setColor();
		printf(" ");
	}
	printf("|  ");

	printf("%s", mutedType);

	setColor(0, 7);

	if (choice == 0) {
		goToXY(0, type * 2);
		printf("%s", audioType);
		for(int i = 1; i <= 10; ++i) {
			if (i <= audioVolume) setColor(2, 0);
			else setColor(0, 7);
			printf(" ");
		}
		setColor(0, 7);
		printf("|  ");
	}
	else {
		goToXY(strlen(audioType) + 10 + strlen("|  "), type * 2);
		printf("%s", mutedType);
	}

	setColor();
}

void audioControl(int type) {
	int audioVolume, audioMuted;
	char audioType[30], mutedType[10];
	if (type == 0) {
		audioVolume = audioGetMusicVolume();
		audioMuted = audioIsMusicMuted();
		strcpy_s(audioType, sizeof(audioType), "Am luong nhac nen: |");
		strcpy_s(mutedType, "Tat nhac");
	}
	else {
		audioVolume = audioGetSfxVolume();
		audioMuted = audioIsSfxMuted();
		strcpy_s(audioType, "Am luong hieu ung am thanh: |");
		strcpy_s(mutedType, "Tat tieng");
	}

	int choice = 0;
	int command;

	do {
		command = _getch();

		if (command == 'a' || command == 'A') choice--;
		else if (command == 'd' || command == 'D') choice++;
		else if (command == 0 || command == 224) {
			int command2 = _getch();
			switch (command2) {
			case 75: 
				choice--;
				break;
			case 77: 
				choice++;
				break;
			}
		}

		if (choice < 0) choice = 0;
		else if (choice > 1) choice = 1;
		else audioMenu(type, choice, audioVolume, audioMuted, audioType, mutedType);
	} while (command != 13);

	if (choice == 0) audioVolumeControl(type);
	else audioMutedControl(type);
	
}

void audioVolumeControl(int type) {
	int audioVolume;
	char audioType[31];
	if (type == 0) {
		audioVolume = audioGetMusicVolume();
		strcpy_s(audioType, sizeof(audioType), "Am luong nhac nen: |");
	}
	else {
		audioVolume = audioGetSfxVolume();
		strcpy_s(audioType, sizeof(audioType), "Am luong hieu ung am thanh: |");
	}
	int command;
	do {
		command = _getch();
		if (command == 'a' || command == 'A') audioVolume -= 10;
		else if (command == 'd' || command == 'D') audioVolume += 10;
		else if (command == 0 || command == 224) {
			int command2 = _getch();
			switch (command2) {
			case 75: 
				audioVolume	-= 10;
				break;
			case 77: 
				audioVolume += 10;
				break;
			}
		}

		goToXY(strlen(audioType), type * 2);

		for (int i = 1; i <= 10; ++i) {
			if (i <= audioVolume / 10) setColor(0, 2);
			else setColor();
			printf(" ");
		}

		if (audioVolume >= 0 && audioVolume <= 100) audioPlaySfx(sfxMove);

		audioSetMusicMuted(audioVolume);

	} while (command != 13);

	setColor();
}

void audioMutedControl(int type) {
	int audioMuted;
	char mutedType[10];
	char audioType[30];

	if (type == 0) {
		audioMuted = audioIsMusicMuted();
		strcpy_s(mutedType, sizeof(mutedType), "Tat nhac");
		strcpy_s(audioType, sizeof(audioType), "Am luong nhac nen: |");
	}
	else {
		audioMuted = audioIsSfxMuted();
		strcpy_s(mutedType, sizeof(mutedType), "Tat tieng");
		strcpy_s(audioType, sizeof(audioType), "Am luong hieu ung: |");
	}

	int command;
	do {
		command = _getch();
		if (command == 'a' || command == 'A' || command == 's' || command == 'S') audioMuted = 1;
		else if (command == 'w' || command == 'W' || command == 'D' || command == 'd') audioMuted = 0;
		else if (command == 0 || command == 224) {
			int command2 = _getch();
			switch (command2) {
			case 80:
			case 75:
				audioMuted = 1;
				break;
			case 77:
			case 72:
				audioMuted = 0;
				break;
			}
		}
		if (audioMuted < 0) audioMuted = 0;
		else if (audioMuted > 1) audioMuted = 1;
		else {
			audioPlaySfx(sfxMove);
			goToXY(strlen(audioType) + 10 + strlen("|  "), type * 2);
			if (audioMuted == 1 && type == 0) {
				printf("Tat nhac");
			}
			else if (audioMuted == 0 && type == 0) {
				printf("Bat nhac");
			}
			else if (audioMuted == 1 && type == 1) {
				printf("Tat tieng");
			}
			else if (audioMuted == 0 && type == 1) {
				printf("Bat tieng");
			}
			if (type == 0) {
				audioSetMusicMuted(audioMuted);
			}
			else {
				audioSetSfxMuted(audioMuted);
			}
		}
	} while (command != 13);
	
	setColor();
}
