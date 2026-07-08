/*****************************************************************
ファイル名	: client_command.c
機能		: クライアントのコマンド処理
*****************************************************************/

#include"common.h"
#include"client_func.h"

static void SetIntData2DataBlock(void *data,int intData,int *dataSize);
static void SetCharData2DataBlock(void *data,char charData,int *dataSize);
static void RecvjankenData(void);
static void RecvRectangleData(void);
static void RecvDiamondData(void);
static void RecvKyouyaSanderData(int flag);
static void SetCONTAINERData2DataBlock(void *data,CONTAINER con,int *dataSize);
static void SetPlayerInfoData2DataBlock(void *data,PlayerInfo pl,int *dataSize);
static void SetMonsterInfoData2DataBlock(void *data,MonsterInfo ml,int *dataSize);
static void SetMonATKInfoData2DataBlock(void *data,MonatkInfo ml,int *dataSize);
static void data_update_pl(PlayerInfo pl);
static void data_update_ml(MonsterInfo ml, int mon_pos);
static void data_update_ma(MonatkInfo ma, int mon_flag, int mon_num);

//カン（１／２５）
MUSIC_number mu;
int mapss[100][100];
Chara Player[4];
Chara monster[MONSTER];
int GAMEStts;


/*****************************************************************
関数名	: ExecuteCommand
機能	: サーバーから送られてきたコマンドを元に，
		  引き数を受信し，実行する
引数	: char	command		: コマンド
出力	: プログラム終了コマンドがおくられてきた時には0を返す．
		  それ以外は1を返す
*****************************************************************/
int ExecuteCommand(char command)
{
    int b[49][61];
    int	endFlag = 1;
#ifndef NDEBUG
    printf("#####\n");
    printf("ExecuteCommand()\n");
    printf("command = %c\n",command);
#endif
   	switch(command){
		case END_COMMAND:
			endFlag = 0;
			break;
		case KYOUYASANDER_COMMAND:
			RecvKyouyaSanderData(1);
			break;
		case download_fin_command:
			GAMEStts=4;
			printf("gs=4\n");
			break;
		case kyouyasander_command:
			GAMEStts=3;
			RecvKyouyaSanderData(2);
			break;

		case CHAT_COMMAND: ;//セミコロンをつけないとCONTAINER ~;の文に,case ~:のラベルがつくという様に認識される.
			
			
  			CONTAINER data;
 
  			memset(&data, 0, sizeof(CONTAINER));
  			
			RecvData(&data,sizeof(data));
			
			//printf("%s\n",data.command);//printfで表示するとsegment fault:commandはdefineで定義している.
			
  			switch (data.command) {
  			 case MESSAGE_COMMAND:
    				fprintf(stderr, "\ngot a massage.  :%s\n",data.message);
				break;   
			
			case QUIT_COMMAND:
				endFlag = 0;
   				 break;
			}
			
			break;
		
		case INFO_CHARA_COMMAND:  ;
			PlayerInfo pl;
		
			memset(&pl, 0, sizeof(PlayerInfo));
			RecvData(&pl,sizeof(PlayerInfo));

			//printf("cid=%d\n",pl.cid);
			//printf("x=%d y=%d\n",pl.xx,pl.yy);

			/*switch(pl.x){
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
			/*switch(pl.direction){
			   case rright:printf("dir:right ");break;
			   case lleft:printf("dir:left ");break;
			}
			switch(pl.attack1){
			   case false:printf("no attack");break;
			   case true:printf("do attack");break;
			}
			printf("\n\n");*/

			data_update_pl(pl);

			//draw_chara(pl);

			break;

		case TARGET_COMMAND: ;
		  int monster_pos;
		  RecvIntData(&monster_pos);
		  RecvIntData(&monster[monster_pos].tg);
		  printf("mon[%d].tg=%d\n",monster_pos,monster[monster_pos].tg);


		  break;

		 case info_monster_command: ;
		 int mon_pos;
		RecvData(&mon_pos,sizeof(mon_pos));
		
	
		MonsterInfo ml;
		memset(&ml, 0, sizeof(MonsterInfo));
		
		RecvData(&ml,sizeof(MonsterInfo));
		

			/*printf("monster_id=%d\n",mon_pos);
			printf("x=%d y=%d\n",ml.xx,ml.yy);
						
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

			data_update_ml(ml, mon_pos);

		
		

		break;	

		case mon_atk_command: ;
		int mon_flag;
		int mon_num;
		RecvIntData(&mon_flag);//flag
		
		RecvIntData(&mon_num);//num


		MonatkInfo ma;
		memset(&ma, 0, sizeof(MonatkInfo));
		
		RecvData(&ma,sizeof(MonatkInfo));
		printf("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\n");
		/*printf("%d\n", mon_num);
		printf("%d\n", mon_flag);*/
		/*if(pos==5){
			printf("monster_id=%d\n",mon_num);
			printf("x=%d y=%d\n",ma.xx,ma.yy);
						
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
			printf("\n\n");
		}*/
		printf("%d %d %d %d\n", ma.xx, ma.yy, ma.hp, ma.cid);
		data_update_ma(ma, mon_flag, mon_num);

		break;
	
				
			
	   
   	 }

  /*  for(int i = 0; i < 49; i++) {
	for(int j = 0;j < 61; j++) {
		RecvIntData(&b[i][j]);
	}
    }
for(int i = 0; i < 49; i++) {
	for(int j = 0; j < 61; j++) {
		printf("%d", b[i][j]);
	}
	printf("\n");
}
*/
	
    return endFlag;
}


