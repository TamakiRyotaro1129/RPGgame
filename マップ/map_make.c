#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static int map_range[4][5];
static int map_data[40][50];
static int range_delete[5];

// マップの初期化
void map_Initialize(void)
{
	for(int i = 0; i < 4; i++) {
        	for(int j = 0; j < 5; j++) {
            	map_range[i][j] = 1;
        	}
    	}
    	for(int i = 0; i < 40; i++){
        	for(int j = 0; j < 50; j++) {
            	map_data[i][j] = 1;
        	}
    	}
	for(int i = 1; i < 40; i++) {
		for(int j = 0; j < 50; j++) {

			if((i % 10 != 0) && (j % 10 != 0)) {
				map_data[i][j] = 0;
			}
			if(i == 39) {
				map_data[i][j] = 1;
			}
		}
	}
}

// マップの使わない部分の選択
void map_delete(void)
{
    	for(int i = 0; i < 5; i++){
        	range_delete[i] = rand() % 20;
        	for(int j = 0; j < i; j++) {
           	 	if(range_delete[i] == range_delete[j]){
                	i--;
            		}
        	}
		printf("%d  ", range_delete[i]);
    	}
	printf("\n\n");
    	for(int i = 0; i < 5; i++) {
        	if(0 <= range_delete[i] && range_delete[i] < 5){
            		for(int j = range_delete[i] * 10; j < range_delete[i] * 10 + 10; j++){
				if(range_delete[i] != 4) {
                			for(int k = 1; k < 9; k++) {
                    				map_data[k][j] = 0;
					}
                		}
				else {
					for(int k = 1; k < 8; k++) {
                    				map_data[k][j] = 0;
					}
                		}
            		}
        	}
        	else if(5 <= range_delete[i] && range_delete[i] < 10) {
            		for(int j = (range_delete[i] - 5) * 10; j < (range_delete[i] - 5) * 10 + 10; j++) {
                		for(int k = 11; k < 19; k++) {
                    			map_data[k][j] = 0;
                		}
            		}
       		}
        	else if(10 <= range_delete[i] && range_delete[i] < 15) {
            		for(int j = (range_delete[i] - 10) * 10; j < (range_delete[i] - 10) * 10 + 10; j++) {
                		for(int k = 21; k < 29; k++) {
                   		 	map_data[k][j] = 0;
                		}
            		}
        	}
        	else {
            		for(int j = (range_delete[i] - 15) * 10; j < (range_delete[i] - 15) * 10 + 10; j++) {
                		for(int k = 31; k < 39; k++) {
                    			map_data[k][j] = 0;
                		}
            		}
        	}
    	}

	/*for(int i = 0; i < 40; i++) {
		for(int j = 0; j < 50; j++) {*/
			

}

// メイン文
int main(void)
{
    	srand(time(NULL));
    	map_Initialize();
    	map_delete();
    	for(int i = 0; i < 40; i++) {
        	for(int j = 0; j < 50; j++) {
            		if(map_data[i][j] == 0)
                		printf("  ");
            		else
                		printf("1 ");
        	}
        	printf("\n");
    	}
	return 0;
}
