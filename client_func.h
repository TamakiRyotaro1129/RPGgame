/*****************************************************************
ファイル名	: client_func.h
機能		: クライアントの外部関数の定義
*****************************************************************/


#ifndef _CLIENT_FUNC_H_
#define _CLIENT_FUNC_H_

#include"common.h"

extern int GAMEStts;
extern Chara player[4];

extern Chara monster[MONSTER];

extern int clientID;
extern int CHARANUM;
extern int Monster_Num; // モンスターの総数


/* client_net.c */
extern int SetUpClient(char* hostName,int *clientID,int *num,char clientName[][MAX_NAME_SIZE]);
extern void CloseSoc(void);
extern int RecvIntData(int *intData);
extern void SendData(void *data,int dataSize);
extern int SendRecvManager(void);
extern int SendChatManager(void);
extern int RecvData(void *data,int dataSize);

/* client_win.c */
extern int KANWindows(void);
extern void selectEvent(void);
extern int InitWindows(int clientID,int num,char name[][MAX_NAME_SIZE]);
extern void DestroyWindow(void);
extern void WindowEvent(int num);
extern void DrawRectangle(int x,int y,int width,int height);
extern void judge_janken(int x);
extern void DrawDiamond(int x,int y,int height);
extern void render_map(int mapss[100][100],int map_start_x,int map_start_y);
extern void ReMake(int mapss[100][100], int map_start_x, int map_start_y);



/* client_command.c */
extern int ExecuteCommand(char command);
extern void SendRectangleCommand(void);
extern void SendKyouyaSanderCommand(void);
extern void SendEndCommand(void);
extern int input_command(void); 
extern int mapss[100][100];
extern void Charainfo_command(PlayerInfo info);
extern void TargetInfo_command(int pos,int moster_pos);
extern void moninfo_command(MonsterInfo info,int monster_pos);
extern void mon_atk_info_command(MonatkInfo info,int num,int flag);
extern void gotoboss_command(int flag);
#endif
