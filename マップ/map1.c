#include <stdlib.h>
#include <stdio.h>
#include <time.h>

typedef struct{
	int x,y;
	int tate;
	int yoko;	
} area_t;

typedef struct{
	int x,y;
	int tate;
	int yoko;	
} room_t;


int GetRandom(int min,int max)
{
	return min + (int)(rand()*(max-min+1.0)/(1.0+RAND_MAX));
}

int main(void) 
{//min + (int)(rand()*(max-min+1.0)/(1.0+RAND_MAX));
        int i,j,k,l,m,n;int cut;//切る方向。0なら縦、1なら横。
		int line=1;int where;//切るとこ
		int cut_count;//切る回数
		int block[35][55];
		int area_select;
		int area_select_MAX=0;
		area_t area[30];
		room_t room[30];

        area[0].x=0;
		area[0].y=0;
		area[0].tate=35;
		area[0].yoko=55;

        /* 乱数系列の変更 */
        srand(6);

        for (i=0; i<=34; i++) {
                for (j=0; j<=54; j++) {
                        block[i][j]=0;
                }
        }

		cut_count=GetRandom(2,2);
		printf("cut_count:%d\n",cut_count);
		

		for(k=1;k<=cut_count;k++){

			do{
    		cut=GetRandom(1,1);
			printf("cut:%d\n",cut);
			area_select=GetRandom(0,area_select_MAX);
			printf("area_select:%d\n",area_select);
        	printf("area_select_MAX:%d\n",area_select_MAX);
			printf("cut==0 && area[area_select].yoko-5>=4:%d\n",cut==0 && area[area_select].yoko-5>=4);
			printf("cut==1 && area[area_select].tate-5>=4:%d\n",cut==1 && area[area_select].tate-5>=4);
			}while((cut==0 && area[area_select].yoko-5>=4)==0 && (cut==1 && area[area_select].tate-5>=4)==0);
			
			if(cut==0){//縦
		    	where=GetRandom(5,area[area_select].yoko-5);
		    	printf("where:%d\n",where);
        		for (i=area[area_select].y; i<=area[area_select].y+area[area_select].tate-1; i++) {
                	block[i][area[area_select].x+where-1]=line;
			    }
    			area_select_MAX++;
				area[area_select_MAX].x=area[area_select].x+where+1;
				area[area_select_MAX].y=area[area_select].y;
				area[area_select_MAX].yoko=area[area_select].yoko-where;
				area[area_select_MAX].tate=area[area_select].tate;
				
				area[area_select].yoko=where-1;
			}
			if(cut==1){//横
		    	where=GetRandom(5,area[area_select].tate-5);
		    	printf("where:%d\n",where);
        		for (j=area[area_select].x; j<=area[area_select].x+area[area_select].yoko-1; j++) {
                	block[area[area_select].y+where-1][j]=line;
        		}
    			area_select_MAX++;
				area[area_select_MAX].x=area[area_select].x;
				area[area_select_MAX].y=area[area_select].y+where+1;
				area[area_select_MAX].yoko=area[area_select].yoko;
				area[area_select_MAX].tate=area[area_select].tate-where;
				
				area[area_select].tate=where-1;
	    	}


			line++;


			for(l=0;l<=area_select_MAX;l++){
		    printf("---------------\n");
			printf("area[%d].x:%d\n",l,area[l].x);
			printf("area[%d].y:%d\n",l,area[l].y);
			printf("area[%d].yoko:%d\n",l,area[l].yoko);
			printf("area[%d].tate:%d\n",l,area[l].tate);
		    printf("---------------\n\n");
		    }

		for (m=0; m<=34; m++) {
                for (n=0; n<=54; n++) {
                        printf("%d",block[m][n]);
                }
				printf(" %d\n",m);
        }

			
		}

        return 0;
}