static void data_update_pl(PlayerInfo pl){
	


			player[pl.cid].x=pl.xx;
			player[pl.cid].y=pl.yy;
			player[pl.cid].hp=pl.hp;
			/*
			switch(pl.x){
			   case decrease:player[pl.cid].x-=1; break;
			   case increase:player[pl.cid].x+=1; break;
			}
			switch(pl.y){
			   case decrease:player[pl.cid].y-=1; break;
			   case increase:player[pl.cid].y+=1; break;
			}
			*/
			switch(pl.direction){
			   case rright:player[pl.cid].direction=0; break;
			   case lleft:player[pl.cid].direction=1; break;
			}
			switch(pl.attack1){
			   case false:player[pl.cid].attack1=0;break;
			   case true:player[pl.cid].attack1=1;break;
			}
			switch(pl.stts){
			   case false:player[pl.cid].stts=1;break;
			   case true:player[pl.cid].stts=0;break;
			}
			switch(pl.attack2) {
			  case false:player[pl.cid].attack2 = 0; break;
			  case true:player[pl.cid].attack2 = 1; break;
			}
			switch(pl.attack2_act) {
			  case true:player[pl.cid].attack2 = 3; break;
			}
			switch(pl.ladder) {
			  case false:player[pl.cid].judge_ladder = 0; break;
			  case true:player[pl.cid].judge_ladder = 1; break;
			}
		
//xが４回に一回　yが３回に一回
}

static void data_update_ml(MonsterInfo ml, int mon_pos){
	


			monster[mon_pos].x=ml.xx;
			monster[mon_pos].y=ml.yy;
			monster[mon_pos].hp=ml.hp;
			monster[mon_pos].other_pattern = ml.pattern;
			/*
			switch(pl.x){
			   case decrease:player[pl.cid].x-=1; break;
			   case increase:player[pl.cid].x+=1; break;
			}
			switch(pl.y){
			   case decrease:player[pl.cid].y-=1; break;
			   case increase:player[pl.cid].y+=1; break;
			}
			*/
			switch(ml.direction){
			   case rright:monster[mon_pos].direction=0; break;
			   case lleft:monster[mon_pos].direction=1; break;
			}
			switch(ml.attack1){
			   case false:monster[mon_pos].attack1=0;break;
			   case true:monster[mon_pos].attack1=1;break;
			}
			if(monster[mon_pos].Chara_info == dog) {
				switch(ml.attack2) {
				  case false:monster[mon_pos].attack2 = 0;
				  case true:monster[mon_pos].attack2 = 2;
				}
			}
			else if(monster[mon_pos].Chara_info == golem) {
				
			}
			else {
				monster[mon_pos].attack2 = 0;
			}
		
//xが４回に一回　yが３回に一回
}

static void data_update_ma(MonatkInfo ma, int mon_flag, int mon_num) {

			printf("%d %d %d\n",ma.cid, mon_num, mon_flag); 

			if(mon_flag == 0) { // 犬の斬撃
				monster[ma.cid].zangeki[mon_num].x = ma.xx;
				monster[ma.cid].zangeki[mon_num].y = ma.yy;
				monster[ma.cid].zangeki[mon_num].dst.w = ma.dst_w;
				monster[ma.cid].zangeki[mon_num].dst.h = ma.dst_h;
				monster[ma.cid].zangeki[mon_num].hp = ma.hp;
				switch(ma.direction) {
				  case rright:monster[ma.cid].zangeki[mon_num].direction = 1; break;
				  case lleft:monster[ma.cid].zangeki[mon_num].direction = 0; break;
				}
			}
			else if(mon_flag == 1) { // 犬の炎
				monster[ma.cid].fire[mon_num].x = ma.xx;
				monster[ma.cid].fire[mon_num].y = ma.yy;
				monster[ma.cid].fire[mon_num].dst.w = ma.dst_w;
				monster[ma.cid].fire[mon_num].dst.h = ma.dst_h;
				monster[ma.cid].fire[mon_num].hp = ma.hp;
				//monster[ma.cid].fire[mon_num].direction = ma.direction;
			}
			else if(mon_flag == 2) { // ゴーレムの岩
				monster[ma.cid].rock[mon_num].x = ma.xx;
				monster[ma.cid].rock[mon_num].y = ma.yy;
				monster[ma.cid].rock[mon_num].dst.w = ma.dst_w;
				monster[ma.cid].rock[mon_num].dst.h = ma.dst_h;
				monster[ma.cid].rock[mon_num].hp = ma.hp;
				//monster[ma.cid].rock[mon_num].direction = ma.direction;
			}
}

