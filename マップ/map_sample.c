#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_FORM 5

static int map_form[12][12]; // マップの一つの部屋の形を格納するための変数
static int map_wall_select_x; // 壁を貼るところを選択する変数
static int map_wall_select_y;
static int map_form_select; // 壁の形を定める変数

static void make_map_portion(void); // マップの形を決めるための変数

// マップ情報の初期化
void map_Initialize(void)
{
	for(int i = 0; i < 12; i++) {
		for(int j = 0; j < 12; j++) {
			map_form[i][j] = 0;
		}
	}
	for(int j = 0; j < 12; j++) {
		map_form[0][j] = 1;
	}
	for(int i = 0; i < 12; i++) {
		map_form[i][0] = 1;
	}
	for(int j = 0; j < 12; j++) {
		map_form[11][j] = 1;
	}
	for(int i = 0; i < 12; i++) {
		map_form[i][11] = 1;
	}
}

// マップの形を選ぶ
void map_select(void)
{
	map_wall_select_x = rand() % 9 + 1;
	map_wall_select_y = rand() % 9 + 1;
	map_form_select = rand() % MAP_FORM;
	make_map_portion();
}

// 部屋に
void make_map_portion(void)
{
/*

map_form_selectの値について
 0 : 横(3, 1)

 1 : 横(4, 2)

 2 : 縦(1, 3)

 3 : 縦(2, 4)

 4 : 正方形(2, 2)

*/
	if(map_form_select == 0) {
		for(int i = 0; i < 3; i++) {
			map_form[map_wall_select_x + i][map_wall_select_y] = 1;
		}
	}

	else if(map_form_select == 1) {
		for(int i = 0; i < 4; i++) {
			for(int j = 0; j < 2; j++) {
				map_form[map_wall_select_x + i][map_wall_select_y + j] = 1;
			}
		}
	}

	else if(map_form_select == 2) {
		for(int j = 0; j < 3; j++) {
			map_form[map_wall_select_x][map_wall_select_y + j] = 1;
		}
	}

	else if(map_form_select == 3) {
		for(int i = 0; i < 2; i++) {
			for(int j = 0; j < 4; j++) {
				map_form[map_wall_select_x + i][map_wall_select_y + j] = 1;
			}
		}
	}
	else if(map_form_select == 4) {
		for(int i = 0; i < 2; i++) {
			for(int j = 0; j < 2; j++) {
				map_form[map_wall_select_x + i][map_wall_select_y + j] = 1;
			}
		}
	}
}

// メイン
int main(void)
{
	srand(time(NULL));
	map_Initialize();
	for(int i = 0; i < 4; i++) {
		map_select();
	}

	for(int i = 0; i < 12; i++) {
		for(int j = 0; j < 12; j++) {
			if(map_form[i][j] == 1) {
				printf("1  ");
			}
			else {
				printf("   ");
			}
		}
	printf("\n");
	}

}
