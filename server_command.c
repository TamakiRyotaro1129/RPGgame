/*****************************************************************
ファイル名	: server_command.c
機能		: サーバーのコマンド処理
*****************************************************************/

#include"server_common.h"
#include"server_func.h"

static void SetIntData2DataBlock(void *data,int intData,int *dataSize);
static void SetCharData2DataBlock(void *data,char charData,int *dataSize);
static void SetMapData2DataBlock(void *data, int intData[49][61], int *dataSize);
static void SetCONTAINERData2DataBlock(void *data,CONTAINER con,int *dataSize);
static void SetPlayerInfoData2DataBlock(void *data,PlayerInfo pl,int *dataSize);
static void SetMonsterInfoData2DataBlock(void *data,MonsterInfo ml,int *dataSize);
static void SetMonATKInfoData2DataBlock(void *data,MonatkInfo ml,int *dataSize);

static int a[49][61];

#define MAP_FORM 5

typedef struct {
	int x;
	int y;
	int tg;
	int stts;
	Chara_info cinfo;
	
	
} Admin_mon;

static dl_fin[4]={0,0,0,0};

static Admin_mon admin_mon[MONSTER];


static int map_form[12][12]; // マップの一つの部屋の形を格納するための変数
static int map_wall_select_x; // 壁を貼るところを選択する変数
static int map_wall_select_y;
static int map_form_select; // 壁の形を定める変
static int map[100][100];
       int maps[100][100];// 0,1のやつ
static int map_start_x; // マップの始まるx座標
static int map_start_y; // マップの始まるy座標
static int map_d[12][12];
static int g[4][5];

static void map_make(int flag);
static void map_Initialize(void);
static void map_select(void);
static void make_map_portion(int map_wall_select_x,int map_wall_select_y,int flag); // マップの形を決めるための変数
static void map_make_final(void);

// 追加
static void map_ladder(void);
static void map_floor(void);
static void monster_set(void);
static void map_rock(void);
static void map_check(void);

typedef struct {
	int up;
	int down;
	int left;
	int right;
	int count;
} A;

int	gClientNum;

/*****************************************************************
関数名	: ExecuteCommand
機能	: クライアントから送られてきたコマンドを元に，
		  引き数を受信し，実行する
引数	: char	command		: コマンド
		  int	pos			: コマンドを送ったクライアント番号
出力	: プログラム終了コマンドが送られてきた時には0を返す．
		  それ以外は1を返す
*****************************************************************/

