#pragma once
#define N_BOARD				20
#define BOARD_STATUS_OK		1 /*파손되지 않음*/
#define BOARD_STATUS_NOK	0 /*파손됨*/

void board_initBoard(void); /*보드 초기화*/
int board_getBoardStatus(int pos); /*전체 보드의 상태 출력*/
int board_getSharkPosition(void); /*상어의 위치 출력*/
int board_stepShark(void); /*상어 전진 명령*/
int board_getBoardCoin(int pos); /*동전 습득 명령*/
int board_printBoardStatus(void); /*특정 칸의 파손 여부 출력*/


