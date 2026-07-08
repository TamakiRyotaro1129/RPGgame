/*****************************************************************
ファイル名	: common.h
機能		: サーバーとクライアントで使用する定数の宣言を行う
*****************************************************************/

#ifndef _COMMON_H_
#define _COMMON_H_

#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<sys/types.h>
#include<assert.h>
#include<math.h>
#include <SDL2/SDL.h>
#include<stdbool.h>

#define PI 3.141592

typedef enum {
    Knight   = 0,
    Mage     = 1,
    Ninja    = 2,
    Eater    = 3,
    Ch_Num   = 4
} Ch_number;

//アシカン（第９週）
typedef enum {
    Stop       = 0,
    BGM_Start  = 1,
    BGM_Field  = 2,
    BGM_Boss   = 3,
    SE_Select  = 4,
	SE_Enter   = 5,
	SE_Attack  = 6,
	SE_Throw   = 7,
	SE_Junp    = 8

} MUSIC_number;

#define PORT			(u_short)8888	/* ポート番号 */

#define MAX_CLIENTS		4				/* クライアント数の最大値 */
#define MAX_NAME_SIZE	10 				/* ユーザー名の最大値*/

#define MAX_DATA		20000				/* 送受信するデータの最大値 */

#define END_COMMAND		'E'		  		/* プログラム終了コマンド */
#define CHAT_COMMAND	'C'				/* チャットコマンド */
#define RECT_COMMAND	'R'				/* 四角表示コマンド */
#define DIAMOND_COMMAND	'D'				/* 菱形表示コマンド */
#define JUDGEMENT_COMMAND 'J'				/* 判定表示コマンド */
#define KYOUYASANDER_COMMAND 'K'
#define kyouyasander_command 'k'
#define download_fin_command 'd'

//チャット

#define DEFAULT_PORT 51000
#define MAX_LEN_NAME 10
#define MAX_NUM_CLIENTS 5
#define MAX_LEN_BUFFER 256
#define MAX_LEN_ADDR 32
#define BROADCAST -1

#define MESSAGE_COMMAND           'M'
#define QUIT_COMMAND              'Q'
//#define S_MESSAGE_COMMAND     'S'
//#define T_MESSAGE_COMMAND     'T'

#define MONSTER 40 // モンスターの数
#define MONSTER2 1 // 中ボス部屋におけるモンスターの数

//キャラ情報
#define INFO_CHARA_COMMAND     'I'
#define info_monster_command     'i'
#define mon_atk_command 'm'


#define constant 'c'
#define lleft 'l'
#define rright 'r'

#define TARGET_COMMAND       'T'
#define NO_TARGET -2

#define SELECT_CHARA_COMMAND 'S'


typedef enum {

	none = -2, // 存在しない

	knite = 0, //プレイヤー(ナイト)
	witch = 1, // 魔法使い
	ninja = 2, // Ninja
	eater = 3, // 
	skeleton = 4, // 骸骨

	slime = 5,  // スライム
	lizard = 6, // リザード
	bat = 7, // コウモリ
	dog = 8, // 犬
	golem = 9, // ゴーレム

} Chara_info;

typedef struct {

	int x;
	int y;
	SDL_Rect src;
	SDL_Rect dst;
	int hp;

	int wall_hit;
	int sum_x; // x座標に対して,どれだけ進んだのかを格納するための変数

	int direction; // 方向
	int hit; // 当たったのかを判断するための変数

	int flag_fire_init; // 12から30までの炎を出したのかを判断するための変数

	// 情報を送るのかについて判断するための変数
	int flag_zangeki;
	int flag_fire;
	int flag_rock;

} WEAPON;



