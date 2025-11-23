#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "board.h"

#define MAX_DIE		6
#define MAXLENGTH	30
#define N_PLAYER	3

#define PLAYERSTATUS_LIVE	0
#define PLAYERSTATUS_DIE	1
#define PLAYERSTATUS_END	2
/*플레이어 모델링*/
char player_name[N_PLAYER][MAXLENGTH];
int player_position[N_PLAYER];
int player_coin[N_PLAYER];
int player_status[N_PLAYER];
char player_statusString[3][MAXLENGTH] = { "LIVE", "DIE", "END" };

void initPlayer(void) {
	int i;
	for (i = 0; i < N_PLAYER; i++) {
		player_position[i] = 0;
		player_coin[i] = 0;
		player_status[i] = PLAYERSTATUS_LIVE;
		printf("Player %i\'s name: ", i+1);
		scanf("%s", player_name[i]);
		fflush(stdin);
	}
}

void printPlayerPosition(int player) {
	int i;
	for (i = 0; i < N_BOARD; i++) {
		printf("|");
		if (i == player_position[player]) {
			printf("%c", player_name[player][0]);
		}
		else {
			if (board_getBoardStatus(i) == BOARD_STATUS_OK) printf(" ");
			else printf("X");
		}
	}
	printf("|\n");
}

void printPlayerStatus(void) {
	int i = 0;
	printf("Player Status ---\n");
	for (i = 0; i < N_PLAYER; i++) {
		printf("%s: pos %i, coin %i, status %s\n", player_name[i], player_position[i], player_coin[i], player_statusString[player_status[i]]);
		printPlayerPosition(i);
	}
	printf("-----------------\n");
}

int rolldie(void){
	return rand() % MAX_DIE + 1;
}
/*게임 종료 조건*/
int gameEnd(void) { 
	int i;
	int flag_end = 1;
	for (i = 0; i < N_PLAYER; i++) {
		if (player_status[i] == PLAYERSTATUS_LIVE) {
			flag_end = 0;
		}
	}
	return flag_end;
}

void checkDie(void) {
	int i;
	for (i = 0; i < N_PLAYER; i++) {
		if (board_getBoardStatus(player_position[i]) == BOARD_STATUS_NOK) {
			player_status[i] = PLAYERSTATUS_DIE;
			printf("So Sad! %s died at position %i.\n", player_name[i], player_position[i]);
		}
	}
	
}


int getAlivePlayer(void) {
	int i;
	int cnt = 0;
	for (i = 0; i < N_PLAYER; i++) {
		if (player_status[i] == PLAYERSTATUS_END) cnt++;
	}
	return cnt;
}

int getWinner(void) {
	int i;
	int winner = 0;
	int max_coin = -1;
	for (i = 0; i < N_PLAYER; i++) {
		if (player_coin[i] > max_coin) {
			max_coin = player_coin[i];
			winner = i;
		}
	}
	return winner;

}


int main() {
	int cnt = 0;
	int turn = 0;
	int shark_pos = 0;

	srand((unsigned)(time(NULL)));
	/*opening*/
	printf("==================================================\n");
	printf("**************************************************\n");
	printf("                SHARK GAME -START-                \n");
	printf("**************************************************\n");
	printf("==================================================\n\n\n");

	/*step 1. 초기화 (플레이어 이름, 변수)*/
	board_initBoard();
	initPlayer(); /*player init*/
	/*step 2. 플레이어 별로 턴을 돌면서 반복 동작 수행(do-while)*/
	
	int dum;
	do {
		int die_result;
		if (player_status[turn] != PLAYERSTATUS_LIVE) {
			turn = (turn + 1) % N_PLAYER;
			continue;
		}
		/*step 2-1. 게임 상태 출력*/
		board_printBoardStatus();
		/*player status (각자)*/
		printPlayerStatus();
		/*step 2-2. 주사위를 굴리기*/
		printf("%s turn!!", player_name[turn]);
		printf("Press any key to roll a die!\n");
		scanf("%d", &dum);
		int c;
		while ((c = getchar()) != '\n' && c != EOF) {}
		die_result = rolldie(); /*player turn에 따라*/
		/*step 2-3. 이동 (결과), player turn에 따라*/
		player_position[turn] += die_result;
		if (player_position[turn] >= N_BOARD - 1) { /*20 이상이므로 >=*/
			player_position[turn] = N_BOARD - 1;
			player_status[turn] = PLAYERSTATUS_END;
		}
		printf("Die result: %i, %s is moved to %i!\n", die_result, player_name[turn], player_position[turn]);
		int i = board_getBoardCoin(player_position[turn]);
		player_coin[turn] = player_coin[turn] + i;
		
		printf("Lucky! %s got %i coins\n", player_name[turn], i);
		
		/*step 2-4. 턴 바꾸고 상어 이동*/
		turn = (turn + 1) % N_PLAYER;

		if (turn == 0) {
			int shark_pos = board_stepShark();
			printf("Shark moved to %i\n", shark_pos);
			checkDie(); 
		}
		cnt++;
	} while (gameEnd() == 0); /*ending  조건*/
	/*step 3. 게임 종료 후 우승자 출력*/
	
	int aliveplayers = getAlivePlayer();
	printf("%i player(s) survived!\n", aliveplayers);
	int winner = getWinner();
	printf("The winner is %s.\n", player_name[winner]);


	/*ending*/
	printf("\n\n\n\n\n\n\n\n\n\n");
	printf("==================================================\n");
	printf("**************************************************\n");
	printf("               CONGRATULATIONS!!!!!               \n");
	printf("               SHARK GAME -THE END-               \n");
	printf("**************************************************\n");
	printf("==================================================\n\n");


	return 0;
}