/*****************************************************************
ファイル名	: client_main.c
機能		: クライアントのメインルーチン
*****************************************************************/

#include<SDL2/SDL.h>
#include"common.h"
#include"client_func.h"

static int NetworkEvent(void *data_aa);
static int UpdateChara(void *data);
static int KANCHANN(void *data );

int GAMEStts;

Chara player[4];

int loop_count;
int	clientID;

SDL_Thread	*thr,*thr2,*thr0;

int CHARANUM=-1;

int main(int argc,char *argv[])
{
    int		num;
    char	name[MAX_CLIENTS][MAX_NAME_SIZE];
    int		endFlag=1;
    int		endflag2=1;
    char	localHostName[]="localhost";
    char	*serverName;
    //int		clientID;
    char str[] = "asd";
    char std[] = "ccc";
    char stu[] = "sdf";

    GAMEStts=0;
	
    /* 引き数チェック */
    if(argc == 1){
    	serverName = localHostName;
    }
    else if(argc == 2){
    	serverName = argv[1];
    }
    else{
		fprintf(stderr, "Usage: %s, Cannot find a Server Name.\n", argv[0]);
		return -1;
    }

	//カン（１／２５）
	if(Init_audio()==0){
		printf("pk\n");
	}

    /* kanchannの作成 */
	thr0 = SDL_CreateThread(KANCHANN,stu, NULL);



    /* サーバーとの接続 */
    if(SetUpClient(serverName,&clientID,&num,name)==-1){
		fprintf(stderr,"setup failed : SetUpClient\n");
		return -1;
	}
    /* ウインドウの初期化 */
	if(InitWindows(clientID,num,name)==-1){
		fprintf(stderr,"setup failed : InitWindows\n");
		return -1;
	}

	
	
	
		 /* ネットワーク処理スレッドの作成 */
	thr = SDL_CreateThread(NetworkEvent,str, &endFlag);

    /* キャラ情報をサーバに送るためのスレッドの作成 */
	thr2 = SDL_CreateThread(UpdateChara,std,&endflag2);
	SDL_DetachThread(thr2);

	printf("bbb\n");
   	SendKyouyaSanderCommand();
 	  /*map生成*/

    player[clientID].fly = 3;
	/* メインイベントループ */
    while(endFlag){
	
	
	if(GAMEStts==1 || GAMEStts==2 || GAMEStts==4||GAMEStts==5)
		WindowEvent(num);
    };

    /* 終了処理 */
	SDL_WaitThread(thr,NULL);
	
	DestroyWindow();
	CloseSoc();

    return 0;
}

/*****************************************************************
関数名  : NetworkEvent
機能    : ネットワークのイベントループ
引数    : void		*data		: 終了判定フラグ
出力    : スレッド終了時に０を返す
*****************************************************************/
static int NetworkEvent(void *data_aa)
{
	int *endFlag;
	
	endFlag = (int*)data_aa;
    while(*endFlag){
        *endFlag = SendRecvManager();
    }
	return 0;
}

/****************************************************************
関数名  : UpdateChara
機能    : キャラの更新(今はチャット)
引数    : void		*data		: 終了判定フラグ
出力    : スレッド終了時に０を返す
****************************************************************/
static int UpdateChara(void *data )
{
	
	int *endflag2;
	endflag2 = (int*)data;
   while(*endflag2){
	
	*endflag2 = SendChatManager();
   }
	return 0;
}


static int KANCHANN(void *data_ex )
{
	
	printf("chara=%d\n",CHARANUM);
	CHARANUM = KANWindows();
	printf("##1\n");
if(CHARANUM ==-1){
		fprintf(stderr,"setup failed : InitWindows\n");
		return -1;
	}
	printf("##2\n");
	printf("chara=%d",CHARANUM);
	printf("##3\n");

	//SDL_WaitThread(thr0,NULL);
	return 0;


}//main文の終わり