int ExecuteCommand(char command,int pos)
{
    unsigned char	data[MAX_DATA];
    int			dataSize,intData;
    int			endFlag = 1;

    /* 引き数チェック */
    assert(0<=pos && pos<MAX_CLIENTS);

#ifndef NDEBUG
    printf("#####\n");
    printf("ExecuteCommand()\n");
    printf("Get command %c\n",command);
#endif


	switch(command){
	    case END_COMMAND:
			dataSize = 0;
			/* コマンドのセット */
			SetCharData2DataBlock(data,command,&dataSize);

			/* 全ユーザーに送る */
			SendData(ALL_CLIENTS,data,dataSize);

			endFlag = 0;
			break;

	    case kyouyasander_command: ;
			int flag;

			RecvIntData(pos,&flag);
			printf("flag=%d\n",flag);
			if(flag==1){
				map_make(2);
				dataSize=0;
				SetCharData2DataBlock(data,kyouyasander_command,&dataSize);
				printf("qqq\n");
				for(int i=0;i<49;i++){
				   for(int j=0;j<61;j++){
					
					printf("%d ",maps[i][j]);
					SetIntData2DataBlock(data,maps[i][j],&dataSize);
				   }
				printf("\n");

				}
				printf("\n\n");

				SetIntData2DataBlock(data,map_start_x,&dataSize);
				printf("map_X=%d ",map_start_x);
				SetIntData2DataBlock(data,map_start_y,&dataSize);
				printf("map_y=%d ",map_start_y);

			
				printf("send a map data\n");

				SetIntData2DataBlock(data,8,&dataSize);
				SendData(ALL_CLIENTS,data,dataSize);
			}
			else if(flag==2){
				dl_fin[pos]=1;
			
			    for(int i=0;i<gClientNum;i++){
				if(dl_fin[i]==0){
					break;
					printf("break\n");
				}
				if(i==gClientNum-1){
					dataSize=0;
					SetCharData2DataBlock(data,download_fin_command,&dataSize);
					SendData(ALL_CLIENTS,data,dataSize);
					printf("send downlad_fin\n");
				}
			    }					
			}
		
			
			break;

	    case KYOUYASANDER_COMMAND:
			map_make(1);
			dataSize=0;
			SetCharData2DataBlock(data,KYOUYASANDER_COMMAND,&dataSize);
				printf("qqq\n");
				for(int i=0;i<49;i++){
				   for(int j=0;j<61;j++){
					
					printf("%d ",maps[i][j]);
					SetIntData2DataBlock(data,maps[i][j],&dataSize);
				   }
				printf("\n");

				}
				printf("\n\n");

			SetIntData2DataBlock(data,map_start_x,&dataSize);
			printf("map_X=%d ",map_start_x);
			SetIntData2DataBlock(data,map_start_y,&dataSize);
			printf("map_y=%d ",map_start_y);

			
			monster_set();

			for(int i=1;i<MONSTER;i++){
				SetIntData2DataBlock(data,admin_mon[i].cinfo,&dataSize);
				SetIntData2DataBlock(data,admin_mon[i].x,&dataSize);
				SetIntData2DataBlock(data,admin_mon[i].y,&dataSize);
			}


			SendData(ALL_CLIENTS,data,dataSize);
			printf("send a map data\n");

			break;

	   case CHAT_COMMAND: ;//aaaaaaaaaaaaaaaa
		CONTAINER data_con;
		memset(&data_con, 0, sizeof(CONTAINER));
		RecvData(pos,&data_con,sizeof(CONTAINER));

		
		
		dataSize=0;
		SetCharData2DataBlock(data,CHAT_COMMAND,&dataSize);
		SetCONTAINERData2DataBlock(data,data_con,&dataSize);

		SendData(ALL_CLIENTS,data,dataSize);
	
		break;
		
	  case INFO_CHARA_COMMAND: ;
		PlayerInfo pl;
		
		memset(&pl, 0, sizeof(PlayerInfo));
		
		RecvData(pos,&pl,sizeof(PlayerInfo));
		
		if(pos==5){
			printf("cid=%d\n",pl.cid);
			printf("x=%d y=%d\n",pl.xx,pl.yy);
			/*			
			switch(pl.x){
			   case decrease:printf("x:decrease "); break;
			   case increase:printf("x:increase "); break;
			   case constant:printf("x:constant "); break;
			}
			switch(pl.y){
			   case decrease:printf("y:decrease "); break;
			   case increase:printf("y:increase "); break;
			   case constant:printf("y:constant "); break;
			}
			printf("\n");*/
			switch(pl.direction){
			   case rright:printf("dir:right ");break;
			   case lleft:printf("dir:letf ");break;
			}

			switch(pl.attack1){
			   case false:printf("no attack");break;
			   case true:printf("do attack");break;
			}
			printf("\n\n");
		}

		dataSize=0;
		SetCharData2DataBlock(data,INFO_CHARA_COMMAND,&dataSize);
		SetPlayerInfoData2DataBlock(data,pl,&dataSize);

		for(int i=0;i<gClientNum;i++){
		   if(i!=pos){
			printf("i=%d  ",i);
			SendData(i,data,dataSize);
		   }
		}
			//printf("\n");

		break;

	case TARGET_COMMAND: ;
		int monster_pos=0;
		int a;
		printf("bbb\n");
		RecvIntData(pos,&monster_pos);
		printf("mon_pos=%d\n",monster_pos);
		//RecvData(pos,&a,sizeof(int));
		//printf("a=%d\n");
		RecvIntData(pos,&admin_mon[monster_pos].tg);
		printf("admin_mon[%d].tg=%d\n",monster_pos,admin_mon[monster_pos].tg);
		printf("www\n");
		dataSize=0;
		// コマンドのセット 
   		 SetCharData2DataBlock(data,TARGET_COMMAND,&dataSize);

     		  //targetをしているモンスター番号のセット
    		 SetIntData2DataBlock(data,monster_pos,&dataSize);

		//targetに取られているクライアント番号のセット
    		 SetIntData2DataBlock(data,admin_mon[monster_pos].tg,&dataSize);

		
		for(int i=0;i<gClientNum;i++){
		   if(i!=pos){
			//printf("i=%d  ",i);
			SendData(i,data,dataSize);
		   }
		}

		break;

	case info_monster_command: ;
		int mon_pos;
		RecvData(pos,&mon_pos,sizeof(mon_pos));
		
	
		MonsterInfo ml;
		memset(&ml, 0, sizeof(MonsterInfo));
		
		RecvData(pos,&ml,sizeof(MonsterInfo));
		
		if(pos==5){
			printf("monster_id=%d\n",mon_pos);
			printf("x=%d y=%d\n",ml.xx,ml.yy);
			/*			
			switch(pl.x){
			   case decrease:printf("x:decrease "); break;
			   case increase:printf("x:increase "); break;
			   case constant:printf("x:constant "); break;
			}
			switch(pl.y){
			   case decrease:printf("y:decrease "); break;
			   case increase:printf("y:increase "); break;
			   case constant:printf("y:constant "); break;
			}
			printf("\n");*/
			switch(ml.direction){
			   case rright:printf("dir:right ");break;
			   case lleft:printf("dir:letf ");break;
			}

			switch(ml.attack1){
			   case false:printf("no attack");break;
			   case true:printf("do attack");break;
			}
			printf("\n\n");
		}

 		 int dataSize = 0;
 
   		 // コマンドのセット 
  		  SetCharData2DataBlock(data,info_monster_command,&dataSize);

		//targetをしているモンスター番号のセット
    		 SetIntData2DataBlock(data,mon_pos,&dataSize);

   		 //キャラ情報のセット
   		  SetMonsterInfoData2DataBlock(data,ml,&dataSize);

     		   for(int i=0;i<gClientNum;i++){
		   if(i!=pos){
			//printf("i=%d  ",i);
			SendData(i,data,dataSize);
		   }
		}
  		  

			break;



	case mon_atk_command: ;
		int mon_flag;
		int mon_num;
		RecvIntData(pos,&mon_flag);//flag
		
		RecvIntData(pos,&mon_num);//num


		MonatkInfo ma;
		memset(&ma, 0, sizeof(MonatkInfo));
		
		RecvData(pos,&ma,sizeof(MonatkInfo));
		printf("bbbbbbbbbbbbbbbbbbbbbbbbbbb\n");
		//printf("%d\n", mon_flag);
		printf("%d\n", pos);
		printf("%d %d %d\n", ma.xx, ma.yy, ma.hp);
		if(pos==5){
			printf("monster_id=%d\n",mon_num);
			printf("x=%d y=%d\n",ma.xx,ma.yy);
			/*			
			switch(pl.x){
			   case decrease:printf("x:decrease "); break;
			   case increase:printf("x:increase "); break;
			   case constant:printf("x:constant "); break;
			}
			switch(pl.y){
			   case decrease:printf("y:decrease "); break;
			   case increase:printf("y:increase "); break;
			   case constant:printf("y:constant "); break;
			}
			printf("\n");
			switch(ml.direction){
			   case rright:printf("dir:right ");break;
			   case lleft:printf("dir:letf ");break;
			}

			switch(ml.attack1){
			   case false:printf("no attack");break;
			   case true:printf("do attack");break;
			}
			printf("\n\n");*/
		}

 		 dataSize = 0;
 
   		 // コマンドのセット 
  		  SetCharData2DataBlock(data,mon_atk_command,&dataSize);
		//flagのセット
    		 SetIntData2DataBlock(data,mon_flag,&dataSize);
		//numのセット
    		 SetIntData2DataBlock(data,mon_num,&dataSize);

   		 //キャラ情報のセット
   		  SetMonATKInfoData2DataBlock(data,ma,&dataSize);

		if(mon_flag != 3) {
     			for(int i=0;i<gClientNum;i++){
				if(i!=pos){
					//printf("i=%d  ",i);
					SendData(i,data,dataSize);
				}
			}
		}
		else {
			for(int i=0;i<gClientNum;i++){
				//if(
			}
		}
  		  

			break;
	

	

	}
/*
printf("1\n");


for(int i = 0; i < 49; i++) {
	for(int j = 0; j < 61; j++) {
		a[i][j] = 1;
	}
}

    SetMapData2DataBlock(data,a,&dataSize);
    SendData(ALL_CLIENTS,data,dataSize);
*/


    return endFlag;
}