void gotoboss_command(int flag){//1:boss,2:wait time//
	
	int	endFlag = 1;
  unsigned char	data[MAX_DATA];
  int dataSize = 0;

  //アシカン（１／７）
	SE(BGM_Boss);
 
    // コマンドのセット 
    SetCharData2DataBlock(data,kyouyasander_command,&dataSize);
	
 if(flag==1){
    //flag情報のセット
    SetIntData2DataBlock(data,1,&dataSize);
 }
 else if(flag==2){
    //flag情報のセット
    SetIntData2DataBlock(data,2,&dataSize);
 }	

     SendData(data,dataSize);

}	


void TargetInfo_command(int pos,int monster_pos){
   unsigned char	data[MAX_DATA];
  int dataSize = 0;
 
    // コマンドのセット 
    SetCharData2DataBlock(data,TARGET_COMMAND,&dataSize);

       //targetをしているモンスター番号のセット
     SetIntData2DataBlock(data,monster_pos,&dataSize);

	//targetに取られているクライアント番号のセット
     SetIntData2DataBlock(data,pos,&dataSize);

  
     SendData(data,dataSize);

}


/**************
**************/

void Charainfo_command(PlayerInfo info){
  
  int	endFlag = 1;
  unsigned char	data[MAX_DATA];
  int dataSize = 0;
 
    // コマンドのセット 
    SetCharData2DataBlock(data,INFO_CHARA_COMMAND,&dataSize);

    //キャラ情報のセット
     SetPlayerInfoData2DataBlock(data,info,&dataSize);

     
     SendData(data,dataSize);
	
    
}

void moninfo_command(MonsterInfo info,int monster_pos){
  
  int	endFlag = 1;
  unsigned char	data[MAX_DATA];
  int dataSize = 0;
 
    // コマンドのセット 
    SetCharData2DataBlock(data,info_monster_command,&dataSize);

    //targetをしているモンスター番号のセット
     SetIntData2DataBlock(data,monster_pos,&dataSize);

    //キャラ情報のセット
     SetMonsterInfoData2DataBlock(data,info,&dataSize);

     
     SendData(data,dataSize);
	
    
}

void mon_atk_info_command(MonatkInfo info,int num,int flag){

   int	endFlag = 1;
  unsigned char	data[MAX_DATA];
  int dataSize = 0;

	// コマンドのセット 
    SetCharData2DataBlock(data,mon_atk_command,&dataSize);

    //flagのセット
    SetIntData2DataBlock(data,flag,&dataSize);

    //番号のセット
    SetIntData2DataBlock(data,num,&dataSize);

    //キャラ情報のセット
    SetMonATKInfoData2DataBlock(data,info,&dataSize);

     
     SendData(data,dataSize);
	
}
/*********************************************************
関数名　： input_Command
機能　　： チャットのメッセージ,メッセージコマンド,cid(今はテキトー)を構造体としてサーバーに送る
		　　
引数　　： なし
出力　　： １を返す.０で終了
*************************************************************/

