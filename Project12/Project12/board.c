#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#include "board.h"


#define N_BOARD				20
#define BOARD_STATUS_OK		1/*파손되지 않음*/
#define BOARD_STATUS_NOK	0/*파손됨*/
static int board_status[N_BOARD];
static int board_coin[N_BOARD];
static int shark_position;

#define MAX_SHARKSTEP	6
#define SHARK_INITPOS	-4

/*상어 전진 명령*/
int board_stepShark(void) {
	int step = rand() % MAX_SHARKSTEP + 1;
	int i;
	for (i = 0; i < step; i++) {
		int pos_idx = shark_position + i + 1;
		if (pos_idx >= 0) {
			board_status[pos_idx] = BOARD_STATUS_NOK; /*파손한다*/
		}
	}
	shark_position += step;
}

int board_getSharkPosition(void) { /*상어의 위치 출력*/

}

int board_printBoardStatus(void) {
	int i;
	printf("---------------BOARD STATUS----------------\n");
	for (i = 0; i < N_BOARD; i++) {
		printf("|");
		if (board_status[i] == BOARD_STATUS_NOK) printf("X");
		else printf("O");
	}
	printf("|\n");
	printf("-------------------------------------------\n");

	printf("----------------BOARD COINS----------------\n");
	for (i = 0; i < N_BOARD; i++) {
		printf("|%i", board_coin[i]);
	}
	printf("|\n");
	printf("-------------------------------------------\n");
}

int board_getBoardStatus(int pos) {
	return board_status[pos];
}

int board_getBoardCoin(int pos) {
	int coin = board_coin[pos]; /*배열의 값을 변수에 옮겨두기*/
	board_coin[pos] = 0;
	return coin;
}

#define N_COINPOS		12 /*몇 칸에 coin 넣을지*/
#define MAX_COIN		4 /*한 칸에 coin 최대 몇 개 넣을지*/
void board_initBoard(void) {
	int i;
	shark_position = SHARK_INITPOS;
	/*배열 초기화*/
	for (i = 0; i < N_BOARD; i++) {
		board_status[i] = BOARD_STATUS_OK;
		board_coin[i] = 0;
	}
	/*coin 할당*/
	for (i = 0; i < N_COINPOS; i++) {
		int flag_allocated = 0; /*할당 시 1*/
		do {
			int coinpos = rand() % N_BOARD; /*동전 놓을 칸 랜덤으로 지정*/
			if (board_coin[coinpos] == 0) {
				/*i번째 coin 할당*/
				board_coin[coinpos] = rand() % MAX_COIN + 1;
				flag_allocated = 1;
			} 
		} while (flag_allocated == 0); /*동전 할당할 때까지 반복 (할당하지 않은 칸 찾기)*/
	}
}