/*****************************************************************
関数名	: SetIntData2DataBlock
機能	: int 型のデータを送信用データの最後にセットする
引数	: void		*data		: 送信用データ
		  int		intData		: セットするデータ
		  int		*dataSize	: 送信用データの現在のサイズ
出力	: なし
*****************************************************************/
static void SetIntData2DataBlock(void *data,int intData,int *dataSize)
{
    int tmp;

    /* 引き数チェック */
    assert(data!=NULL);
    assert(0<=(*dataSize));

    tmp = htonl(intData);

    /* int 型のデータを送信用データの最後にコピーする */
    memcpy(data + (*dataSize),&tmp,sizeof(int));
    /* データサイズを増やす */
    (*dataSize) += sizeof(int);
}

/*****************************************************************
関数名	: SetCharData2DataBlock
機能	: char 型のデータを送信用データの最後にセットする
引数	: void		*data		: 送信用データ
		  int		intData		: セットするデータ
		  int		*dataSize	: 送信用データの現在のサイズ
出力	: なし
*****************************************************************/
static void SetCharData2DataBlock(void *data,char charData,int *dataSize)
{
    /* 引き数チェック */
    assert(data!=NULL);
    assert(0<=(*dataSize));

    /* int 型のデータを送信用データの最後にコピーする */
    *(char *)(data + (*dataSize)) = charData;
    /* データサイズを増やす */
    (*dataSize) += sizeof(char);
}