int input_command() {
  unsigned char	data[MAX_DATA];
  int dataSize;
  CONTAINER data_con;
  char com;

	
   dataSize = 0;
    /* コマンドのセット */
    SetCharData2DataBlock(data,CHAT_COMMAND,&dataSize);

  memset(&data_con, 0, sizeof(CONTAINER));
  com = getchar();
  while(getchar()!='\n');

  switch (com) {
  case MESSAGE_COMMAND:
    fprintf(stderr, "Input message: ");
    if (fgets(data_con.message, MAX_LEN_BUFFER, stdin) == NULL) {
      printf("error.\n");
    }

    data_con.command = MESSAGE_COMMAND;
    data_con.message[strlen(data_con.message)-1] = '\0';
    data_con.cid = 0;

	
    SetCONTAINERData2DataBlock(data,data_con,&dataSize);
        /* データの送信 */
	
    SendData(data,dataSize);
	

    break;


    case QUIT_COMMAND:
    data_con.command = QUIT_COMMAND;
    data_con.cid = 0;
    SetCONTAINERData2DataBlock(data,data_con,&dataSize);
        // データの送信 
    SendData(data,dataSize);

    break;
/****************************************************************************************
  case T_MESSAGE_COMMAND:
    input: ;
    fprintf(stderr, "Who do you send a message to ?\n");
    fprintf(stderr,"(Your client number is %d.)\n",pos);
    fprintf(stderr, "Input client id:");
    if(fscanf(stdin,"%d",&data.cid) == NULL){
      fprintf(stderr,"You make input errors. please try again.\n\n");
      char dmy[10];
      gets(dmy);
      goto input;
    }
    
    char dmy[10];
    gets(dmy);//scanfは変換が終わったら入力の残りをそのままにするため改行が内部バッファに残り、これがfgetに受け取られ新たなキー入力を待たずに終了してしまう. なので一度scanf後に改行を取り込むようにする.

    fprintf(stderr, "Input message: ");
    if (fgets(data.message, MAX_LEN_BUFFER, stdin) == NULL) {
      printf("error\n");
    }
	
    data_con.command = T_MESSAGE_COMMAND;
    data_con.message[strlen(data.message)-1] = '\0';
    SendCONTAIERData2DataBlock(data,data_con,&dataSize);
        // データの送信 
    SendData(data,dataSize);

    break;
***************************************************************************************************/
    
  default:
    fprintf(stderr, "%c is not a valid command.\n\n", com);
  }

  return 1;
}

/*********************************************************************
関数名　： SendKyouyaSanderCommand
機能　　： マップデータを送るために
		　　サーバーにデータを要請する
引数　　： なし
出力　　： なし
**********************************************************************/

void SendKyouyaSanderCommand(void)
{

	unsigned char	data[MAX_DATA];
    	int			dataSize;

	 dataSize = 0;
    	/* コマンドのセット */
    	SetCharData2DataBlock(data,KYOUYASANDER_COMMAND,&dataSize);
    	
    	/* データの送信 */
    	SendData(data,dataSize);

}

/*****************************************************************
関数名	: SendEndCommand
機能	: プログラムの終了を知らせるために，
		  サーバーにデータを送る
引数	: なし
出力	: なし
*****************************************************************/
void SendEndCommand(void)
{
    unsigned char	data[MAX_DATA];
    int			dataSize;

#ifndef NDEBUG
    printf("#####\n");
    printf("SendEndCommand()\n");
#endif
    dataSize = 0;
    /* コマンドのセット */
    SetCharData2DataBlock(data,END_COMMAND,&dataSize);

    /* データの送信 */
    SendData(data,dataSize);

   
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



/******************************************************************
関数名	: SetCONTAINERData2DataBlock
機能	: CONTAINER(構造体)型のデータを送信用データの最後にセットする
引数	: void		*data		: 送信用データ
		  CONTAINER	con		: セットするデータ
		  int		*dataSize	: 送信用データの現在のサイズ
出力	: なし
******************************************************************/
static void SetCONTAINERData2DataBlock(void *data,CONTAINER con,int *dataSize)
{
	//CONTAINER data_con;
 
  	//memset(&data_con, 0, sizeof(CONTAINER));
  	/* 引き数チェック */
   	 assert(data!=NULL);
   	 assert(0<=(*dataSize));

	
	
	/* CONTAINER 型のデータを送信用データの最後にコピーする */
         *(CONTAINER *)(data + (*dataSize)) = con;
	
   
    /* データサイズを増やす */
    (*dataSize) += sizeof(CONTAINER);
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

    /* char 型のデータを送信用データの最後にコピーする */
    *(char *)(data + (*dataSize)) = charData;
    /* データサイズを増やす */
    (*dataSize) += sizeof(char);

}

/****************************************************************
関数名　　： RecvKouyaSanderData
機能　　　： サーバーから受け取ったマップデータ(配列)を表示する
引数　　　： なし
出力　　　： printfで配列を出力
***************************************************************/

static void RecvKyouyaSanderData(int flag)
{
	printf("\n");
	
	int map_start_x;
	int map_start_y;


	for(int i=0;i<49;i++){
	    for(int j=0;j<61;j++){
		mapss[i][j]=0;
		RecvIntData(&mapss[i][j]);
		printf("%d ",mapss[i][j]);
	    }

	printf("\n");
	}
	printf("\n");

	RecvIntData(&map_start_x);
	printf("map_x=%d ",map_start_x);

	RecvIntData(&map_start_y);
	printf("map_y=%d ",map_start_y);

	if(flag == 1) {	
		render_map(mapss,map_start_x,map_start_y);//winへ
		GAMEStts=1;
	}
	if(flag == 2) {
		RecvIntData(&monster[0].Chara_info);
		printf("%d\n", monster[0].Chara_info);
		//render_map(mapss,map_start_x,map_start_y);//winへ
		ReMake(mapss, map_start_x, map_start_y);
		GAMEStts=3;
	}
}

	

	

	




