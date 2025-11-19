#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "board.h"

#define MAX_DIE		6

int rolldie(void){
	return rand() % MAX_DIE + 1;
}


int main() {
	int cnt = 0;
	int pos = 0;
	int coinResult = 0;

	srand((unsigned)(time(NULL)));
	/*opening*/
	printf("==================================================\n");
	printf("**************************************************\n");
	printf("                SHARK GAME -START-                \n");
	printf("**************************************************\n");
	printf("==================================================\n\n\n");

	/*step 1. 초기화 (플레이어 이름, 변수)*/
	board_initBoard();
	/*step 2. 플레이어 별로 턴을 돌면서 반복 동작 수행(do-while)*/
	do {
		int die_result;
		/*step 2-1. 게임 상태 출력*/
		board_printBoardStatus();
		/*step 2-2. 주사위를 굴리기*/
		die_result = rolldie();
		/*step 2-3. 이동 (결과)*/
		pos += die_result;
		printf("pos: %i (die: %i)\n", pos, die_result);
		coinResult += board_getBoardCoin(pos);
		printf("coin: %i\n", coinResult);
		/*step 2-4. 턴 바꾸고 상어 이동*/
		cnt++;
	} while (cnt < 5);
	/*step 3. 게임 종료 후 출력*/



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