/*****************************************************************
関数名    : SetMapData2DataBlock
機能      : int 型の配列のデータを送信用データセットする
引数      : void    *data            : 送信用データ
                 int       intData[][]       : セットするデータ
                 int       *dataSize         : 送信用のデータの現在のサイズ
出力      : なし
*****************************************************************/
static void SetMapData2DataBlock(void *data, int intData[49][61], int *dataSize)
{

	int size = sizeof(intData) / sizeof(intData[0][0]);
	int tmp;

	/* 引数チェック*/
	assert(data!=NULL);
    	assert(0<=(*dataSize));

	for(int i = 0; i < 49; i++) {
		for(int j = 0; j < 61; j++) {
			tmp = htonl(intData[i][j]);

    			/* int 型のデータを送信用データの最後にコピーする */
    			memcpy(data + (*dataSize),&tmp,size);
    			/* データサイズを増やす */
    			(*dataSize) += size;
		}
	}
}
/**********
*************/
static void SetMonsterInfoData2DataBlock(void *data,MonsterInfo ml,int *dataSize)
{
	/* 引き数チェック */
   	 assert(data!=NULL);
   	 assert(0<=(*dataSize));

	*(MonsterInfo *)(data + (*dataSize)) = ml;

	  /* データサイズを増やす */
   	 (*dataSize) += sizeof(MonsterInfo);
}



/**********
*************/
static void SetPlayerInfoData2DataBlock(void *data,PlayerInfo pl,int *dataSize)
{
	/* 引き数チェック */
   	 assert(data!=NULL);
   	 assert(0<=(*dataSize));

	*(PlayerInfo *)(data + (*dataSize)) = pl;

	  /* データサイズを増やす */
   	 (*dataSize) += sizeof(PlayerInfo);
}

/**********
*************/
static void SetMonATKInfoData2DataBlock(void *data,MonatkInfo ml,int *dataSize)
{
	/* 引き数チェック */
   	 assert(data!=NULL);
   	 assert(0<=(*dataSize));

	*(MonatkInfo *)(data + (*dataSize)) = ml;

	  /* データサイズを増やす */
   	 (*dataSize) += sizeof(MonatkInfo);
}




static void SetCONTAINERData2DataBlock(void *data,CONTAINER con,int *dataSize)
{
	
  	/* 引き数チェック */
   	 assert(data!=NULL);
   	 assert(0<=(*dataSize));

	
	/* CONTAINER 型のデータを送信用データの最後にコピーする */
         *(CONTAINER *)(data + (*dataSize)) = con;
   
    /* データサイズを増やす */
    (*dataSize) += sizeof(CONTAINER);
}

static void map_make(int flag)
{

	if(flag==1){
	/*map構築*/
	srand(time(NULL));
	map_Initialize();
	for(int i = 0; i < 4; i++) {
		map_select();
	}

	//SDL_Rect src_player = {0,0,30,40};

	map_make_final();
	printf("222\n");
	}

	else if(flag==2){
		for(int i=0;i<49;i++){
			for(int j=0;j<61;j++){
			  maps[i][j]=1;
			}
		}
		
		for(int i=0;i<15;i++){
			for(int j=1;j<25;j++){
			maps[i][j]=0;
			}
		}
	
		for(int i = 0; i < 15; i++) {
		for(int j = 0; j < 24; j++) {
			if(i == 0) {
				maps[i][j] = 1;
				if(j == 23) {
					maps[i][j + 1] = 1;
				}
			}
			else if(i % 4 == 0) {
				if(i % 8 == 0) {
					if(j % 3 != 0) {
						maps[i][j] = 1;
					}
					else if(j != 0 && j % 3 == 0) {
						j++;
					}
				}
				else {
					if(j % 4 != 0) {
						maps[i][j] = 1;
					}
					else if(j != 0 && j % 4 == 0) {
						j++;
					}
				}
			}
		}
	}

	map_start_x=0;
	map_start_y=0;	 
	}  
}

/**************************************************************************************************/








// マップ情報の初期化
static void map_Initialize(void)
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
static void map_select(void)
{
	map_wall_select_x = rand() % 9 + 1;
	map_wall_select_y = rand() % 9 + 1;
	
	make_map_portion(map_wall_select_x,map_wall_select_y,0);
}