typedef struct {

	Chara_info Chara_info; // キャラクタ情報

	int stts; // キャラが生きているのかを示す変数
	int prev_stts; // 前

	int x; // プレイヤーのx座標
	int y; // プレイヤーのy座標
	int direction; // プレイヤーが右または左のどこを向いているのかを示す変数
	int judge_ladder; // ハシゴに捕まっているのかを判定するための変数
	int fly; // プレイヤーがジャンプしているのかを示すための変数
	int attack1; // 攻撃をしているのかを判断するための変数
	SDL_Rect src; // キャラクタの通常時のrect
	SDL_Rect dst; // 変わらない(常にウィンドウの決まった位置にいるから, 変わらないのは操作しているプレイヤーのみ)

	SDL_Rect src_attack1; // キャラクタの攻撃時のrect
	SDL_Rect dst_attack1; // 攻撃時(変わらない)
	int attack1_count; // 操作していないキャラの src の値を変えるため(犬も使う)

	int fall_count; // プレイヤーがどれだけ落ちたのかを数えるための変数
	int attack_store_count; // ため攻撃に必要な時間を数えるための変数(魔法使いなど)
	int power; // キャラ固有の攻撃力(通常攻撃)

	int attack2; // プレイヤーの2つ目の攻撃
	SDL_Rect src_attack2; // キャラクタの攻撃時のrect
	SDL_Rect dst_attack2; // 攻撃時(変わらない)
	int power2; // 特殊攻撃時の攻撃力
	int attack2_interval;
	int attack2_excute;

	// eater 専用
	int mode; //slime or lizard
	int judge_pic; // 画像を切り替えるのかを判断する( 0 : なし , 1 : あり)

	SDL_Rect src_ladder; // ハシゴを登っている時のプレイヤーのrect
	int stand_floor; // 下に落ちることができる床の上に立っているのかを表すための変数  (0 : なし  1 : stand)
	int judge_fall; // 落ちているのかを判断するための変数 ( 0 : stand or jump   1 : fall)
	int fall_floor; // 落ちるかの判断するための変数
	int fall_floor_count; // 数える

	int judge_weapon; // 手裏剣 or 骨が当たったのかを判断するための変数
	int angle; // 手裏剣 or 骨の角度
	int weapon_x; // 手裏剣 or 骨のx座標
	int weapon_y; // 手裏剣 or 骨のy座標
	int weapon_direction; // 手裏剣 or 骨の飛ぶ方向
	int distance_count_bonex; //骨 距離 x カウント

	/*
	0 : Fire
	1 : IceBall
	2 : Thunder
	*/
	int magic_mode; // 今,どの魔法をセットしているのかを知るための変数
	int flag_magic; // 魔法が発動しているのかを知るための変数( 0: なし, 1 : あり )
	int magic_time; // 魔法を発動するための待ち時間(魔法によって違う)

	SDL_Rect src_weapon;
	SDL_Rect dst_weapon;


	int hp; // キャラクタのHP
	int max_hp; // キャラごとによって決まるプレイヤーの初期hpの保存
	int attack_one; // 攻撃が一回しか当たらないようにするために
	int attack2_one; // 雷が一回しか当たらないようにするため
	int attack_delay; // モンスターまたはプレイヤーが攻撃した後に次に攻撃するまでの硬直時間(モンスターは攻撃はしてこないが，動いて追いかけてくる)
	int exit; // 出口の前にたっているのかの判定



	int flag_byouga_x; // モンスターを描画するのかをx座標から見るため
	int flag_byouga_y; // モンスターを描画するのかをy座標から見るため
	int flag_byouga; // 最終的に描画するのかを見るため
	int prev_flag_byouga;
	int tg; // モンスターがどのプレイヤーを標的にしているのかを示す変数
	int jump_count; // モンスターがどれだけジャンプしたのかを記憶しておくための変数
	int parts; // モンスターのどの部位がプレイヤーに当たったのかを判断するための変数(コウモリの際に使う)
	int leave_x; // コウモリとプレイヤーが当たった際に遠ざかる距離(x)
	int leave_y; // コウモリとプレイヤーが当たった際に遠ざかる距離(y)

	int prev_x; // 送られてきたキャラ情報と送られてくる前のキャラ情報を比較するための変数(x)
	int prev_y; // (y)
	int stop_count; // キャラの止まっている時間をカウントするための変数
	int judge_stop; // キャラが停止しているのかドウかの判定を行うための変数

	int attack1_num; // 犬の通常攻撃が何回出たのかをカウントするための変数(中ボス用)

	WEAPON zangeki[5]; // 構造体 WEAPON
	WEAPON fire[100]; // 構造体WEAPON
	int fire_num; // 画面上に出ている炎の数
	int fire_angle; // 炎は回転しているとして，その角度

	WEAPON rock[4]; // 構造体WEAPON
	int rock_direction; // 岩の飛ぶ方向

	int pattern; // モンスターの動きのパターン(通常は 0 )
	int other_pattern; // 犬とゴーレムの際に使う

	/* pattern 1 (P 上) */
	int dis_x; // 目的地のx座標
	int prev_playerx; // pattern の値が１に変わった時のプレイヤーのx座標を格納しておくための変数(mapss上で考える)
	int prev_playery; // pattern の値が１に変わった時のプレイヤーのひとつ下の壁のy座標を格納しておくための変数(mapss上で考える)
	int prev_monsterx; // 
	int prev_monstery; // 
	int hit_wall_r; // モンスターの右を調べ続け，壁に当たるまでの数を数える
	int hit_wall_l; // (左)
	int judge_pattern1; // 進行方向が決まったのか,決める変数
	int judge_hit_wall; // 右 or 左を決める( 0 : 右 , 1 : 左)

	/* pattern 2 (P 下) */
	/*int dis_x; // 目的地のx座標
	int prev_monsterx; // 
	int prev_monstery; // 
	int prev_playerx; // pattern の値が１に変わった時のプレイヤーのx座標を格納しておくための変数(mapss上で考える)
	int prev_playery; // pattern の値が１に変わった時のプレイヤーのひとつ下の壁のy座標を格納しておくための変数(mapss上で考える) 
	int judge_hit_wall; // 右 or 左を決める( 0 : 右 , 1 : 左) */
	int hole_l; // (左)
	int hole_r; // (右)
	int judge_pattern2; // 進行方向が決まったのかを確認するための変数

	/* pattern 3 以降は中ボス用 */
	/*int dis_X;
	int prev_monstery; */
	int pattern3_count; // パターン3を何回したのかをカウント
	int pattern3_direction;
	int pattern3_attack; // 攻撃をするのかを判断するための変数
	int pattern3_interval; //
	int pattern3_excute; //
	int excute_time; // 転がり始めるまでの時間
	int dis_y;

	/* pattern 4 */
	/*int dis_X; */
	int pattern4_direction; // どの方向に進むのか
	int pattern4_attack; // 攻撃をするのかを判断するための変数
	int pattern4_excute; // パターン4を実行することができるのかを判断するための変数
	int pattern4_interval; // パターン4を実行することができるまでの時間

	/* pattern 5 */
	/*int dis_x
	int dis_y;*/
	int pattern5_excute; // パターン5を実行することができるのかを判断するための変数
	int pattern5_interval; // パターン5を実行することができるまでの時間
	int pattern5_attack; // 攻撃をするのかを判断するための変数
	int pattern5_angle; // 360度を数えるための変数
	int pattern5_direction;
	


/*
direction の値について
  0 : 右
  1 : 左
*/

/*
hp の値について
  ナイト    : 100
  魔法使い : 60
  Ninja　  : 100
  骸骨     : 100

  スライム  : 30
  リザード　: 
  犬　　　 :
*/


/*
parts の値について(モンスター視点)
  0 : 当たっていない時
  1 : 右
  2 : 左
  3 : 上
  4 : 下
*/

/*
stts の値について
  0 : 生きている
  1 : 死んでいる
*/

} Chara;


typedef struct {
	int xx;
	int yy;
	int cid;
	//char x;
	//char y;
	char direction;
	bool attack1;
	int hp;
	bool stts;
	bool attack2;
	bool attack2_act;
	bool ladder;
	
} PlayerInfo;

typedef struct{
	int xx;
	int yy;
	char direction;
	bool attack1;
	int hp;
	bool attack2;
	int src_x;
	int pattern;
	
} MonsterInfo;

typedef struct {
	int xx;
	int yy;
	int dst_w;
	int dst_h;
	int hp;
	char direction;
	int cid;
} MonatkInfo;



typedef struct {
  int cid;
  char command;
  char message[MAX_LEN_BUFFER];
} CONTAINER;


#endif