// 部屋に
static void make_map_portion(int map_wall_select_x,int map_wall_select_y,int flag)
{
/*

map_form_selectの値について
 0 : 横(3, 1) 

 1 : 横(4, 2)

 2 : 縦(1, 3)

 3 : 縦(2, 4)

 4 : 正方形(2, 2)
	
*/

	map_form_select = rand() % MAP_FORM;

	if(flag==1){//追加で4*4の空間に配置する
		

	if(map_form_select == 0) {
		for(int i = 0; i < 3; i++) {
			maps[map_wall_select_x ][map_wall_select_y+i] = 13;
			printf("[%d][%d]=03 ",map_wall_select_x ,map_wall_select_y+i);
		}
	}

	else if(map_form_select == 1) {
		int k=rand()%3;
		for(int i = 0; i < 4; i++) {
			for(int j = 0; j < 2; j++) {
				if(i==0 || i==3){
				maps[map_wall_select_x + j][map_wall_select_y + i+k] = 1;
				
				}
				else if(i==1 || i==2){
				maps[map_wall_select_x + j][map_wall_select_y + i+k] = 13;
				
				}
				printf("[%d][%d]=1 ",map_wall_select_x + j,map_wall_select_y+i+k);
			}
		}
	}

	else if(map_form_select == 2) {
			int k=rand()%4;
			int l=rand()%2;
		for(int j = 0; j < 3; j++) {
			//if(j==0 || j==2){
			maps[map_wall_select_x+j+l][map_wall_select_y +k] = 1;
			printf("[%d][%d]=2 ",map_wall_select_x+k+l,map_wall_select_y+k);
			//}
		}
	}

	else if(map_form_select == 3) {
		for(int i = 0; i < 2; i++) {
			for(int j = 0; j < 4; j++) {
				maps[map_wall_select_x + j][map_wall_select_y + i] = 1;
				printf("[%d][%d]=3 ",map_wall_select_x + j,map_wall_select_y + i);
			/*if(j==4){
				  if(maps[map_wall_select_x + i+1][map_wall_select_y + j+1] == 1){
					maps[map_wall_select_x + i+1-1][map_wall_select_y + j+1-1] = -1;
				  }
				}*/
			}
		}
	}
	else if(map_form_select == 4) {
		for(int i = 0; i < 2; i++) {
			for(int j = 0; j < 2; j++) {
				maps[map_wall_select_x + j+1][map_wall_select_y + i+1] = 1;
				
				
				printf("[%d][%d]=4 ",map_wall_select_x + j,map_wall_select_y + i);

			}
		}
	}
	printf("\n\n");
	
	}










	if(flag==0){//この関数の上にあるマップの形を選ぶのときに使う
		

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


	
}

static void map_make_final(void)
{
	//int g[4][5];
	int /*value_g[4][5],*/keep_value_g[4][5];
	A value_g[4][5];

	int k,l;
	srand(time(NULL));

	for(int i=0;i<4;i++){
	   
	   for(int j=0;j<5;j++){
		keep_value_g[i][j]=0;
		value_g[i][j].count=0;
		value_g[i][j].up = 1;
		value_g[i][j].down = 1;
		value_g[i][j].left = 1;
		value_g[i][j].right = 1;
		g[i][j]=0;
		printf(" %d ",g[i][j]);

	   }  
	   
	   printf("\n\n");
	}

	printf("\n\n\n");

	for(int i=0;i<100;i++){
	   
	   for(int j=0;j<100;j++){
		map[i][j]=1;
	   }  
	   
	}

	for(int i=0;i<12;i++){

	   for(int j=0;j<12;j++){

	      if(map[i][j] == 1) {
			printf("1  ");
			}
	      else {
			printf("   ");
		}

		
	      
	   }
		printf("\n");
	}




	for(int i=0; i<5; i++){
		k = rand() % 4;
		l = rand() % 5;

		printf("k=%d\n",k);
		printf("l=%d\n",l);

		if(g[k][l] == 0){
			g[k][l]= 1;
			printf("a\n");
		}

		else{
			i--;
			printf("b\n");
		}
	}
	
	for(int i=0; i<2; i++){
		k = rand() % 4;
		l = rand() % 5;

		if(g[k][l]==0){
		
			switch(i){
		   	case 0: g[k][l]=2;map_start_x = l;map_start_y = k; break;
		   	case 1: g[k][l]=3; break;
			}
		}
		
		else{
			i--;
		}
	}

	for(int i=0;i<4;i++){
	   
	   for(int j=0;j<5;j++){
		printf(" %d ",g[i][j]);

	   }  
	   
	   printf("\n\n");
	}

	

	for(int i=0;i<4;i++){
	   
	   for(int j=0;j<5;j++){//1:WALL,0:SPACE;
		

		if(g[i][j]!=1){



//ダンジョンに経路数を書き込む.
/*************************************************************************************************************************************/
			int value_count=0;
		

			//上
			i--;
			if(i !=-1){
			   if(g[i][j]!=1) {
				value_count++;
				value_g[i][j].down = 0;
			   }
			}
			
			//下
    			i+=2;
			if(i!=4){
			   if(g[i][j]!=1) {
				value_count++;
				value_g[i][j].up = 0;
			   }
				
			}
	
	
			i--;
	
	
			//左
			j--;
			if(j !=-1){
			   if(g[i][j]!=1) {
				value_count++;
				value_g[i][j].right = 0;
			   }
			}
			
			//右
    			j+=2;
			if(j!=5){
			   if(g[i][j]!=1) {
				value_count++;
				value_g[i][j].left = 0;
			   }
			}
	
	
			j--;
	
			value_g[i][j].count=value_count;
			keep_value_g[i][j]=value_count;


/****************************************************************************************************************************************/
	


//ダンジョン生成
/****************************************************************************************************************************************/
			map_Initialize();
			
			for(int s = 0; s < 4; s++) {
				map_select();
			}	
		if(i==0 && j==0){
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

		if(g[i][j]==3){
			int k,l;
				while(1){
					k=rand()%11+1;
					l=rand()%11+1;

					if(map_form[k][l]==0 && map_form[k+1][l]==1){
						map_form[k][l]=7;
						break;
					}
				}
		}

			int map_i=12*i;
			int map_j=12*j;

			printf("map_i=%d\nmap_j=%d\n\n",map_i,map_j);

			for(int n=0;n<12;n++){
			   for(int m=0;m<12;m++){
				map[map_i][map_j]=map_form[n][m];
				map_j++;
				if(i==0 && j==0)
					printf("map_i=%d\nmap_j=%d\n\n",map_i,map_j);
			   }
			   map_j=12*j;
			   map_i++;
			}
				
			if(i==0 && j==0){
			     for(int i = 0; i < 12; i++) {
				for(int j = 0; j < 12; j++) {
					if(map[i][j] == 1) {
						printf("1  ");
					}
					else {
						printf("   ");
					}
				}
				printf("\n");
			     }
			}
			
			

/*************************************************************************************************************************************/

		   } //if(g[i][j]!=1){}の終わり



	   }  
	   
	  
	}

	for(int i = 0; i < 4; i++) {
		for(int j = 0; j < 5; j++) {
			printf("%d %d %d %d %d\n", value_g[i][j].up, value_g[i][j].down, value_g[i][j].left, value_g[i][j].right, value_g[i][j].count);
		}
	}

//通路生成
/***********************************************************************************************************************************/
	
	for(int i = 0;i < 4; i++) {
		for(int j = 0; j < 5; j++) {
			if(value_g[i][j].count == 4) {
				int q = rand() % 4;
				int m = i;
				int n = j;
				switch(q){
		   			case 0: m--; break;//上
		   			case 1: m++; break;//下
		  			case 2: n--; break;//左
		   			case 3: n++; break;//右
				}

				if((0<=m && m <= 3) && (0<= n && n <= 4)){
					value_g[i][j].count--;
					value_g[m][n].count--;
					switch(q) {
			   			case 0 : value_g[i][j].up = 1;
				    			 value_g[m][n].down = 1;
printf("g[%d][%d] : aaaa\n", i, j);
				    			 break;

			   			case 1 : value_g[i][j].down = 1;
				    			 value_g[m][n].up = 1;
printf("g[%d][%d] : bbbb\n", i, j);
				    	 		 break;

			   			case 2 : value_g[i][j].left = 1;
				    			 value_g[m][n].right = 1;
printf("g[%d][%d] : cccc\n", i, j);
				    			 break;

			   			case 3 : value_g[i][j].right = 1;
				    	 		 value_g[m][n].left = 1;
printf("g[%d][%d] : dddd\n", i, j);
				    			 break;
					}

				}
			}
		}
	}
		
		

/*********************************************************************************************************************************/	

	printf("\n\n");	

	printf("ggg=%d\n",g[0][0]);
	
	for(int i=0;i<49;i++){

	   for(int j=0;j<61;j++){

	      if(map[i][j] == 1) {
			printf("1 ");
			}
	      else {
			printf("  ");
		}

		
	      
	   }
		printf("\n");
	} 


	printf("\n\n\n");

	for(int i=0;i<4;i++){
	   
	   for(int j=0;j<5;j++){

		printf(" %d ",value_g[i][j].count);

	   }  
	   
	   printf("\n\n");
	}

	printf("\n\n\n");

	for(int i=0;i<4;i++){
	   
	   for(int j=0;j<5;j++){
		printf(" %d ",g[i][j]);

	   }  
	   
	   printf("\n\n");
	}

/*	for(int i = 0; i < 4; i++) {
		for(int j = 0; j < 5; j++) {
			printf("%d %d %d %d %d\n", value_g[i][j].up, value_g[i][j].down, value_g[i][j].left, value_g[i][j].right, value_g[i][j].count);
		}
	}*/

	for(int i = 0; i < 4; i++) {
		for(int j = 0; j < 5; j++) {
			if((value_g[i][j].up == 0) && (i != 0)) {
				int space = rand() % 6 + 1;
				for(int k = 0; k < 2; k++) {
					for(int l = 0; l < 4; l++) {
						map[i * 12 + k - 1][j * 12 + l + space] = 0;
					}
				} 
			}
			if(value_g[i][j].left == 0 && j != 0) {
				int space = rand() % 6 + 1;
				for(int k = 0; k < 4; k++) {
					for(int l = 0; l < 2; l++) {
						map[i * 12 + k + space][j * 12 + l - 1] = 0;
					}
				}  
			}
		}
	}

	for(int i=0;i<49;i++){

	   for(int j=0;j<61;j++){

	      if(map[i][j] == 1) {
			printf("1 ");
		}
	      else if(map[i][j] == 2) {
			printf("2 ");
		}
	      else if(map[i][j] == 3) {
			printf("3 ");
		}
	      else if(map[i][j] == 7){
			printf("7 ");
		}
	      else {
			printf("  ");
		}

		
	      
	   }
		printf("\n");
	}

	for(int i = 0; i < 49; i++) {
		for(int j = 0; j < 61; j++) {
			maps[i][j] = map[i][j];
		}
	}

	for(int i = 0; i < 4; i++) {
		for(int j = 0; j < 5; j++) {
			if(g[i][j] == 2) {
				map_start_y = i;
				map_start_x = j;
			}
		}
	}
	monster_set();

	map_rock();

	map_ladder();

	map_floor();

	map_check();
	

}

static void monster_set(void)
{
	printf("\n");
	if(MONSTER==1){
		goto fin;
	}
	int mon_num=1;
	while(1){
	for(int i=0;i<4;i++){
		
		for(int j=0;j<5;j++){
			if(g[i][j]!=1){
				while(1){
					int k = rand() % 10+1;
					int l = rand() % 10+1;

					

					if(map[k+i*12][l+j*12] == 0){
						
						admin_mon[mon_num].tg=NO_TARGET;
						admin_mon[mon_num].x=k+i*12;
						admin_mon[mon_num].y=l+j*12;
						admin_mon[mon_num].cinfo=rand() % 3 +5;
						printf("mon_num=%d\n",mon_num);
						printf("cino=%d\n",admin_mon[mon_num].cinfo);
						printf("x=%d\n",k+i*12);
						printf("y=%d\n",l+j*12);
						printf("g[%d][%d]\n\n",i,j);

						mon_num++;
						if(mon_num==MONSTER){
							goto fin;
						}
						break;
					}
					

					
				}
			}
		}
	}
	}
	fin: ;

}


// マップ上にオブジェクトを置く関数
static void map_rock(void)
{
	printf("map_rock\n");
	for(int i = 0; i < 49; i++) {
		for(int j = 0; j < 61; j++) {
			int check=0;
			int k=0;
			int l=0;	
			if(maps[i][j]==0){
				for(k=0;k<7;k++){
					for(l=0;l<7;l++){

						if(maps[i+k][j+l]==1 || maps[i+k][j+l]==4 ||maps[i+k][j+l]==5 ||maps[i+k][j+l]==7){
							goto GOO_2;
						}
	
						if(k==6 && l==6){//7*7の空間
							check=1;
							goto GOO_4;
						}
					}
				}

				GOO_2: ;
				
				for(k=0;k<5;k++){
					for(l=0;l<5;l++){

						if(maps[i+k][j+l]==1 || maps[i+k][j+l]==4 || maps[i+k][j+l]==5||maps[i+k][j+l]==7){
							goto GOO_3;
						}
	
						if(k==4 && l==4){//5*5の空間
							check=2;
							goto GOO_4;
						}
					}
				}
				
			

				GOO_3: ;

				for(k=0;k<4;k++){
					for(l=0;l<4;l++){

						if(maps[i+k][j+l]==1 || maps[i+k][j+l]==4 || maps[i+k][j+l]==5||maps[i+k][j+l]==7){
							goto GOO_4;
						}
	
						if(k==3 && l==3){//4*4の空間
							check=3;
						}
					}
				}
			
				GOO_4: ;
				
			

			if(check==1){//7:7空間
				for(k=0;k<7;k++){
					for(l=0;l<7;l++){
						if(k==0||k==1||k==5||k==6){
							if(l==0||l==1||l==5||l==6){
							maps[i+k][j+l]=1;
							}
							if(k==1){
							if(l==2||l==3||l==4){
							maps[i+k][j+l]=3;
							}
							}
							if(k==6){
							if(l==2||l==3||l==4){
							maps[i+k+1][j+l]=3;
							maps[i+k+1][j+l]=3;
							}
							}
						}
						
					}
						//maps[i+k][j+l]=5;
						//printf("[%d][%d]",i+k,j+l);
							
					
					
				}
					//printf("\n");
				goto GOO;
			}

			

			if(check==2){//５：５空間
				for(k=0;k<5;k++){
					for(l=0;l<5;l++){
						if(k==0 && l==0){
							maps[i+k][j+l]=3;
						}else if(k==1 && l==0){
							maps[i+k][j+l]=1;
						}else if(k==1 && l==2){
							maps[i+k][j+l]=3;
						}else if(k==1 && l==3){
							maps[i+k][j+l]=1;
						}else if(k==2 && l==3){
							maps[i+k][j+l]=0;
						}else if(k==2 && l==4){
							maps[i+k][j+l]=3;
						}else if(k==3 && l==0){
							maps[i+k][j+l]=3;
						}else if(k==3 && l==1){
							maps[i+k][j+l]=3;
						}else if(k==3 && l==3){
							maps[i+k][j+l]=1;
						}else if(k==3 && l==4){
							maps[i+k][j+l]=1;
						}else if(k==4 && l==0){
							maps[i+k][j+l]=1;
						}else if(k==4 && l==1){
							maps[i+k][j+l]=1;
						}	
						//maps[i+k][j+l]=4;
						//printf("[%d][%d]",i+k,j+l);
							
						
					}
				}
				//printf("\n");
				goto GOO;
			}	

			if(check==3){

			  make_map_portion(i,j,1);
				
			}

		}//if(maps[i][j]==0)のカッコ

		GOO: ;
			
		}
		//printf("\n");
	}
						
}

// マップ上にはしごを作るための関数
static void map_ladder(void)
{
	int y_count = 0;
	int select;

	for(int i = 0; i < 49; i++) {
		for(int j = 0; j < 61; j++) {
			y_count = 0;
			if(maps[i][j] == 0) {
				for(int k = 0; k < 20; k++) {
					if(maps[i + k][j] == 0) {
						y_count++;
					}
					if(maps[i + k][j] != 0) {
						break;
					}
				}
				if(y_count > 11) {
					select = rand() % 2;
					if(select == 0) {
						int f=rand()%8;
						for(int l = 0; l < 5; l++) {
							if(maps[i+l+f][j]!=1 ||maps[i+l+f][j]!=7){
							maps[i + l + f ][j] = 2;
							}
						}
						y_count = 0;
						j++;
					}
					else {
						y_count = 0;
					}
				}
			}
			if(maps[i][j] == 2) {
				j += 3;
			}
		}
	}
}

//マップ上にうす床を作るための関数	
static void map_floor(void)
{
	for(int i = 1; i < 46; i++) {//49
		//printf("s");
		/*if(i % 12 == 0){
			goto bre;
		}*/
		for(int j = 2; j < 59; j++) {//1-61
		  /* if(j % 12 == 0){
			goto bre_j;
		   }*/

		   if(maps[i][j]==1 && maps[i-1][j]==0){//map[i][j]==床その上が空間のとき
			//printf("q[%d][%d]",i,j);
			goto bre_j;
		   }

		   int check=0;
		
		   if(maps[i][j-1]== 0){//左側に床をつける
			check=1;
		   }
		   if(maps[i][j+1]== 0){//右側に床をつける
			if(check==1){
			    //printf("c[%d][%d]",i,j);
			   goto bre_j;//あとで考える
			   //check==3;
			}

			check=2;
		   }

		   switch(check){
			case 1: ;//printf("c1[%d][%d]",i,j);
				 //printf("maps[%d][%d]=%d ",i+4,j-2,maps[i+4][j-2]);
				 //printf("maps[%d][%d]=%d\n",i+4,j-1,maps[i+4][j-1]);	   
		   if(maps[i+4][j-2]==0 && maps[i+4][j-1]==0){
			//printf("www");
			if(maps[i+4][j-3]==1 || maps[i+4][j]==1){
			for(int k=2;k>0;k--){
				if(maps[i+3][j-k]==0){			
				maps[i+4][j-k]=3;
				//printf("map change:[%d][%d]\n",i+3,j-k);
				}
				else if(maps[i+3][j-k]==1){
				maps[i+4][j-k]=1;
				}
			}
			}
			else if(maps[i+4][j-3]==0 && maps[i+4][j]==0){
				int k=4;
				while(maps[i+4][j-k]!=1){
					if(maps[i+3][j-k]==1){
						maps[i+4][j-k]=1;
						k--;
						break;
					}

					k++;
				}
					
					
				for(int d=k;d>0;d--){
					if(maps[i+3][j-d]==0){
						maps[i+4][j-d]=3;
					}
				}

					
			}
		
			
		   }
		   else if(maps[i+4][j-2]==1 && maps[i+4][j-1]==0){
			maps[i+4][j-1]=3;
		   }

		   break;

			case 2: ;//printf("c2[%d][%d]",i,j);
		   if(maps[i+4][j+2]==0 && maps[i+4][j+1]==0){
			if(maps[i+4][j+3]==1 || maps[i+4][j] == 1){
			for(int k=2;k>0;k--){	
				if(maps[i+3][j+k]==0){		
				maps[i+4][j+k]=3;
				//printf("map change:[%d][%d]\n",i+3,j+k);
				}			
	
			}
			}
		   	else if(maps[i+4][j+3]==0 && maps[i+4][j]==0){
				int k=4;
				while(maps[i+4][j+k]!=1){
					if(maps[i+3][j+k]==1){
						maps[i+4][j+k]=1;
						k--;
						break;
					}
					

					k++;
				}
					
					
				for(int d=k;d>0;d--){
					if(maps[i+3][j+d]==0){
						maps[i+4][j+d]=3;
					}
				}

					
			}
		   	
		   }
		   else if(maps[i+4][j+2]==1 && maps[i+4][j+1]==0){
			maps[i+4][j+1]=3;
		   }
		   break;

		   }	

		bre_j: ;				
				
	      }

		//printf("\n\n");
		bre: ;
	}
}
				
static void map_check(void){
			
	for(int i = 0; i < 49; i++) {
		for(int j = 0; j < 61; j++) {
			if(maps[i][j] == 3 /*||maps[i][j]==13*/) {
				if(maps[i-1][j]==1){
					maps[i][j]=0;
				}
				else if(maps[i][j-1]==0 ||maps[i][j+1]==0){
					maps[i][j]=0;
				}
			}
			else if(maps[i][j]==7){
				if(maps[i+1][j]==0){
					maps[i+1][j]=3;
				}
			}
			
		}
	}
}
				




		















	
