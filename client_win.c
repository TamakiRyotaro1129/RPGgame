/*****************************************************************
ファイル名	: client_win.c
機能		: クライアントのユーザーインターフェース処理
*****************************************************************/

/*
モンスターの動きのモデル
スライム,　リザード,　コウモリ : 特になし
犬 : 第10
ゴーレム : 第27
*/

/*
犬のpattern
3 : 端にいって斬撃
4 : 中央に行って斬撃
体力が 1/4 以下になると炎が出現する
/*

/*
ゴーレムのpattern
体力が 1/4 以下になると岩になって転がりだす
*/

#include <SDL2/SDL.h>
#include <SDL2/SDL2_gfxPrimitives.h>	// 描画関係のヘッダファイル
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>
#include "common.h"
#include "client_func.h"

#define WALL_W 50 // 背景の壁の画像の幅
#define WALL_H 50 // 背景の壁の画像の高さ

#define Playerx 500 // プレイヤーの位置(x座標)
#define Playery 500 // プレイヤーの位置(y座標)
#define Playerw 38  // 読み取るプレイヤー画像の幅
#define Playerh 37  // 読み取るプレイヤー画像の高さ

//#define PI 3.141592 // 円周率

#define FIRE_NUM 12 // 犬の出す炎の数



SDL_Surface* draw;
SDL_Window* window;
SDL_Event event;
	SDL_MouseButtonEvent *mouse;
char window_name[20]={'\0'};
SDL_Joystick *joystick;
static SDL_Renderer *renderer;
TTF_Font *ttf[2];
SDL_Color white = {0xFF, 0xFF, 0xFF}; // 白
SDL_Color black = {0x00, 0x00, 0x00}; // 黒
SDL_Surface *strings_name[4], *strings_hp;

 /* フォント関連 */
static char *gFontFile[] = {
	    "/usr/share/fonts/truetype/freefont/FreeSerifBoldItalic.ttf",
	    "/usr/share/fonts/truetype/freefont/FreeMonoBold.ttf"  
};



//eventループ入る前の定義//
static int loop_count; // ループに何回はいいたのかをカウントするための変数
static int loop_count_attack; // 攻撃時に画像を変えるために数えるための変数



static SDL_Rect gButtonRect[MAX_CLIENTS + 2];

static int CheckButtonNO(int x,int y,int num);

static PlayerInfo info;//サーバに情報を送る構造体
static MonsterInfo moninfo[MONSTER];
static MonatkInfo atk_info;


Chara player[4]; // プレイヤーの構造体
Chara monster[MONSTER]; // モンスターの構造
int GAMEStts; // ゲームステイタス
int clientID; // クライアント番号
int Client_Num; // 全クライアント数
int Monster_Num; // モンスターの総数
static char name_str[4][100]; // プレイヤーの名前を格納しておくための変数
static char player_hp_str[4][10]; // プレイヤーのhpを格納し，ttfを用いて表示するため
SDL_Texture* texture_name[4];
SDL_Texture* texture_hp[4];

static int map_start_x; // マップの始まり
static int map_start_y; // マップの終わり
static SDL_Rect src = {0, 0, 50, 50}; // 壁の画像の読み込みの範囲
static SDL_Rect dst = {0,0,WALL_W,WALL_H}; // 壁の画像を貼るための範囲
static SDL_Rect srcMap={0,0,1000,800}; // ウィンドウ上に移す範囲(map)
static SDL_Rect dstMap={0,0,1000,800}; // マップをどれだけずらすのかを格納しておくためのrect
static int stick_r, stick_l; // ジョイスティックの右または左のどちらを押しているのかを格納しておくための変数
static int stick_u, stick_d; // ジョイスティックの上または下のどちらを押しているのかを格納しておくための変数
static int alive_player; // 生きているプレイヤーを数えるための変数

SDL_Texture* texture;



SDL_Surface* img; // 壁
SDL_Surface* background; // 背景
SDL_Surface* map; // マップ
SDL_Surface* img_ladder; // ハシゴ
SDL_Surface* img_floor; //
SDL_Surface* img_exit; // 出口

SDL_Rect Wall_mask;

// hp を表示する際のrect
static SDL_Rect rectangle_rect;
static SDL_Rect rectangle_dst11;
static SDL_Rect rectangle_dst12;
static SDL_Rect name_src1;
static SDL_Rect name_dst1;
static SDL_Rect rectangle_dst13;
static SDL_Rect hp_src1;
static SDL_Rect hp_dst1;
static SDL_Rect rectangle_dst21;
static SDL_Rect rectangle_dst22;
static SDL_Rect name_src2;
static SDL_Rect name_dst2;
static SDL_Rect rectangle_dst23;
static SDL_Rect hp_src2;
static SDL_Rect hp_dst2;

// 壁
static SDL_Rect wall_mask;
// ハシゴのマスク
static SDL_Rect ladder_mask;
// 出口
static SDL_Rect exit_mask;

// プレイヤーのマスク
static SDL_Rect player_mask_down;
static SDL_Rect player_mask_up;
static SDL_Rect player_mask_left;
static SDL_Rect player_mask_right;
static SDL_Rect player_mask;
static SDL_Rect player_mask_attack;
static SDL_Rect bone_mask;

// モンスターのマスク
static SDL_Rect monster_mask_down;
static SDL_Rect monster_mask_up;
static SDL_Rect monster_mask_left;
static SDL_Rect monster_mask_right;
static SDL_Rect monster_mask;
static SDL_Rect monster_hit_mask_left;
static SDL_Rect monster_hit_mask_right;
static SDL_Rect fire_mask;
static SDL_Rect rock_mask;
static SDL_Rect zangeki_mask;

// マップ生成時に用いるrect
static SDL_Rect src_ladder = {0, 0, 40, 50};
static SDL_Rect dst_ladder = {0, 0, 40, 50};
static SDL_Rect src_floor = {0, 0, 50, 40};
static SDL_Rect dst_floor = {0, 0, 50, 40};
static SDL_Rect src_exit = {0, 0, 40, 37};
static SDL_Rect dst_exit = {0, 0, 40, 37};
static SDL_Rect src_background = {0, 0, 50, 50};
static SDL_Rect dst_background = {0, 0, 50, 50};


// プレイヤーの情報
SDL_Texture* texture_Player_death;
SDL_Texture* texture_Player[5];
SDL_Texture* texture_Player_stand[5];
SDL_Texture* texture_Player_attack1[5];
SDL_Texture* texture_Player_attack2[5];
SDL_Texture* texture_Player_weapon[5];
SDL_Texture* texture_Player_back[5];
SDL_Texture* texture_magic[2];

// ナイト
SDL_Surface* img_playerK;
SDL_Surface* img_playerK_attack1;
SDL_Surface* img_playerK_back; // ハシゴ用
// 魔法使い
SDL_Surface* img_playerM;
SDL_Surface* img_playerM_stand;
SDL_Surface* img_playerM_attack1; // 通常攻撃
SDL_Surface* img_playerM_attack2; // 魔法攻撃
SDL_Surface* img_playerM_back; // ハシゴ用
SDL_Surface* img_playerM_magic1; // 魔法
SDL_Surface* img_playerM_magic2;
SDL_Surface* img_playerM_magic3;
// Ninja
SDL_Surface* img_playerN;
SDL_Surface* img_playerN_stand;
SDL_Surface* img_playerN_attack1;
SDL_Surface* img_playerN_attack2;
SDL_Surface* img_playerN_weapon; // 手裏剣
SDL_Surface* img_playerN_back; // ハシゴ用
// Eater
SDL_Surface* img_playerE;
//SDL_Surface* img_playerE_stand;
SDL_Surface* img_playerE_attack1_1; // 通常もしくはスライムを取り込んだ時
SDL_Surface* img_playerE_attack1_2; // リザードを捕食した時
SDL_Surface* img_playerE_attack2; // 捕食する時
SDL_Surface* img_playerE_back; // ハシゴ用
// 骸骨
SDL_Surface* img_playerS;
SDL_Surface* img_playerS_stand;
SDL_Surface* img_playerS_attack1;
SDL_Surface* img_playerS_attack2;
SDL_Surface* img_playerS_weapon; // 骨
SDL_Surface* img_playerS_back; // ハシゴ用
// 死
SDL_Surface* img_player_death;

static int player_jump; // プレイヤーのジャンプしている距離を記憶しておくための変数
static int flag_wall_right; // 右の壁と右上の壁の当たり判定が同時に起きないための変数
static int flag_wall_down; // 下と右下の壁の当たり判定が同時に起きないようにするための変数
static int flag_wall_monster; // モンスターに対する当たり判定
static int flag_wall_monsterr; // 中ボス用の当たり判定するための変数 (右)
static int flag_wall_monsterl; // (左)
static int flag_wall_monsteru; // (上)
static int flag_wall_monsterd; // (下)

static void monster_Initialize(void); // モンスター情報を初期化するための関数
static void monster_Initialize2(void);

static SDL_Texture* texture_monster[4];
static SDL_Texture* texture_monster_attack[4];

// 中ボスに対するテクスチャ
static SDL_Texture* texture_Bossmonster[2];
static SDL_Texture* texture_Bossmonster_attack1[2];
static SDL_Texture* texture_Bossmonster_attack2[2];
static SDL_Texture* texture_Bossmonster_weapon[2];
static SDL_Texture* texture_Bossmonster_weapon2[2]; // 主に斬撃

// スライム
static SDL_Surface* img_slime;
static SDL_Surface* img_slime_attack;
// リザード
static SDL_Surface* img_lizard;
static SDL_Surface* img_lizard_attack;
// コウモリ
static SDL_Surface* img_bat;
static SDL_Surface* img_bat_attack;
// 犬
static SDL_Surface* img_dog;
static SDL_Surface* img_dog_attack1;
static SDL_Surface* img_dog_attack2;
static SDL_Surface* img_dog_weapon;
static SDL_Surface* img_dog_weapon2;
// ゴーレム
static SDL_Surface* img_golem;
static SDL_Surface* img_golem_attack1;
static SDL_Surface* img_golem_attack2;
static SDL_Surface* img_golem_weapon;

// いろいろな変数
static int i; // ループを回すため
static int j; // ループを回すため
static int x; // Player のmapss上のx
static int y; //               　  y
static int distance_x; // モンスターとプレイヤーの距離(x)
static int distance_y; //                         (y)
static int monster_x; // 
static int monster_y; // 
static int fire_x; // fire の(x)座標  mapss上
static int fire_y; //        (y)
static int rock_x; // rock の(x)座標  mapss上
static int rock_y; //        (y)
static int player_distance_x; // 
static int player_distance_y; //
static int prev_player_x; // 変化する前のプレイヤーキャラのx座標を一時的に保存するための変数
static int prev_player_y; // 変化する前のプレイヤーキャラのy座標を一時的に保存するための変数
static double slope; // 傾きを求めるための変数





/****画像サーフェスの宣言*********************************************************************/
    SDL_Surface* img_player0;           //ナイトの画像
    SDL_Surface* img_player1;           //魔法使いの画像
    SDL_Surface* img_player2;           //ニンジャの画像    
    SDL_Surface* img_player3;           //変身者の画像
/**********************************************************************************************/


    //キャラクタの座標
    SDL_Rect src_chimg = {0, 0, 40, 40};
	SDL_Rect dst_chimg = {75, 550, 100, 100};
    //矢印の座標
    SDL_Rect src_select = {0, 0, 20, 20};
    SDL_Rect dst_select = {65, 600, 20, 20};

//メイン文！！！！！！！！！！
int KANWindows(void)
{
 //リスト
    Ch_number a;            //Knightとか使うためのやつ
    int game = 0;           //ゲームの状態確認のための変数

    unsigned int roop;      //ループを数える変数
    Uint8 gradation = 225;  //α値を使ったグラデーションのための変数
    float sin_v = 0;        //sin関数の値を入れ込む変数

    int select = 0;         //（キャラクタ貼り付けのときに計算を楽にさせる入れ物）
    int ch_select = 0;      //選んでいるキャラクタがなにであるかを示す変数
    SDL_bool ch_flog = 0;   //（キャラクタの貼り付けする際のフラグ）
	SDL_Joystick *joystick_kan;//（アシカン１／２５）

    printf("11\n");


    //SDL_Event event; // SDLによるイベントを検知するための構造体





    //SDLの初期化
    SDL_Init(SDL_INIT_VIDEO | IMG_INIT_PNG);

 printf("22\n");

    ////////文字描画宣言/////////////////////////////////////////////////////////////////////////
    TTF_Init(); // TrueTypeフォントを用いるための初期化
    SDL_Surface* strings_title; // サーフェイス（メインメモリ上の描画データ）を格納する構造体
    SDL_Surface* strings_botton;
    TTF_Font* font; // TrueTypeフォントデータを格納する構造体

    SDL_Color black = {0x00, 0x00, 0x00, 0x00};	// フォントの色を指定するための構造体（黒色）
    SDL_Color yellow = {243 ,225, 0, 0};

    SDL_Rect src_strings = {0, 0, 0, 0};
    SDL_Rect dst_strings = {245, 150, 500, 150};
    SDL_Rect dst_s = {150, 420, 700, 60};
	
    font = TTF_OpenFont("KH-Dot-Dougenzaka-16.ttf", 100); //フォントを100ポイントで使用（読み込み）
    if(font == NULL){
        exit(-1);
    }
    strings_title = TTF_RenderUTF8_Blended(font, "Abenteuer", black);
    //読み込んだ文字の大きさに対して幅と高さを入手
    src_strings.w = strings_title->w;
    src_strings.h = strings_title->h; 
    strings_botton = TTF_RenderUTF8_Blended(font, "PRESS ANY BOTTON", yellow);
    src_strings.w = strings_botton->w;
    src_strings.h = strings_botton->h; 
    /////////////////////////////////////////////////////////////////////////////////////////////


    ///画像をそれぞれのサーフェスに格納//////////////////////////////////////////////////////////
    SDL_Surface* img_bg = IMG_Load("bg.png");
    SDL_Surface* arrow_r = IMG_Load("vecter.png");
    img_player0 = IMG_Load("Knite/Knite-Walk.png");           //ナイトの画像
    img_player1 = IMG_Load("Mage/Mage-stand-r.png");           //魔法使いの画像
    img_player2 = IMG_Load("Ninja/Ninja-Run.png");           //ニンジャの画像    
    img_player3 = IMG_Load("Eater/Eater-Stand.png");           //変身者の画像
    //////////////////////////////////////////////////////////////////////////////////////////////

//アシカン（１２／１４）
    // ウィンドウ生成・表示
    window = SDL_CreateWindow("Test",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,1000,800,0);
    // レンダリングコンテキスト（RC）作成
    renderer = SDL_CreateRenderer(window, -1, 0);
//SDL_RENDERER_SOFTWARE
    joystick_kan = SDL_JoystickOpen(0);//（アシカン１／２５）


/*****テクスチャの生成********************************************************************************/
    SDL_Texture* texture_bg;
    SDL_Texture* texture_arrow;
    SDL_Texture* texture_chara[4];
    SDL_Texture* texture_title;
    SDL_Texture* texture_start;
/*****************************************************************************************************/


/////テクスチャとサーフェスの対応付け////////////////////////////////////////////////////////////////
texture_bg = SDL_CreateTextureFromSurface(renderer,img_bg);

texture_title = SDL_CreateTextureFromSurface(renderer, strings_title);
texture_start = SDL_CreateTextureFromSurface(renderer, strings_botton);
texture_chara[0] = SDL_CreateTextureFromSurface(renderer, img_player0);
texture_chara[1] = SDL_CreateTextureFromSurface(renderer, img_player1);
texture_chara[2] = SDL_CreateTextureFromSurface(renderer, img_player2);
texture_chara[3] = SDL_CreateTextureFromSurface(renderer, img_player3);
texture_arrow = SDL_CreateTextureFromSurface(renderer, arrow_r);
/////////////////////////////////////////////////////////////////////////////////////////////////////


/////メモリ解放のためのサーフェス開放////////////////////////////////////////////////////////////////////////////////////////////
SDL_FreeSurface(strings_title);
SDL_FreeSurface(strings_botton);
SDL_FreeSurface(img_player0);
SDL_FreeSurface(img_player1);
SDL_FreeSurface(img_player2);
SDL_FreeSurface(img_player3);
SDL_FreeSurface(img_bg);
SDL_FreeSurface(arrow_r);
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


//カン（１／２５）
	SE(BGM_Start);
	printf("33\n");

 //無限ループ突入   
    while(1){

        
        // イベント検知
        if(SDL_PollEvent(&event)){
            switch (event.type) {


			//カン（１／２５）
			case SDL_JOYAXISMOTION:

				//左右キーの操作
				if(event.jaxis.axis == 0){
					
					if(event.jaxis.value < 0){	//左キー操作
						//事始め
	                    if(game == 0){
							SE(SE_Enter);//アシカン（１２／２１）
    	                game = 1;
        	            }

						//キャラクタ選択処理
	                    if(ch_select == Knight){
							SE(SE_Select);//アシカン（１２／２１）
    	                    ch_select = Eater;
        	            }else{
							SE(SE_Select);//アシカン（１２／２１）
            	            ch_select--;
                	    }
                    	ch_flog = 1;

    
					}
					if(event.jaxis.value > 0){	//右キー操作
					
						//事始め
    	                if(game == 0){
							SE(SE_Enter);//アシカン（１２／２１）
        	            game = 1;
            	        }

	                    //キャラクタ選択処理
    	    	        if(ch_select == Eater){
							SE(SE_Select);//アシカン（１２／２１）
        	    	        ch_select = Knight;
            		    }else{
							SE(SE_Select);//アシカン（１２／２１）
                		    ch_select++;
                    	}
        	      	    ch_flog = 1;
					
					}
					if(event.jaxis.value == 0) { //ニュートラルのとき
						
					}

				}else if(event.jaxis.axis == 1){
					//上キー操作
					if(event.jaxis.value < 0){
						//event.jaxis.value = 0;
					}
					//下キー操作
					if(event.jaxis.value > 0){
						//event.jaxis.value = 0;
					}
					//ニュートラルのとき
					if(event.jaxis.value == 0) {
						
					}
					

				}
			break;

			case SDL_JOYBUTTONDOWN:
	
					//真ん中の12ボタンを押したとき
					if(event.jbutton.button == 11){
						//事始め
                    	if(game == 0){
							SE(SE_Enter);//アシカン（１２／２１）
                    	game = 1;
                    	}
					}
	
					//下の3ボタンを押したとき
					if(event.jbutton.button == 2){
						//事始め
                    	if(game == 0){
							SE(SE_Enter);//アシカン（１２／２１）
                    	game = 1;
                    	}
					}
	
					// 上のボタン2を押した時
					if(event.jbutton.button == 1) {
						//事始め
                    	if(game == 0){
							SE(SE_Enter);//アシカン（１２／２１）
                    	game = 1;
                    	}	
		
					}

					// 右のボタン4を押した時
					if(event.jbutton.button == 3) {
						
						if(game == 1){
							// 終了処理
							SE(Stop);//アシカン（１２／２１）
							SDL_JoystickClose(joystick_kan); //（アシカン１２／１７）
		                    TTF_CloseFont(font);            // 使用したフォントを閉じる
	    	                //テクスチャ開放
    	    	            SDL_DestroyTexture(texture_title);     
        	    	        SDL_DestroyTexture(texture_start);
	        	            SDL_DestroyTexture(texture_bg);
    	        	        SDL_DestroyTexture(texture_arrow);
        	        	    for(int i = 0; i < 4; i++)
            	        	    SDL_DestroyTexture(texture_chara[i]);

							return ch_select;	
						}
				
						//事始め
                    	if(game == 0){
							SE(SE_Enter);//アシカン（１２／２１）
                    	game = 1;
						}
						
					}

					// 左の1ボタンを押した時
					if(event.jbutton.button == 0) {
						//事始め
                    	if(game == 0){
							SE(SE_Enter);//アシカン（１２／２１）
                    	game = 1;
                    	}
					}
	
					break;/*ボタン操作case分のbreak!*/     

			/*	// ジョイパッドボタン操作(離す)
				case SDL_JOYBUTTONUP:
	
					// ボタン7を話した時
					if(event.jbutton.button == 6) {
						if(player[clientID].attack2 == 1) {
							player[clientID].attack2 = 2;
						}
					}
	
					break;
			*/
		//カン終了（１／２５）


            case SDL_MOUSEBUTTONDOWN:
                //事始め
                if(game == 0){
                    game = 1;
                }
                    break;

            case SDL_KEYDOWN:
                // 十字キー操作
                switch(event.key.keysym.sym){
                case SDLK_UP:
                    //事始め
                    if(game == 0){
                    game = 1;
                    }    
                    break;

                case SDLK_DOWN:
                    //事始め
                    if(game == 0){
                    game = 1;
                    }
                    break;
                    
                case SDLK_RIGHT:
                    //事始め
                    if(game == 0){
                    game = 1;
                    }

                    //キャラクタ選択処理
                    if(ch_select == Eater){
                        ch_select = Knight;
                    }else{
                        ch_select++;
                    }
                    ch_flog = 1;

                    break;

                case SDLK_LEFT:
                    //事始め
                    if(game == 0){
                    game = 1;
                    }

                    //キャラクタ選択処理
                    if(ch_select == Knight){
                        ch_select = Eater;
                    }else{
                        ch_select--;
                    }
                    ch_flog = 1;

                    break;


                case SDLK_ESCAPE:

                    printf("Terminated.\n");
                 // 終了処理
                    TTF_CloseFont(font);            // 使用したフォントを閉じる
                    //テクスチャ開放
                    SDL_DestroyTexture(texture_title);     
                    SDL_DestroyTexture(texture_start);
                    SDL_DestroyTexture(texture_bg);
                    SDL_DestroyTexture(texture_arrow);
                    for(int i = 0; i < 4; i++)
                        SDL_DestroyTexture(texture_chara[i]);

                    SDL_DestroyRenderer(renderer);
                    SDL_DestroyWindow(window);
                    TTF_Quit();	// TTFライブラリの使用を終了
                    IMG_Quit(); // IMGライブラリの利用終了
                    SDL_Quit();
                    return 0;

                    break;
                

		case SDLK_y:
			  printf("Terminated.\n");
                 // 終了処理
                    TTF_CloseFont(font);            // 使用したフォントを閉じる
                    //テクスチャ開放
                    SDL_DestroyTexture(texture_title);     
                    SDL_DestroyTexture(texture_start);
                    SDL_DestroyTexture(texture_bg);
                    SDL_DestroyTexture(texture_arrow);
                    for(int i = 0; i < 4; i++)
                        SDL_DestroyTexture(texture_chara[i]);

					//アシカン（１２／１４）
                    //SDL_DestroyRenderer(renderer);
                    //SDL_DestroyWindow(window);
                    //TTF_Quit();	// TTFライブラリの使用を終了
                    //IMG_Quit(); // IMGライブラリの利用終了
                    //SDL_Quit();
			return ch_select;
			
			break;

		}

                break;//キーボードの押し込みのbreak

            }//PCでのボタンイベントswitch文の終了

        }//if(SDL_PollEvent(&event))の終了







////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////☆描☆画☆処☆理☆//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



    //背景画を貼り付け
	SDL_RenderCopy(renderer, texture_bg, NULL, NULL);



    /*****文字描画処理************************************************************************/
    
    //タイトル貼り付け
    SDL_RenderCopy(renderer, texture_title, &src_strings, &dst_strings); //レンダラーにテクスチャを貼り付け

    //press any bottonのチカチカ
    if(game == 0){
        gradation = (128 * sin_v) + 128;
        SDL_SetTextureAlphaMod(texture_start, gradation);//テクスチャのα値を変化
        SDL_RenderCopy(renderer, texture_start, &src_strings, &dst_s); //
    }
    /******************************************************************************************/


    //キャラクタ描画処理
    if(game == 1){
        SDL_RenderCopy(renderer, texture_chara[0], &src_chimg, &dst_chimg);
        dst_chimg.x += 250;
        SDL_RenderCopy(renderer, texture_chara[1], &src_chimg, &dst_chimg);
        dst_chimg.x += 250;
        SDL_RenderCopy(renderer, texture_chara[2], &src_chimg, &dst_chimg);
        dst_chimg.x += 250;
        SDL_RenderCopy(renderer, texture_chara[3], &src_chimg, &dst_chimg);
        dst_chimg.x = 75;
    
    

    //矢印のうにょうにょ
    
    if(ch_flog = 1){
      if(ch_select == Knight)   dst_select.x = 65;
      if(ch_select == Mage)     dst_select.x = 315;
      if(ch_select == Ninja)    dst_select.x = 565;
      if(ch_select == Eater)    dst_select.x = 815;
    ch_flog = 0;
    }

    select = dst_select.x;
    dst_select.x = select + (sin_v * 3);
    SDL_RenderCopy(renderer, texture_arrow, &src_select, &dst_select);
    }



    SDL_RenderPresent(renderer);
    

    roop++;
    sin_v = sin(PI * roop / 850);

    }//while文の終わり

return 0;    
}//main文の終わり
































































/*****************************************************************
関数名	: InitWindows
機能	: メインウインドウの表示，設定を行う
引数	: int	clientID		: クライアント番号
		  int	num				: 全クライアント数
出力	: 正常に設定できたとき0，失敗したとき-1
*****************************************************************/
int InitWindows(int clientID,int num,char name[][MAX_NAME_SIZE])
{

	/* 引き数チェック */
    	assert(0<num && num<=MAX_CLIENTS);
	// SDLの初期化
	if(SDL_Init(SDL_INIT_VIDEO) < 0) {
		printf("failed to initialize SDL.\n");
		return -1;
	}

	// ジョイスティックの初期化
	if(SDL_Init(SDL_INIT_JOYSTICK) < 0) {
		printf("failed to initialize SDL.\n");
		return -1;
	}

	// フォントの初期化
    	if (TTF_Init() < 0) {
        	printf("failed to initialize SDL_TTF.\n");
		return -1;
    	}
	// フォントを開く
    	if (NULL == (ttf[0] = TTF_OpenFont(gFontFile[0], 20))) {
        	printf("failed to open font.\n");
		return -1;
    	}
    	if (NULL == (ttf[1] = TTF_OpenFont(gFontFile[1], 20))) {
        	printf("failed to open font.\n");
		return -1;
    	}

	//ジョイスティックの解放
	joystick = SDL_JoystickOpen(0);
		
	/*if(!joystick){
	    fprintf(stderr,"failed to open joystick 0.");
	    return -1;
	}*/

	sprintf(window_name,"Abenteur cid:%d",clientID);

	//アシカン（１２／１４）
	/*
	window = SDL_CreateWindow(window_name, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1000, 800, 0);

	if(window == NULL)
		printf("failed create window.n");//別スレッド間ではウィンドウは共有されるがレンダラーは共有されない.
	
	renderer = SDL_CreateRenderer(window, -1, 0);

	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderClear(renderer);
	
	
	SDL_RenderPresent(renderer);
	
	*/

printf("de1\n");

	printf("lay\n");

/*****************************************************************************************************
eventのループ入る前の定義
**************************************************************************************************/

	loop_count = 0; // ループに何回はいいたのかをカウントするための変数
	loop_count_attack = 0; // 攻撃時に画像を変えるために数えるための変数
	flag_wall_monster = 0;
	flag_wall_down = 0;
	flag_wall_right = 0;
	flag_wall_monsterr = 0;
	flag_wall_monsterl = 0;
	flag_wall_monsteru = 0;
	flag_wall_monsterd = 0;
	player_jump = 0;
	Client_Num = num; // 全クライアント数のコピー
	stick_u = 0;
	stick_l = 0;

	// 変わらない岩のマスクの w と h だけ設定
	rock_mask.w = 40;
	rock_mask.h = 40;

	info.cid=clientID;
	
}
/****************************************************************************************/





/*****************************************************************
関数名	: render_map
機能	: プレイヤー，マップの初期化を行う
引数	: int	mapss[100][100]		: マップ情報
		  int	map_start_x		: マップの始まりのx位置
		  int   map_start_y		: マップの始まりのy位置
出力	: なし
*****************************************************************/

void render_map(int mapss[100][100],int map_start_x,int map_start_y)
{
//初期化（違うスレッド間ではうまく描画できないのでここで初期化する）

	

	if(IMG_INIT_PNG != IMG_Init(IMG_INIT_PNG)) {
		printf("failed to initialize SDL_Image.\n");
		return 1;
	}

	 //map_start_x =0;
  	 //map_start_y =0;
	

	//printf("sss\n");
	//player[clientID].Chara_info = 1;

	if(player[clientID].Chara_info == knite) { // ナイト
		player[clientID].x = map_start_x * 600 + Playerx;       //map_start_x * 12 + WALL_W * 3;
		player[clientID].y = map_start_y * 600 + Playery;       //map_start_y * 12 + WALL_H * 3;
		player[clientID].direction = 0;
		player[clientID].fly = 2;

		player[clientID].dst.x = Playerx;
		player[clientID].dst.y = Playery;
		player[clientID].dst.w = Playerw;
		player[clientID].dst.h = Playerh;

		player[clientID].src.x = 0;
		player[clientID].src.y = 3;
		player[clientID].src.w = Playerw;
		player[clientID].src.h = Playerh;

		srcMap.x = map_start_x * 600;
		srcMap.y = map_start_y * 600;

		player[clientID].attack1 = 0;

		player[clientID].src_attack1.x = 0;
		player[clientID].src_attack1.y = 0;
		player[clientID].src_attack1.w = Playerw + 15;
		player[clientID].src_attack1.h = Playerh;

		player[clientID].dst_attack1.x = Playerx;
		player[clientID].dst_attack1.y = Playery;
		player[clientID].dst_attack1.w = Playerw + 15;
		player[clientID].dst_attack1.h = Playerh;
		player[clientID].fall_count = 0;

		player[clientID].src_ladder.x = 0;
		player[clientID].src_ladder.y = 3;
		player[clientID].src_ladder.w = Playerw;
		player[clientID].src_ladder.h = Playerh;

		player[clientID].power = 10;

		player[clientID].hp = 100;
		player[clientID].max_hp = 100;
	}

	else if(player[clientID].Chara_info == witch) { // 魔法使い

		player[clientID].x = map_start_x * 600 + Playerx;       //map_start_x * 12 + WALL_W * 3;
		player[clientID].y = map_start_y * 600 + Playery;       //map_start_y * 12 + WALL_H * 3;
		player[clientID].direction = 0;
		player[clientID].fly = 2;

		player[clientID].dst.x = Playerx;
		player[clientID].dst.y = Playery;
		player[clientID].dst.w = Playerw;
		player[clientID].dst.h = Playerh + 10;

		player[clientID].src.x = 5;
		player[clientID].src.y = 3;
		player[clientID].src.w = Playerw;
		player[clientID].src.h = Playerh + 10;

		srcMap.x = map_start_x * 600;
		srcMap.y = map_start_y * 600;

		player[clientID].attack1 = 0;

		player[clientID].src_attack1.x = 0;
		player[clientID].src_attack1.y = 0;
		player[clientID].src_attack1.w = Playerw + 6;
		player[clientID].src_attack1.h = Playerh + 10;

		player[clientID].dst_attack1.x = Playerx;
		player[clientID].dst_attack1.y = Playery;
		player[clientID].dst_attack1.w = Playerw + 6;
		player[clientID].dst_attack1.h = Playerh + 10;

		player[clientID].src_attack2.x = 0;
		player[clientID].src_attack2.y = 0;
		player[clientID].src_attack2.w = Playerw;
		player[clientID].src_attack2.h = Playerh + 10;

		player[clientID].dst_attack2.x = Playerx;
		player[clientID].dst_attack2.y = Playery;
		player[clientID].dst_attack2.w = Playerw;
		player[clientID].dst_attack2.h = Playerh + 10;

		player[clientID].src_ladder.x = 0;
		player[clientID].src_ladder.y = 3;
		player[clientID].src_ladder.w = Playerw;
		player[clientID].src_ladder.h = Playerh + 10;

		player[clientID].power = 5;

		// 始めは炎の設定
		player[clientID].magic_mode = 0;
		player[clientID].flag_magic = 0;
		player[clientID].magic_time = 700;
		player[clientID].weapon_x = 0;
		player[clientID].weapon_y = 0;
		player[clientID].src_weapon.x = 12;
		player[clientID].src_weapon.y = 17;
		player[clientID].src_weapon.w = 15;
		player[clientID].src_weapon.h = 15;

		player[clientID].dst_weapon.w = 30;
		player[clientID].dst_weapon.h = 30;

		player[clientID].power2 = 8;
/*
魔法の攻撃力
Fire    : 6
IceBall : 4
Thunder : 8
*/

		player[clientID].hp = 60;
		player[clientID].max_hp = 60;
	}

	else if(player[clientID].Chara_info == ninja) { // Ninja
		player[clientID].x = map_start_x * 600 + Playerx;       //map_start_x * 12 + WALL_W * 3;
		player[clientID].y = map_start_y * 600 + Playery;       //map_start_y * 12 + WALL_H * 3;
		player[clientID].direction = 0;
		player[clientID].fly = 2;

		player[clientID].dst.x = Playerx;
		player[clientID].dst.y = Playery;
		player[clientID].dst.w = Playerw;
		player[clientID].dst.h = Playerh;

		player[clientID].src.x = 0;
		player[clientID].src.y = 3;
		player[clientID].src.w = Playerw;
		player[clientID].src.h = Playerh;

		srcMap.x = map_start_x * 600;
		srcMap.y = map_start_y * 600;

		player[clientID].attack1 = 0;

		player[clientID].src_attack1.x = 0;
		player[clientID].src_attack1.y = 0;
		player[clientID].src_attack1.w = Playerw + 15;
		player[clientID].src_attack1.h = Playerh;

		player[clientID].dst_attack1.x = Playerx;
		player[clientID].dst_attack1.y = Playery;
		player[clientID].dst_attack1.w = Playerw + 15;
		player[clientID].dst_attack1.h = Playerh;

		player[clientID].src_attack2.x = 0;
		player[clientID].src_attack2.y = 0;
		player[clientID].src_attack2.w = Playerw;
		player[clientID].src_attack2.h = Playerh;

		player[clientID].dst_attack2.x = Playerx;
		player[clientID].dst_attack2.y = Playery;
		player[clientID].dst_attack2.w = Playerw;
		player[clientID].dst_attack2.h = Playerh;

		player[clientID].fall_count = 0;

		player[clientID].judge_weapon = 0;
		player[clientID].angle = 0;

		player[clientID].src_weapon.x = 10;
		player[clientID].src_weapon.y = 10;
		player[clientID].src_weapon.w = 20;
		player[clientID].src_weapon.h = 20;

		player[clientID].dst_weapon.w = 20;
		player[clientID].dst_weapon.h = 20;

		player[clientID].src_ladder.x = 0;
		player[clientID].src_ladder.y = 3;
		player[clientID].src_ladder.w = Playerw;
		player[clientID].src_ladder.h = Playerh;

		player[clientID].power2 = 10; // 手裏剣の攻撃力


		player[clientID].power = 7;

		player[clientID].hp = 100;
		player[clientID].max_hp = 100;
	}

	else if(player[clientID].Chara_info == eater) { // eater

		player[clientID].x = map_start_x * 600 + Playerx;
		player[clientID].y = map_start_y * 600 + Playery;
		player[clientID].direction = 0;
		player[clientID].fly = 2;

		player[clientID].dst.x = Playerx;
		player[clientID].dst.y = Playery;
		player[clientID].dst.w = Playerw;
		player[clientID].dst.h = Playerh;

		player[clientID].src.x = 0;
		player[clientID].src.y = 3;
		player[clientID].src.w = Playerw;
		player[clientID].src.h = Playerh;

		srcMap.x = map_start_x * 600;
		srcMap.y = map_start_y * 600;

		player[clientID].attack1 = 0;

		player[clientID].src_attack1.x = 0;
		player[clientID].src_attack1.y = 0;
		player[clientID].src_attack1.w = Playerw + 15;
		player[clientID].src_attack1.h = Playerh;

		player[clientID].dst_attack1.x = Playerx;
		player[clientID].dst_attack1.y = Playery;
		player[clientID].dst_attack1.w = Playerw + 15;
		player[clientID].dst_attack1.h = Playerh;

		player[clientID].src_attack2.x = 0;
		player[clientID].src_attack2.y = 0;
		player[clientID].src_attack2.w = 80;
		player[clientID].src_attack2.h = Playerh;

		player[clientID].dst_attack2.x = Playerx;
		player[clientID].dst_attack2.y = Playery;
		player[clientID].dst_attack2.w = 80;
		player[clientID].dst_attack2.h = Playerh;

		player[clientID].fall_count = 0;

		player[clientID].judge_weapon = 0;
		player[clientID].angle = 0;

		player[clientID].src_weapon.x = 10;
		player[clientID].src_weapon.y = 10;
		player[clientID].src_weapon.w = 20;
		player[clientID].src_weapon.h = 20;

		player[clientID].dst_weapon.w = 20;
		player[clientID].dst_weapon.h = 20;

		player[clientID].src_ladder.x = 0;
		player[clientID].src_ladder.y = 3;
		player[clientID].src_ladder.w = Playerw;
		player[clientID].src_ladder.h = Playerh;

		player[clientID].power = 8;
		player[clientID].mode = slime;
		player[clientID].judge_pic = 0;
		/* スライムを飲み込んだ際の攻撃力は +?
		   リザードを飲み込んだ際の攻撃力は +? */

		player[clientID].hp = 100;
		player[clientID].max_hp = 100;
	}

	player[clientID].stts = 0;
	player[clientID].attack_one = 0;
	player[clientID].attack2 = 0;
	player[clientID].judge_ladder = 0;
	player[clientID].fall_count = 0;
	player[clientID].stand_floor = 0;
	player[clientID].judge_fall = 0;
	player[clientID].fall_floor = 0;
	player[clientID].fall_floor_count = 0;
	player[clientID].exit = 0;

	info.stts=true;

	// 自分が操作しているキャラ以外の初期化
	for(i = 0; i < Client_Num; i++) {
		if(i != clientID) {

			//player[i].Chara_info = 1; // ナイトの宣言 (後から消す)
			player[i].stop_count = 0;
			player[i].judge_stop = 0;
			player[i].attack1_count = 0;
			player[i].stts = 0;
			player[i].prev_stts = 0;
			player[clientID].judge_ladder = 0;

			if(player[i].Chara_info == knite) { //ナイトの時の処理
				player[i].x = map_start_x * 600 + Playerx;
				player[i].y = map_start_y * 600 + Playery;
				player[i].direction = 0;

				player[i].dst.x = Playerx;
				player[i].dst.y = Playery;
				player[i].dst.w = Playerw;
				player[i].dst.h = Playerh;

				player[i].src.x = 0;
				player[i].src.y = 3;
				player[i].src.w = Playerw;
				player[i].src.h = Playerh;

				player[i].attack1 = 0;

				player[i].src_attack1.x = 0;
				player[i].src_attack1.y = 0;
				player[i].src_attack1.w = Playerw + 15;
				player[i].src_attack1.h = Playerh;

				player[i].dst_attack1.x = Playerx;
				player[i].dst_attack1.y = Playery;
				player[i].dst_attack1.w = Playerw + 15;
				player[i].dst_attack1.h = Playerh;

				player[i].src_ladder.x = 0;
				player[i].src_ladder.y = 3;
				player[i].src_ladder.w = Playerw;
				player[i].src_ladder.h = Playerh;

				player[i].hp = 100;
				player[i].max_hp = 100;

			}

			else if(player[i].Chara_info == witch) { // 魔法使い
				player[i].x = map_start_x * 600 + Playerx;
				player[i].y = map_start_y * 600 + Playery;
				player[i].direction = 0;

				player[i].dst.x = Playerx;
				player[i].dst.y = Playery;
				player[i].dst.w = Playerw;
				player[i].dst.h = Playerh + 10;

				player[i].src.x = 5;
				player[i].src.y = 3;
				player[i].src.w = Playerw;
				player[i].src.h = Playerh + 10;

				player[i].attack1 = 0;

				player[i].src_attack1.x = 0;
				player[i].src_attack1.y = 0;
				player[i].src_attack1.w = Playerw + 6;
				player[i].src_attack1.h = Playerh + 10;

				player[i].dst_attack1.x = Playerx;
				player[i].dst_attack1.y = Playery;
				player[i].dst_attack1.w = Playerw + 6;
				player[i].dst_attack1.h = Playerh + 10;

				player[i].src_attack2.x = 0;
				player[i].src_attack2.y = 0;
				player[i].src_attack2.w = Playerw;
				player[i].src_attack2.h = Playerh + 10;

				player[i].dst_attack2.x = Playerx;
				player[i].dst_attack2.y = Playery;
				player[i].dst_attack2.w = Playerw;
				player[i].dst_attack2.h = Playerh + 10;

				player[i].src_ladder.x = 0;
				player[i].src_ladder.y = 3;
				player[i].src_ladder.w = Playerw;
				player[i].src_ladder.h = Playerh + 10;

				player[i].magic_mode = 0;
				player[i].flag_magic = 0;
				player[i].src_weapon.x = 12;
				player[i].src_weapon.y = 17;
				player[i].src_weapon.w = 15;
				player[i].src_weapon.h = 15;

				player[i].dst_weapon.w = 30;
				player[i].dst_weapon.h = 30;

				player[i].hp = 60;
				player[i].max_hp = 60;
			}

			else if(player[i].Chara_info == ninja) { //Ninjaの時の処理
				player[i].x = map_start_x * 600 + Playerx;
				player[i].y = map_start_y * 600 + Playery;
				player[i].direction = 0;

				player[i].dst.x = Playerx;
				player[i].dst.y = Playery;
				player[i].dst.w = Playerw;
				player[i].dst.h = Playerh;

				player[i].src.x = 0;
				player[i].src.y = 3;
				player[i].src.w = Playerw;
				player[i].src.h = Playerh;

				player[i].attack1 = 0;

				player[i].src_attack1.x = 0;
				player[i].src_attack1.y = 0;
				player[i].src_attack1.w = Playerw + 15;
				player[i].src_attack1.h = Playerh;

				player[i].dst_attack1.x = Playerx;
				player[i].dst_attack1.y = Playery;
				player[i].dst_attack1.w = Playerw + 15;
				player[i].dst_attack1.h = Playerh;

				player[i].src_attack2.x = 0;
				player[i].src_attack2.y = 0;
				player[i].src_attack2.w = Playerw;
				player[i].src_attack2.h = Playerh;

				player[i].dst_attack2.x = Playerx;
				player[i].dst_attack2.y = Playery;
				player[i].dst_attack2.w = Playerw;
				player[i].dst_attack2.h = Playerh;

				player[i].judge_weapon = 0;
				player[i].angle = 0;
				player[i].weapon_direction = 0;

				player[i].src_weapon.x = 10;
				player[i].src_weapon.y = 10;
				player[i].src_weapon.w = 20;
				player[i].src_weapon.h = 20;

				player[i].src_ladder.x = 0;
				player[i].src_ladder.y = 3;
				player[i].src_ladder.w = Playerw;
				player[i].src_ladder.h = Playerh;


				player[i].power2 = 10; // 手裏剣の攻撃力

				player[i].hp = 100;
				player[i].max_hp = 100;

			}
			else if(player[i].Chara_info == eater) { // Eater

				player[i].x = map_start_x * 600 + Playerx;
				player[i].y = map_start_y * 600 + Playery;
				player[i].direction = 0;

				player[i].dst.x = Playerx;
				player[i].dst.y = Playery;
				player[i].dst.w = Playerw;
				player[i].dst.h = Playerh;

				player[i].src.x = 0;
				player[i].src.y = 3;
				player[i].src.w = Playerw;
				player[i].src.h = Playerh;

				player[i].attack1 = 0;

				player[i].src_attack1.x = 0;
				player[i].src_attack1.y = 0;
				player[i].src_attack1.w = Playerw + 15;
				player[i].src_attack1.h = Playerh;

				player[i].dst_attack1.x = Playerx;
				player[i].dst_attack1.y = Playery;
				player[i].dst_attack1.w = Playerw + 15;
				player[i].dst_attack1.h = Playerh;

				player[i].src_attack2.x = 0;
				player[i].src_attack2.y = 0;
				player[i].src_attack2.w = 80;
				player[i].src_attack2.h = Playerh;

				player[i].dst_attack2.x = Playerx;
				player[i].dst_attack2.y = Playery;
				player[i].dst_attack2.w = 80;
				player[i].dst_attack2.h = Playerh;

				player[i].judge_weapon = 0;
				player[i].angle = 0;
				player[i].weapon_direction = 0;

				player[i].src_weapon.x = 10;
				player[i].src_weapon.y = 10;
				player[i].src_weapon.w = 20;
				player[i].src_weapon.h = 20;

				player[i].mode = slime;
				player[i].judge_pic = 0;

				player[i].src_ladder.x = 0;
				player[i].src_ladder.y = 3;
				player[i].src_ladder.w = Playerw;
				player[i].src_ladder.h = Playerh;

				player[i].hp = 100;
				player[i].max_hp = 100;

			}
		}
	}
	

	IMG_Init(IMG_INIT_PNG);
	
	img = IMG_Load("wall1.png"); // 壁
	img_ladder = IMG_Load("Ladder.png"); // ハシゴ
	img_floor = IMG_Load("Ashiba.png"); // 
	img_exit = IMG_Load("Exit.png"); // 出口
	background = IMG_Load("backg.png"); // 背景
	
	// ナイト
	img_playerK = IMG_Load("Knite/Knite-Walk.png");
	img_playerK_attack1 = IMG_Load("Knite/Knite-Attack-r.png");
	img_playerK_back = IMG_Load("Knite/Knite-Back.png");

	// 魔法使い
	img_playerM = IMG_Load("Mage/Mage-Run.png");
	img_playerM_stand = IMG_Load("Mage/Mage-stand-r.png");
	img_playerM_attack1 = IMG_Load("Mage/Mage-Attack.png");
	img_playerM_attack2 = IMG_Load("Mage/Mage-Magic.png");
	img_playerM_back = IMG_Load("Mage/Mage-Back.png");
	img_playerM_magic1 = IMG_Load("Mage/Fire.png");
	img_playerM_magic2 = IMG_Load("Mage/Thunder.png");

	// Ninja
	img_playerN = IMG_Load("Ninja/Ninja-Run.png");
	img_playerN_stand = IMG_Load("Ninja/Ninja-stand-r.png");
	img_playerN_attack1 = IMG_Load("Ninja/Ninja-Attack.png");
	img_playerN_attack2 = IMG_Load("Ninja/Ninja-Attack2.png");
	img_playerN_weapon = IMG_Load("Ninja/Syuriken.png");
	img_playerN_back = IMG_Load("Ninja/Ninja-Back.png");

	// Eater
	img_playerE = IMG_Load("Eater/Eater-Run.png");
	img_playerE_attack1_1 = IMG_Load("Eater/Eater-Punch.png");
	img_playerE_attack1_2 = IMG_Load("Eater/Eater-Attack.png");
	img_playerE_attack2 = IMG_Load("Eater/Eater-Bite.png");
	img_playerE_back = IMG_Load("Eater/Eater-Back.png");

	// 骸骨
	img_playerS = IMG_Load("Skeleton-Run.png");
	img_playerS_stand = IMG_Load("Skeleton-Stand.png");
	img_playerS_attack1 = IMG_Load("Skeleton-Attack.png");
	img_playerS_attack2 = IMG_Load("Skeleton-Attck2.png");
	img_playerS_weapon = IMG_Load("Bone.png");
	img_playerS_back = IMG_Load("Skeleton-Bacl.png");

	// 死
	img_player_death = IMG_Load("Skeleton-Death.png");

	// スライム
	img_slime = IMG_Load("Slime-Walk.png");
	img_slime_attack = IMG_Load("Slime-Attack.png");

	// リザード
	img_lizard = IMG_Load("Lizard-Walk.png");
	img_lizard_attack = IMG_Load("Lizard-Attack.png");

	// コウモリ
	img_bat = IMG_Load("Bat-stand.png");
	img_bat_attack = IMG_Load("Bat.png");

	// 犬
	img_dog = IMG_Load("Dog-Walk.png");
	img_dog_attack1 = IMG_Load("Dog-Attack.png");
	img_dog_attack2 = IMG_Load("Dog-Bark.png");
	img_dog_weapon = IMG_Load("Fire.png");
	img_dog_weapon2 = IMG_Load("Zangeki.png");

	// ゴーレム
	img_golem = IMG_Load("Golem-Walk.png");
	img_golem_attack1 = IMG_Load("Golem-Attack.png");
	img_golem_attack2 = IMG_Load("Golem-Throw.png");
	img_golem_weapon = IMG_Load("Rock.png");
	

	map = SDL_CreateRGBSurfaceWithFormat(0,WALL_W * 70,WALL_H * 60, 32, img->format->format);

	SDL_FillRect(map,NULL,SDL_MapRGB(map->format,255,255,255));

	/*SDL_Rect src_ladder = {0, 0, 40, 50};
	SDL_Rect dst_ladder = {0, 0, 40, 50};

	SDL_Rect src_floor = {0, 0, 50, 40};
	SDL_Rect dst_floor = {0, 0, 50, 40};

	SDL_Rect src_exit = {0, 0, 40, 37};
	SDL_Rect dst_exit = {0, 0, 40, 37};

	SDL_Rect src_background = {0, 0, 50, 50};
	SDL_Rect dst_background = {0, 0, 50, 50};*/

	
	printf("uu\n");
	for(j = 0; j < 60; j++, dst.y += WALL_H) {
		dst.x = 0;
		for(i = 0; i < 70; i++, dst.x += WALL_W) {
			if(mapss[j][i] == 1) {
				src.w = WALL_W;
				printf("a ");
				SDL_BlitSurface(img, &src,map, &dst);
			}
			else if(mapss[j][i] == 2) {
				//src.w = 0;
				printf("b ");
				dst_ladder.x = dst.x + 5;
				dst_ladder.y = dst.y;
				dst_background.x = dst.x;
				dst_background.y = dst.y;
				SDL_BlitSurface(background, &src_background,map, &dst_background);
				SDL_BlitSurface(img_ladder, &src_ladder,map, &dst_ladder);
			}
			else if(mapss[j][i] == 3) {
				printf("c ");
				dst_background.x = dst.x;
				dst_background.y = dst.y;
				SDL_BlitSurface(background, &src_background,map, &dst_background);
				dst_floor.x = dst.x;
				dst_floor.y = dst.y;
				SDL_BlitSurface(img_floor, &src_floor,map, &dst_floor);
			}
			else if(mapss[j][i] ==7){
				printf("x ");
				dst_background.x = dst.x;
				dst_background.y = dst.y;
				SDL_BlitSurface(background, &src_background,map, &dst_background);
				dst_exit.x = dst.x + 5;
				dst_exit.y = dst.y + 13;
				SDL_BlitSurface(img_exit, &src_exit, map, &dst_exit);
			}
			else if(mapss[j][i] == 13) {
				printf("f ");
				dst_background.x = dst.x;
				dst_background.y = dst.y;
				SDL_BlitSurface(background, &src_background,map, &dst_background);
				dst_floor.x = dst.x;
				dst_floor.y = dst.y;
				SDL_BlitSurface(img_floor, &src_floor,map, &dst_floor);
				mapss[j][i] = 3;
			}
			else {
				src.w = 0;
				dst_background.x = dst.x;
				dst_background.y = dst.y;
				SDL_BlitSurface(background, &src_background,map, &dst_background);
				if(i == player[clientID].x / 50 && j == player[clientID].y / 50) {
					printf("# ");
				}
				else {
					printf("  ");
				}
			}
			src.y = 0;
			if(j > 48) {
				src.w = 50;
				SDL_BlitSurface(img, &src,map, &dst);
			}
			if(i > 60) {
				src.w = 50;
				SDL_BlitSurface(img, &src,map, &dst);
			}
			
			mapss[player[clientID].y / WALL_H][player[clientID].x / WALL_W - 1] = 7;
			dst_background.x = (player[clientID].x / WALL_W - 1) * WALL_W;
			dst_background.y = (player[clientID].y / WALL_H) * WALL_H;
			SDL_BlitSurface(background, &src_background,map, &dst_background);
			dst_exit.x = dst_background.x + 5;
			dst_exit.y = dst_background.y + 13;
			SDL_BlitSurface(img_exit, &src_exit, map, &dst_exit);


			/*SDL_BlitSurface(img, &src,map, &dst);*/
			
		}
				printf("\n");
		
	}


	monster_Initialize();

	GAMEStts=1;

}



/*****************************************************************
関数名	: monster_Initialize
機能	: モンスターの初期化を行う
引数	: なし
出力	: なし
*****************************************************************/

void monster_Initialize(void)
{

	srand(time(NULL));

	Monster_Num = MONSTER;

	for(i = 0; i < MONSTER; i++) {

		
		if(i==0){
			monster[i].Chara_info = lizard;
			monster[i].x = player[clientID].x - 200 /*+ 600 * i*/;
			monster[i].y = player[clientID].y - 100;
		}

		else{
			RecvIntData(&monster[i].Chara_info);
			printf("cinfo=%d\n",monster[i].Chara_info);
			
			RecvIntData(&monster[i].x);
			
			monster[i].x *= 50;
			printf("x=%d\n",monster[i].x);
			RecvIntData(&monster[i].y);
			
			monster[i].y *= 50;
			printf("y=%d\n",monster[i].y);
		}

		monster[i].tg = NO_TARGET;
		monster[i].parts = 0;
		monster[i].leave_x = 0;
		monster[i].leave_y = 0;
		monster[i].pattern = 0;

		//monster[i].x = player[clientID].x - 100 /*+ 600 * i*/;
		//monster[i].y = player[clientID].y - 100;

		monster[i].jump_count = 0;
		monster[i].attack_delay = 0;
		monster[i].fly = 0;

		monster[i].stand_floor = 0;
		monster[i].judge_fall = 0;
		monster[i].fall_floor = 0;
		monster[i].fall_floor_count = 0;
	
		monster[i].attack_one = 0;
		monster[i].attack1 = 0;
		monster[i].attack2 = 0;

		if(monster[i].Chara_info == slime) { // スライム

			monster[i].hp = 50;
			monster[i].max_hp = 50;

			monster[i].src.x = 0;
			monster[i].src.y = 15;
			monster[i].src.w = 40;
			monster[i].src.h = 25;
		
			monster[i].dst.w = 40;
			monster[i].dst.h = 25;

			monster[i].flag_byouga_x = 0;
			monster[i].flag_byouga_y = 0;
			monster[i].flag_byouga = 0;
	
			monster[i].src_attack1.x = 0;
			monster[i].src_attack1.y = 15;
			monster[i].src_attack1.w = 40;
			monster[i].src_attack1.h = 25;
			monster[i].dst_attack1.w = 40;
			monster[i].dst_attack1.h = 25;
			monster[i].power = 8;
		}

		else if(monster[i].Chara_info == lizard) { // リザード

			monster[i].hp = 70;
			monster[i].max_hp = 70;

			monster[i].src.x = 0;
			monster[i].src.y = 3;
			monster[i].src.w = 40;
			monster[i].src.h = 37;
		
			monster[i].dst.w = 40;
			monster[i].dst.h = 37;

			monster[i].flag_byouga_x = 0;
			monster[i].flag_byouga_y = 0;
			monster[i].flag_byouga = 0;
			monster[i].prev_flag_byouga = 0;
	
			monster[i].src_attack1.x = 0;
			monster[i].src_attack1.y = 3;
			monster[i].src_attack1.w = 55;
			monster[i].src_attack1.h = 37;
			monster[i].dst_attack1.w = 55;
			monster[i].dst_attack1.h = 37;

			monster[i].power = 10;
		}

		else if(monster[i].Chara_info == bat) { // コウモリ

			monster[i].hp = 16;
			monster[i].max_hp = 16;

			monster[i].src.x = 0;
			monster[i].src.y = 0;
			monster[i].src.w = 40;
			monster[i].src.h = 20;
		
			monster[i].dst.w = 40;
			monster[i].dst.h = 20;

			monster[i].flag_byouga_x = 0;
			monster[i].flag_byouga_y = 0;
			monster[i].flag_byouga = 0;
	
			monster[i].src_attack1.x = 0;
			monster[i].src_attack1.y = 10;
			monster[i].src_attack1.w = 40;
			monster[i].src_attack1.h = 20;
			monster[i].dst_attack1.w = 40;
			monster[i].dst_attack1.h = 20;

			monster[i].power = 7;
		}
		/*else if(monster[i].Chara_info == dog) { // 犬

			monster[i].hp = 200;
			monster[i].max_hp = 200;

			monster[i].src.x = 0;
			monster[i].src.y = 20;
			monster[i].src.w = 80;
			monster[i].src.h = 60;

			monster[i].dst.w = 80;
			monster[i].dst.h = 80;

			monster[i].flag_byouga_x = 0;
			monster[i].flag_byouga_y = 0;
			monster[i].flag_byouga = 0;

			monster[i].src_attack1.x = 0;
			monster[i].src_attack1.y = 15;
			monster[i].src_attack1.w = 96;
			monster[i].src_attack1.h = 65;

			monster[i].dst_attack1.w = 96;
			monster[i].dst_attack1.h = 80;

			monster[i].attack1_count = 0;

			monster[i].power = 13;

			monster[i].src_attack2.x = 0;
			monster[i].src_attack2.y = 15;
			monster[i].src_attack2.w = 80;
			monster[i].src_attack2.h = 65;

			monster[i].dst_attack2.w = 80;
			monster[i].dst_attack2.h = 80;

			monster[i].power2 = 10;
			monster[i].fire_num = 0;
			monster[i].fire_angle = 0;

			monster[i].attack1_num = 0;
			monster[i].pattern3_count = 0;
			monster[i].pattern3_direction = -1;
			monster[i].pattern3_attack = 0;

			monster[i].pattern4_direction = -1;
			monster[i].pattern4_attack = 0;
			monster[i].pattern4_excute = 0;
			monster[i].pattern4_interval = 0;

			for(j = 0; j < 5; j++) { // 斬撃に関して
				monster[i].zangeki[j].hp = 0;

				monster[i].zangeki[j].src.x = 0;
				monster[i].zangeki[j].src.y = 8;
				monster[i].zangeki[j].src.w = 40;
				monster[i].zangeki[j].src.h = 32;

				monster[i].zangeki[j].dst.w = 20;
				monster[i].zangeki[j].dst.h = 70;

				monster[i].zangeki[j].hit = 0;

			}

			for(j = 0; j < 20; j++) {

				monster[i].fire[j].hp = 0;

				monster[i].fire[j].src.x = 0;
				monster[i].fire[j].src.y = 0;
				monster[i].fire[j].src.w = 20;
				monster[i].fire[j].src.h = 32;

				monster[i].fire[j].dst.w = 20;
				monster[i].fire[j].dst.h = 32;

			}

		}
		else if(monster[i].Chara_info == golem) { // ゴーレム

			monster[i].hp = 300;
			monster[i].max_hp = 300;

			monster[i].src.x = 0;
			monster[i].src.y = 15;
			monster[i].src.w = 80;
			monster[i].src.h = 60;

			monster[i].dst.w = 80;
			monster[i].dst.h = 70;

			monster[i].flag_byouga_x = 0;
			monster[i].flag_byouga_y = 0;
			monster[i].flag_byouga = 0;

			monster[i].src_attack1.x = 23;
			monster[i].src_attack1.y = 15;
			monster[i].src_attack1.w = 97;
			monster[i].src_attack1.h = 65;

			monster[i].dst_attack1.w = 90;
			monster[i].dst_attack1.h = 70;

			monster[i].attack1_count = 0;

			monster[i].power = 8;

			monster[i].src_attack2.x = 0;
			monster[i].src_attack2.y = 15;
			monster[i].src_attack2.w = 80;
			monster[i].src_attack2.h = 65;

			monster[i].dst_attack2.w = 90;
			monster[i].dst_attack2.h = 70;

			monster[i].power2 = 15;
			monster[i].rock_direction = 0;

			monster[i].attack2_interval = 0;
			monster[i].attack2_excute = 0;

			monster[i].attack1_num = 0;

			for(j = 0; j < 3; j++) {
				monster[i].rock[j].hp = 0;

				monster[i].rock[j].src.x = 0;
				monster[i].rock[j].src.y = 0;
				monster[i].rock[j].src.w = 40;
				monster[i].rock[j].src.h = 40;

				monster[i].rock[j].dst.x = 0;
				monster[i].rock[j].dst.y = 0;
				monster[i].rock[j].dst.w = 40;
				monster[i].rock[j].dst.h = 40;

				monster[i].rock[j].sum_x = 0;
				monster[i].rock[j].hit = 0;
			}

		}*/

			
	}
	
}

/*****************************************************************
関数名	: monster_Initialize2
機能	: モンスターの初期化を行う
引数	: なし
出力	: なし
*****************************************************************/

void monster_Initialize2(void)
{
printf("cinfo=%d\n",monster[0].Chara_info);
	Monster_Num = MONSTER2;

	for(i = 0; i < MONSTER2; i++) {

		
		if(i==0){
			monster[i].Chara_info = dog;
			monster[i].x = player[clientID].x - 200 /*+ 600 * i*/;
			monster[i].y = player[clientID].y - 100;
			printf("ddd\n");
		}

		else{
			RecvIntData(&monster[i].Chara_info);
			printf("cinfo=%d\n",monster[i].Chara_info);
			
			RecvIntData(&monster[i].x);
			
			monster[i].x *= 50;
			printf("x=%d\n",monster[i].x);
			RecvIntData(&monster[i].y);
			
			monster[i].y *= 50;
			printf("y=%d\n",monster[i].y);
		}

		monster[i].tg = NO_TARGET;
		monster[i].parts = 0;
		monster[i].leave_x = 0;
		monster[i].leave_y = 0;
		monster[i].pattern = 0;

		//monster[i].x = player[clientID].x - 100 /*+ 600 * i*/;
		//monster[i].y = player[clientID].y - 100;

		monster[i].jump_count = 0;
		monster[i].attack_delay = 0;
		monster[i].fly = 0;

		monster[i].stand_floor = 0;
		monster[i].judge_fall = 0;
		monster[i].fall_floor = 0;
		monster[i].fall_floor_count = 0;
	
		monster[i].attack_one = 0;
		monster[i].attack1 = 0;
		monster[i].attack2 = 0;

		if(monster[i].Chara_info == slime) { // スライム

			monster[i].hp = 50;
			monster[i].max_hp = 50;

			monster[i].src.x = 0;
			monster[i].src.y = 15;
			monster[i].src.w = 40;
			monster[i].src.h = 25;
		
			monster[i].dst.w = 40;
			monster[i].dst.h = 25;

			monster[i].flag_byouga_x = 0;
			monster[i].flag_byouga_y = 0;
			monster[i].flag_byouga = 0;
	
			monster[i].src_attack1.x = 0;
			monster[i].src_attack1.y = 15;
			monster[i].src_attack1.w = 40;
			monster[i].src_attack1.h = 25;
			monster[i].dst_attack1.w = 40;
			monster[i].dst_attack1.h = 25;
			monster[i].power = 8;
		}

		else if(monster[i].Chara_info == lizard) { // リザード

			monster[i].hp = 70;
			monster[i].max_hp = 70;

			monster[i].src.x = 0;
			monster[i].src.y = 3;
			monster[i].src.w = 40;
			monster[i].src.h = 37;
		
			monster[i].dst.w = 40;
			monster[i].dst.h = 37;

			monster[i].flag_byouga_x = 0;
			monster[i].flag_byouga_y = 0;
			monster[i].flag_byouga = 0;
			monster[i].prev_flag_byouga = 0;
	
			monster[i].src_attack1.x = 0;
			monster[i].src_attack1.y = 3;
			monster[i].src_attack1.w = 55;
			monster[i].src_attack1.h = 37;
			monster[i].dst_attack1.w = 55;
			monster[i].dst_attack1.h = 37;

			monster[i].power = 10;
		}

		else if(monster[i].Chara_info == bat) { // コウモリ

			monster[i].hp = 16;
			monster[i].max_hp = 16;

			monster[i].src.x = 0;
			monster[i].src.y = 0;
			monster[i].src.w = 40;
			monster[i].src.h = 20;
		
			monster[i].dst.w = 40;
			monster[i].dst.h = 20;

			monster[i].flag_byouga_x = 0;
			monster[i].flag_byouga_y = 0;
			monster[i].flag_byouga = 0;
	
			monster[i].src_attack1.x = 0;
			monster[i].src_attack1.y = 10;
			monster[i].src_attack1.w = 40;
			monster[i].src_attack1.h = 20;
			monster[i].dst_attack1.w = 40;
			monster[i].dst_attack1.h = 20;

			monster[i].power = 7;
		}
		else if(monster[i].Chara_info == dog) { // 犬

			printf("ddd2\n");
			monster[i].tg = 0;

			monster[i].hp = 200/*600*/;
			monster[i].max_hp = 200/*600*/;

			monster[i].src.x = 0;
			monster[i].src.y = 20;
			monster[i].src.w = 80;
			monster[i].src.h = 60;

			monster[i].dst.w = 80;
			monster[i].dst.h = 80;

			monster[i].flag_byouga_x = 0;
			monster[i].flag_byouga_y = 0;
			monster[i].flag_byouga = 0;

			monster[i].src_attack1.x = 0;
			monster[i].src_attack1.y = 15;
			monster[i].src_attack1.w = 96;
			monster[i].src_attack1.h = 65;

			monster[i].dst_attack1.w = 96;
			monster[i].dst_attack1.h = 80;

			monster[i].attack1_count = 0;

			monster[i].power = 13;

			monster[i].src_attack2.x = 0;
			monster[i].src_attack2.y = 15;
			monster[i].src_attack2.w = 80;
			monster[i].src_attack2.h = 65;

			monster[i].dst_attack2.w = 80;
			monster[i].dst_attack2.h = 80;

			monster[i].power2 = 5;
			monster[i].fire_num = 0;
			monster[i].fire_angle = 0;

			monster[i].attack1_num = 0;
			monster[i].pattern3_count = 0;
			monster[i].pattern3_direction = -1;
			monster[i].pattern3_attack = 0;

			monster[i].pattern4_direction = -1;
			monster[i].pattern4_attack = 0;
			monster[i].pattern4_excute = 0;
			monster[i].pattern4_interval = 0;

			monster[i].pattern5_excute = 0;
			monster[i].pattern5_interval = 0;
			monster[i].pattern5_angle = 0;
			monster[i].pattern5_attack = 0;

			monster[i].other_pattern = 0;
			

			for(j = 0; j < 5; j++) { // 斬撃に関して
				monster[i].zangeki[j].hp = 0;

				monster[i].zangeki[j].src.x = 0;
				monster[i].zangeki[j].src.y = 8;
				monster[i].zangeki[j].src.w = 40;
				monster[i].zangeki[j].src.h = 32;

				monster[i].zangeki[j].dst.w = 20;
				monster[i].zangeki[j].dst.h = 70;

				monster[i].zangeki[j].hit = 0;

				monster[i].zangeki[j].flag_zangeki = 0;

			}

			for(j = 0; j < 100; j++) {

				monster[i].fire[j].hp = 0;

				monster[i].fire[j].src.x = 0;
				monster[i].fire[j].src.y = 0;
				monster[i].fire[j].src.w = 20;
				monster[i].fire[j].src.h = 32;

				monster[i].fire[j].dst.w = 20;
				monster[i].fire[j].dst.h = 32;

				monster[i].fire[j].flag_fire = 0;

				monster[i].fire[j].flag_fire_init = 0;

				monster[i].fire[j].sum_x = 0;

			}
			printf("ddd3\n");

		}
		else if(monster[i].Chara_info == golem) { // ゴーレム

			monster[i].tg = 0;

			monster[i].hp = 800;
			monster[i].max_hp = 800;

			monster[i].src.x = 0;
			monster[i].src.y = 15;
			monster[i].src.w = 80;
			monster[i].src.h = 60;

			monster[i].dst.w = 80;
			monster[i].dst.h = 70;

			monster[i].flag_byouga_x = 0;
			monster[i].flag_byouga_y = 0;
			monster[i].flag_byouga = 0;

			monster[i].src_attack1.x = 23;
			monster[i].src_attack1.y = 15;
			monster[i].src_attack1.w = 97;
			monster[i].src_attack1.h = 65;

			monster[i].dst_attack1.w = 90;
			monster[i].dst_attack1.h = 70;

			monster[i].attack1_count = 0;

			monster[i].power = 8;

			monster[i].src_attack2.x = 0;
			monster[i].src_attack2.y = 15;
			monster[i].src_attack2.w = 80;
			monster[i].src_attack2.h = 65;

			monster[i].dst_attack2.w = 90;
			monster[i].dst_attack2.h = 70;

			monster[i].power2 = 15;
			monster[i].rock_direction = 0;

			monster[i].attack2_interval = 0;
			monster[i].attack2_excute = 0;

			monster[i].pattern3_interval;
			monster[i].pattern3_excute = 0;
			monster[i].excute_time = 0;

			monster[i].attack1_num = 0;
			monster[i].angle = 0;

			monster[i].other_pattern = 0;

			for(j = 0; j < 4; j++) {
				monster[i].rock[j].hp = 0;

				monster[i].rock[j].src.x = 0;
				monster[i].rock[j].src.y = 0;
				monster[i].rock[j].src.w = 40;
				monster[i].rock[j].src.h = 40;

				monster[i].rock[j].dst.x = 0;
				monster[i].rock[j].dst.y = 0;
				monster[i].rock[j].dst.w = 40;
				monster[i].rock[j].dst.h = 40;

				monster[i].rock[j].sum_x = 0;
				monster[i].rock[j].hit = 0;

				monster[i].rock[j].flag_rock = 0;
			}

		}

	}

	/*// 出現していたモンスターをすべて消去
	for(i = Monster_Num; i < MONSTER; i++) {
		monster[i].Chara_info = none; // 存在を消している
		monster[i].hp = 0;
		monster[i].flag_byouga_x = 0;
		monster[i].flag_byouga_y = 0;
		monster[i].flag_byouga = 0;
	}*/
	
}


/****************************************************************
関数名  : ReMake
機能    : マップやプレイヤーの位置を再配置する
引数    : 
出力    : なし
*****************************************************************/
void ReMake(int mapss[100][100], int map_start_x, int map_start_y) {

	/*// 今だけ利用
	for(i = 0; i < 15; i++) {
		for(j = 0; j < 24; j++) {
			if(i == 0) {
				mapss[i][j] = 1;
				if(j == 23) {
					mapss[i][j + 1] = 1;
				}
			}
			else if(i % 4 == 0) {
				if(i % 8 == 0) {
					if(j % 3 != 0) {
						mapss[i][j] = 1;
					}
					else if(j != 0 && j % 3 == 0) {
						j++;
					}
				}
				else {
					if(j % 4 != 0) {
						mapss[i][j] = 1;
					}
					else if(j != 0 && j % 4 == 0) {
						j++;
					}
				}
			}
		}
	}*/

	/*// 元々のマップ情報の消去
	map = SDL_CreateRGBSurfaceWithFormat(0,WALL_W * 70,WALL_H * 60, 32, img->format->format);
	SDL_FillRect(map,NULL,SDL_MapRGB(map->format,255,255,255));*/

	// 値を0に戻す
	dst_ladder.x = 0;
	dst_floor.x = 0;
	dst_exit.x = 0;
	dst_background.x = 0;

	printf("\n\n\n");

	for(i = 0; i < 49; i++) {
		for(j = 0; j < 61; j++) {
			printf("%d ", mapss[i][j]);
		}
		printf("\n");
	}

	// マップ
	printf("\n\n\n");

	dst.y = 0;
	dst.x = 0;
	printf("player[clientID].x=%d\n",player[clientID].x);
	printf("player[clientID].y=%d\n",player[clientID].y); 
	for(j = 0; j < 49; j++, dst.y += WALL_H) {
		dst.x = 0;
		for(i = 0; i < 61; i++, dst.x += WALL_W) {
			if(mapss[j][i] == 1) { // 壁
				src.w = WALL_W;
				printf("a ");
				SDL_BlitSurface(img, &src, map, &dst);
			}
			else if(mapss[j][i] == 2) { // ハシゴ
				//src.w = 0;
				printf("b ");
				dst_ladder.x = dst.x + 5;
				dst_ladder.y = dst.y;
				dst_background.x = dst.x;
				dst_background.y = dst.y;
				SDL_BlitSurface(background, &src_background,map, &dst_background);
				SDL_BlitSurface(img_ladder, &src_ladder,map, &dst_ladder);
			}
			else if(mapss[j][i] == 3) { // 床
				printf("c ");
				dst_background.x = dst.x;
				dst_background.y = dst.y;
				SDL_BlitSurface(background, &src_background,map, &dst_background);
				dst_floor.x = dst.x;
				dst_floor.y = dst.y;
				SDL_BlitSurface(img_floor, &src_floor,map, &dst_floor);
			}
			else if(mapss[j][i] == 7) { // 出口
				printf("x ");
				dst_background.x = dst.x;
				dst_background.y = dst.y;
				SDL_BlitSurface(background, &src_background,map, &dst_background);
				dst_exit.x = dst.x + 5;
				dst_exit.y = dst.y + 13;
				SDL_BlitSurface(img_exit, &src_exit, map, &dst_exit);
			}
			else if(mapss[j][i] == 13) { // 床
				printf("f ");
				dst_background.x = dst.x;
				dst_background.y = dst.y;
				SDL_BlitSurface(background, &src_background,map, &dst_background);
				dst_floor.x = dst.x;
				dst_floor.y = dst.y;
				SDL_BlitSurface(img_floor, &src_floor,map, &dst_floor);
				mapss[j][i] = 3;
			}
			else if(mapss[j][i] == 0) { // 背景
				src.w = 0;
				dst_background.x = dst.x;
				dst_background.y = dst.y;
				SDL_BlitSurface(background, &src_background,map, &dst_background);
				if(i == player[clientID].x / 50 && j == player[clientID].y / 50) {
					printf("# ");
				}
				else {
					printf("  ");
				}
			}

			/*src.y = 0;
			if(j > 48) {
				src.w = 50;
				SDL_BlitSurface(img, &src,map, &dst);
			}
			if(i > 60) {
				src.w = 50;
				SDL_BlitSurface(img, &src,map, &dst);
			}*/


			/*SDL_BlitSurface(img, &src,map, &dst);*/
			
		}
				printf("\n");
		
	}

	// プレイヤーの情報の更新
	player[clientID].x = map_start_x * 600 + Playerx;       //map_start_x * 12 + WALL_W * 3;
	player[clientID].y = map_start_y * 600 + Playery;       //map_start_y * 12 + WALL_H * 3;
	player[clientID].fall_count = 0;
	srcMap.x = map_start_x * 600;
	srcMap.y = map_start_y * 600;
	srcMap.w = 1000;
	srcMap.h = 800;
	dstMap.x = 0;
	dstMap.y = 0;
	dstMap.w = 1000;
	dstMap.h = 800;

	for(i = 0; i < Client_Num; i++) {
		if(i != clientID) {
			player[i].x = map_start_x * 600 + Playerx;
			player[i].y = map_start_y * 600 + Playery;
			player[i].stop_count = 0;
			player[i].judge_stop = 0;
			player[i].attack1_count = 0;
			player[i].prev_stts = 0;
			player[clientID].judge_ladder = 0;
		}
	}


	// 出現していたモンスターをすべて消去
	//if(clientID == 0) {
		for(i = 0/*Monster_Num*/; i < MONSTER; i++) {
			//monster[i].Chara_info = none; // 存在を消している
			monster[i].hp = 0;
			//moninfo[i].hp=monster[i].hp;
			monster[i].tg = NO_TARGET;
			//monster[i].flag_byouga_x = 0;
			//monster[i].flag_byouga_y = 0;
			//monster[i].flag_byouga = 0;
			//moninfo_command(moninfo[i],i);
			//TargetInfo_command(NO_TARGET,i);
		}
	//}
	
	monster_Initialize2();

	SDL_Delay(1000);

	//GAMEStts = 3;
	gotoboss_command(2);
	
	/*while(GAMEStts==3){

		
		printf("GS=%d\n",GAMEStts);
		//rr=SendRecvManager;
		//printf("rr=%d\n");
		}*/

	
}


/*****************************************************************
関数名	: DestroyWindow
機能	: SDLを終了する
引数	: なし
出力	: なし
*****************************************************************/
void DestroyWindow(void)
{
	SDL_Quit();
	SDL_DestroyTexture(texture);
	// プレイヤー
	SDL_DestroyTexture(texture_Player_death);
	SDL_DestroyTexture(texture_Player);
	SDL_DestroyTexture(texture_Player_stand);
	SDL_DestroyTexture(texture_Player_attack1);
	SDL_DestroyTexture(texture_Player_attack2);
	SDL_DestroyTexture(texture_Player_weapon);
	SDL_DestroyTexture(texture_Player_back);
	SDL_DestroyTexture(texture_magic);
	// モンスター(雑魚)
	SDL_DestroyTexture(texture_monster);
	SDL_DestroyTexture(texture_monster_attack);
	// モンスター(中ボス)
	SDL_DestroyTexture(texture_Bossmonster);
	SDL_DestroyTexture(texture_Bossmonster_attack1);
	SDL_DestroyTexture(texture_Bossmonster_attack2);
	SDL_DestroyTexture(texture_Bossmonster_weapon);
	SDL_DestroyTexture(texture_Bossmonster_weapon2);
	// 名前とhp
	SDL_DestroyTexture(texture_name);
	SDL_DestroyTexture(texture_hp);
	// フォントを閉じる
    	TTF_CloseFont(ttf[1]);
    	TTF_CloseFont(ttf[0]);
    	// フォント利用終了
    	TTF_Quit();
}

/*****************************************************************
関数名	: WindowEvent
機能	: メインウインドウに対するイベント処理を行う
引数	: int		num		: 全クライアント数
出力	: なし
*****************************************************************/
void WindowEvent(int num)
{
	SDL_Event event;
	SDL_MouseButtonEvent *mouse;
	int buttonNO;
	//printf("777\n");
    /* 引き数チェック */
    assert(0<num && num<=MAX_CLIENTS);

	if(GAMEStts==1){//関数化してもできなかったよ〜(´・ω・｀)
		texture = SDL_CreateTextureFromSurface(renderer,map);

		// ナイト
		texture_Player[0] = SDL_CreateTextureFromSurface(renderer,img_playerK);
		texture_Player_attack1[0] = SDL_CreateTextureFromSurface(renderer, img_playerK_attack1);
		texture_Player_back[0] = SDL_CreateTextureFromSurface(renderer, img_playerK_back);
		SDL_FreeSurface(img_playerK);
		SDL_FreeSurface(img_playerK_attack1);
		SDL_FreeSurface(img_playerK_back);
		// 魔法使い
		texture_Player[1] = SDL_CreateTextureFromSurface(renderer,img_playerM);
		texture_Player_stand[1] = SDL_CreateTextureFromSurface(renderer,img_playerM_stand);
		texture_Player_attack1[1] = SDL_CreateTextureFromSurface(renderer, img_playerM_attack1);
		texture_Player_attack2[1] = SDL_CreateTextureFromSurface(renderer, img_playerM_attack2);
		texture_Player_back[1] = SDL_CreateTextureFromSurface(renderer, img_playerM_back);
		texture_magic[0] = SDL_CreateTextureFromSurface(renderer, img_playerM_magic1);
		texture_magic[1] = SDL_CreateTextureFromSurface(renderer, img_playerM_magic2);
		SDL_FreeSurface(img_playerM);
		SDL_FreeSurface(img_playerM_stand);
		SDL_FreeSurface(img_playerM_attack1);
		SDL_FreeSurface(img_playerM_attack2);
		SDL_FreeSurface(img_playerM_back);
		SDL_FreeSurface(img_playerM_magic1);
		SDL_FreeSurface(img_playerM_magic2);
		// Ninja
		texture_Player[2] = SDL_CreateTextureFromSurface(renderer,img_playerN);
		texture_Player_stand[2] = SDL_CreateTextureFromSurface(renderer,img_playerN_stand);
		texture_Player_attack1[2] = SDL_CreateTextureFromSurface(renderer, img_playerN_attack1);
		texture_Player_attack2[2] = SDL_CreateTextureFromSurface(renderer, img_playerN_attack2);
		texture_Player_weapon[2] = SDL_CreateTextureFromSurface(renderer, img_playerN_weapon);
		texture_Player_back[2] = SDL_CreateTextureFromSurface(renderer, img_playerN_back);
		SDL_FreeSurface(img_playerN);
		SDL_FreeSurface(img_playerN_stand);
		SDL_FreeSurface(img_playerN_attack1);
		SDL_FreeSurface(img_playerN_attack2);
		SDL_FreeSurface(img_playerN_weapon);
		SDL_FreeSurface(img_playerN_back);
		// Eater
		texture_Player[3] = SDL_CreateTextureFromSurface(renderer,img_playerE);
		texture_Player_attack1[3] = SDL_CreateTextureFromSurface(renderer, img_playerE_attack1_1);
		texture_Player_attack2[3] = SDL_CreateTextureFromSurface(renderer, img_playerE_attack2);
		texture_Player_back[3] = SDL_CreateTextureFromSurface(renderer, img_playerE_back);
		// Eater の通常攻撃のsurfaceは開放しない
		SDL_FreeSurface(img_playerE);
		SDL_FreeSurface(img_playerE_attack2);
		SDL_FreeSurface(img_playerE_back);
		// 骸骨
		texture_Player[4] = SDL_CreateTextureFromSurface(renderer,img_playerS);
		texture_Player_stand[4] = SDL_CreateTextureFromSurface(renderer,img_playerS_stand);
		texture_Player_attack1[4] = SDL_CreateTextureFromSurface(renderer, img_playerS_attack1);
		texture_Player_attack2[4] = SDL_CreateTextureFromSurface(renderer, img_playerS_attack2);
		texture_Player_weapon[4] = SDL_CreateTextureFromSurface(renderer, img_playerS_weapon);
		texture_Player_back[4] = SDL_CreateTextureFromSurface(renderer, img_playerS_back);
		SDL_FreeSurface(img_playerS);
		SDL_FreeSurface(img_playerS_stand);
		SDL_FreeSurface(img_playerS_attack1);
		SDL_FreeSurface(img_playerS_attack2);
		SDL_FreeSurface(img_playerS_weapon);
		SDL_FreeSurface(img_playerS_back);
		// 死
		texture_Player_death = SDL_CreateTextureFromSurface(renderer,img_player_death);
		SDL_FreeSurface(img_player_death);
		// スライム
		texture_monster[0] = SDL_CreateTextureFromSurface(renderer,img_slime);
		texture_monster_attack[0] = SDL_CreateTextureFromSurface(renderer,img_slime_attack);
		SDL_FreeSurface(img_slime);
		SDL_FreeSurface(img_slime_attack);
		// リザード
		texture_monster[1] = SDL_CreateTextureFromSurface(renderer,img_lizard);
		texture_monster_attack[1] = SDL_CreateTextureFromSurface(renderer,img_lizard_attack);
		SDL_FreeSurface(img_lizard);
		SDL_FreeSurface(img_lizard_attack);
		// コウモリ
		texture_monster[2] = SDL_CreateTextureFromSurface(renderer,img_bat);
		texture_monster_attack[2] = SDL_CreateTextureFromSurface(renderer,img_bat_attack);
		SDL_FreeSurface(img_bat);
		SDL_FreeSurface(img_bat_attack);
		// 犬
		texture_Bossmonster[0] = SDL_CreateTextureFromSurface(renderer,img_dog);
		texture_Bossmonster_attack1[0] = SDL_CreateTextureFromSurface(renderer,img_dog_attack1);
		texture_Bossmonster_attack2[0] = SDL_CreateTextureFromSurface(renderer,img_dog_attack2);
		texture_Bossmonster_weapon[0] = SDL_CreateTextureFromSurface(renderer,img_dog_weapon);
		texture_Bossmonster_weapon2[0] = SDL_CreateTextureFromSurface(renderer,img_dog_weapon2);
		SDL_FreeSurface(img_dog);
		SDL_FreeSurface(img_dog_attack1);
		SDL_FreeSurface(img_dog_attack2);
		SDL_FreeSurface(img_dog_weapon);
		SDL_FreeSurface(img_dog_weapon2);
		// ゴーレム
		texture_Bossmonster[1] = SDL_CreateTextureFromSurface(renderer,img_golem);
		texture_Bossmonster_attack1[1] = SDL_CreateTextureFromSurface(renderer,img_golem_attack1);
		texture_Bossmonster_attack2[1] = SDL_CreateTextureFromSurface(renderer,img_golem_attack2);
		texture_Bossmonster_weapon[1] = SDL_CreateTextureFromSurface(renderer,img_golem_weapon);
		SDL_FreeSurface(img_golem);
		SDL_FreeSurface(img_golem_attack1);
		SDL_FreeSurface(img_golem_attack2);
		SDL_FreeSurface(img_golem_weapon);
	
		// 名前について
		sprintf(name_str[clientID], "clientId : %d", clientID);
		strings_name[clientID] = TTF_RenderUTF8_Blended(ttf[0], name_str[clientID], white);
		texture_name[clientID] = SDL_CreateTextureFromSurface(renderer, strings_name[clientID]);
		//SDL_Rect name_src1 = {0, 0, strings_name->w, strings_name->h};
		name_src1.x = 0;
		name_src1.y = 0;
		name_src1.w = strings_name[clientID]->w;
		name_src1.h = strings_name[clientID]->h;
		//SDL_Rect name_dst1 = {8, 17, strlen(name_str[clientID]) * 8, 15};
		name_dst1.x = 8;
		name_dst1.y = 17;
		name_dst1.w = strlen(name_str[clientID]) * 8;
		name_dst1.h = 15;
	
		for(int i = 0; i < Client_Num; i++) {
			if(i != clientID) {
				sprintf(name_str[i], "clientId : %d", i);
				strings_name[i] = TTF_RenderUTF8_Blended(ttf[0], name_str[i], white);
				texture_name[i] = SDL_CreateTextureFromSurface(renderer, strings_name[i]);
			}
		}

		//monster_Initialize();

		GAMEStts=2;
			//アシカン（１／７）
		SE(BGM_Field);
	}

	if(GAMEStts == 4) {
		SDL_DestroyTexture(texture);
		texture = SDL_CreateTextureFromSurface(renderer,map);
		GAMEStts = 5;
		loop_count = 0;
	}

	loop_count++;

	flag_wall_right = 0;

	SDL_RenderClear(renderer);


/*********************************************************************************************************************
プレイヤーのみ
*********************************************************************************************************************/

	
		if((player[clientID].fly == 2) || (player[clientID].fly == 3)) {
			if(player[clientID].judge_ladder == 0) {
				if(loop_count % 3 != 0) {
					player[clientID].judge_fall = 1;
					flag_wall_down = 0;

					player_jump = 0;
					player[clientID].y++;
					srcMap.y++;
					player[clientID].fall_count++;
					if(srcMap.y < 0) {
						srcMap.y = 0;
						dstMap.y += 1;
					}
		
					if(dstMap.y > 0) {
						dstMap.y--;
						srcMap.y--;
					}
				}
				else {
					player[clientID].judge_fall = 0;
				}
			}
		}
		else {
			player[clientID].judge_fall = 0;
		}

/********************************************************************************************************************/

	if(player[clientID].stts == 0) { // 操作しているキャラが生きている時
		//ジョイスティック処理

		//左キー操作//
		if((stick_l == 1) && (player[clientID].attack1 != 1)){
			if(player[clientID].Chara_info == witch) {
				if(!((player[clientID].attack2 == 3) || (player[clientID].attack2 == 4))) {
					player[clientID].direction = 1;
				}
			}
			else if(player[clientID].Chara_info == eater) {
				if(player[clientID].attack2 != 2) {
					player[clientID].direction = 1;
				}
			}
			else {
				player[clientID].direction = 1;
			}
			if(player[clientID].attack2 != 1) {
				if(player[clientID].Chara_info == witch || player[clientID].Chara_info == eater) {
					if(player[clientID].attack2 == 0) {
						if(loop_count % 4 == 0) {
							player[clientID].x -= 1;
							srcMap.x -= 1;
		

							if(srcMap.x < 0) {
								dstMap.x += 1;
								srcMap.x = 0;
							}
						}
					}
				}
				else {
					if(loop_count % 4 == 0) {
						player[clientID].x -= 1;
						srcMap.x -= 1;
		

						if(srcMap.x < 0) {
							dstMap.x += 1;
							srcMap.x = 0;
						}
					}
				}
	
				//srcMap.w = 1000 - dstMap.x;
				if(loop_count % 60 == 0) {
					player[clientID].src.x += Playerw;
					if(player[clientID].Chara_info == knite) { // knite
						if(player[clientID].src.x == Playerw * 2) {
							player[clientID].src.x = 0;
						}
					}
					else if(player[clientID].Chara_info == witch) { // witch
						if(player[clientID].src.x == Playerw * 4 + 5) {
							player[clientID].src.x = 5;
						}
					}
					else if(player[clientID].Chara_info == ninja) { // ninja
						if(player[clientID].src.x == Playerw * 4) {
							player[clientID].src.x = 0;
						}
					}
					else if(player[clientID].Chara_info == eater) { // eater
						if(player[clientID].src.x == Playerw * 4) {
							player[clientID].src.x = Playerw;
						}
					}
					else if(player[clientID].Chara_info == 4) { // skeleton
						if(player[clientID].src.x == Playerw * 4) {
							player[clientID].src.x = 0;
						}
					}
				}
				//	event.jaxis.value = 0;
			}
		}

		//右キー操作//
		if((stick_r == 1) && (player[clientID].attack1 != 1)){
			if(player[clientID].Chara_info == witch) {
				if(!((player[clientID].attack2 == 3) || (player[clientID].attack2 == 4))) {
					player[clientID].direction = 0;
				}
			}
			else if(player[clientID].Chara_info == eater) {
				if(player[clientID].attack2 != 2) {
					player[clientID].direction = 0;
				}
			}
			else {
				player[clientID].direction = 0;
			}
			if(player[clientID].attack2 != 1) {
				if(player[clientID].Chara_info == witch || player[clientID].Chara_info == eater) {
					if(player[clientID].attack2 == 0) {
						if(loop_count % 4 == 0) {
							player[clientID].x += 1;
							srcMap.x += 1;
			
	
							if(dstMap.x > 0) {
								dstMap.x -= 1;
								srcMap.x -= 1;
							}
						}
					}
				}
				else {
					if(loop_count % 4 == 0) {
						player[clientID].x += 1;
						srcMap.x += 1;
			
	
						if(dstMap.x > 0) {
							dstMap.x -= 1;
							srcMap.x -= 1;
						}
					}
				}
				//srcMap.w = 1000 + dstMap.x;
				if(loop_count % 60 == 0) {
					player[clientID].src.x += Playerw;
					if(player[clientID].Chara_info == knite) {
						if(player[clientID].src.x == Playerw * 2) {
							player[clientID].src.x = 0;
						}
					}
					else if(player[clientID].Chara_info == witch) {
						if(player[clientID].src.x == Playerw * 4 + 5) {
							player[clientID].src.x = 5;
						}
					}
					else if(player[clientID].Chara_info == ninja) {
						if(player[clientID].src.x == Playerw * 4) {
							player[clientID].src.x = 0;
						}
					}
					else if(player[clientID].Chara_info == eater) {
						if(player[clientID].src.x == Playerw * 4) {
							player[clientID].src.x = Playerw;
						}
					}
					else if(player[clientID].Chara_info == skeleton) {
						if(player[clientID].src.x == Playerw * 4) {
							player[clientID].src.x = 0;
						}
					}
				}
			}
			//	event.jaxis.value = 0;
		}

// ハシゴに捕まっている時の処理
		// 上
		if(stick_u == 1) {
			if(loop_count % 6 == 0) {
				player[clientID].y -= 1;
				srcMap.y -= 1;
				if(srcMap.y < 0) {
					srcMap.y = 0;
					dstMap.y += 1;
				}
			}
			if(loop_count % 120 == 0) {
				if(player[clientID].Chara_info == knite) { // knite
					player[clientID].src_ladder.x += 40;
					if(player[clientID].src_ladder.x == 80) {
						player[clientID].src_ladder.x = 0;
					}
				}
				else if(player[clientID].Chara_info == witch) { // witch
					player[clientID].src_ladder.x += 40;
					if(player[clientID].src_ladder.x == 160) {
						player[clientID].src_ladder.x = 0;
					}
				}
				else if(player[clientID].Chara_info == ninja) { // ninja
					player[clientID].src_ladder.x += 40;
					if(player[clientID].src_ladder.x == 80) {
						player[clientID].src_ladder.x = 0;
					}
				}
				else if(player[clientID].Chara_info == eater) { // eater
					player[clientID].src_ladder.x += 40;
					if(player[clientID].src_ladder.x == 80) {
						player[clientID].src_ladder.x = 0;
					}
				}
				else if(player[clientID].Chara_info == skeleton) { // skeleton
					player[clientID].src_ladder.x += 40;
					if(player[clientID].src_ladder.x == 80) {
						player[clientID].src_ladder.x = 0;
					}
				}
			}
		}

		// 下
		if(stick_d == 1) {
			if(loop_count % 6 == 0) {
				player[clientID].y += 1;
				srcMap.y += 1;
				if(srcMap.y < 0) {
					srcMap.y = 0;
					dstMap.y += 1;
				}
		
				if(dstMap.y > 0) {
					dstMap.y--;
					srcMap.y--;
				}
			}
			if(loop_count % 120 == 0) {
				if(player[clientID].Chara_info == knite) { // knite
					player[clientID].src_ladder.x += 40;
					if(player[clientID].src_ladder.x == 80) {
						player[clientID].src_ladder.x = 0;
					}
				}
				else if(player[clientID].Chara_info == witch) { // witch
					player[clientID].src_ladder.x += 40;
					if(player[clientID].src_ladder.x == 160) {
						player[clientID].src_ladder.x = 0;
					}
				}
				else if(player[clientID].Chara_info == ninja) { // ninja
					player[clientID].src_ladder.x += 40;
					if(player[clientID].src_ladder.x == 80) {
						player[clientID].src_ladder.x = 0;
					}
				}
				else if(player[clientID].Chara_info == eater) { // eater
					player[clientID].src_ladder.x += 40;
					if(player[clientID].src_ladder.x == 80) {
						player[clientID].src_ladder.x = 0;
					}
				}
				else if(player[clientID].Chara_info == skeleton) { // skeleton
					player[clientID].src_ladder.x += 40;
					if(player[clientID].src_ladder.x == 80) {
						player[clientID].src_ladder.x = 0;
					}
				}
			}
		}

		if(player[clientID].judge_ladder == 0) {
			stick_u = 0;
			stick_d = 0;
		}



		//カン終了（11/7）
/*********************************************************************************/
		info.attack1=false;

/**********************************************************************************/

		if (SDL_PollEvent(&event)) {
		
			//カン開始（11/5作成）
			switch(event.type){

				case SDL_KEYDOWN:
					switch (event.key.keysym.sym) {
	   	 				case SDLK_ESCAPE:printf("EEEEND\n");
								SendEndCommand();
	                       			  		break;
	
						case SDLK_LEFT:  //printf("lleft\n");
								stick_l=1;
								player[clientID].judge_ladder = 0;
								break;
					
						case SDLK_RIGHT:  //printf("rright\n");
								stick_r=1;
								player[clientID].judge_ladder = 0;
								break;
						case SDLK_UP:   player[clientID].judge_ladder = 1;
								stick_u=1;
								if(player[clientID].exit == 1) {
							
								gotoboss_command(1);
								printf("vwefskdty\n");
							
								}

								break;
						
						case SDLK_DOWN: if(player[clientID].stand_floor == 1) {
									player[clientID].fall_floor = 1;
								}
								stick_d=1;
								break;
						case SDLK_SPACE:if(player[clientID].fly == 2) {
									player[clientID].fly = 1;
								}
								player[clientID].judge_ladder = 0;
								break;
	
						case SDLK_a: if(player[clientID].judge_ladder == 0) {
								if(player[clientID].attack2 == 0) {
								player[clientID].attack1 = 1;
							     }
							     }
								break;
	
						case SDLK_s: if(player[clientID].judge_ladder == 0) {
								if(player[clientID].Chara_info == 1) { // witch
								player[clientID].attack2 = 1;
								player[clientID].attack1 = 0;
							     }
							     if(player[clientID].Chara_info == 2 && player[clientID].judge_weapon == 0) { // 	Ninja
								player[clientID].attack2 = 1;
								player[clientID].attack1 = 0;
							     }
							     if(player[clientID].Chara_info == 4 && player[clientID].judge_weapon == 0) { // 	skeleton
								player[clientID].attack2 = 1;
								player[clientID].attack1 = 0;
							     }
							     }
							     break;

					}
					break;

				case SDL_KEYUP: 
					switch (event.key.keysym.sym) {
	   	 				
						case SDLK_LEFT:  //printf("lleft\n");
								stick_l=0;
								break;
					
						case SDLK_RIGHT: // printf("rright\n");
								stick_r=0;
								break;
						case SDLK_s: if(player[clientID].attack2 == 1) {
								player[clientID].attack2 = 2;
							     }
							     break;
						case SDLK_UP:   //player[clientID].judge_ladder = 0;
								stick_u=0;
								break;
						
						case SDLK_DOWN: stick_d=0;
								break;
					}
					break;
	      	 	
				//十字キーの操作
				case SDL_JOYAXISMOTION:

					//左右キーの操作
					if(event.jaxis.axis == 0){
						
						if(event.jaxis.value < 0)	//左フラグを立てる（while(1)のif文にジャンプ）
							stick_l = 1;
						if(event.jaxis.value > 0)	//右フラグを立てる（while(1)のif文にジャンプ）
							stick_r = 1;
						if(event.jaxis.value == 0) {
							stick_r = 0;
							stick_l = 0;
						}
						if(player[clientID].judge_ladder == 1) {
							stick_l = 0;
							stick_r = 0;
						}
							
	
	
	
					//上下キーの操作
					}else if(event.jaxis.axis == 1){
						//上キー操作
						if(player[clientID].judge_ladder == 1) {
							if(event.jaxis.value < 0){
								stick_u = 1;
								//event.jaxis.value = 0;
							}
							//下キー操作
							if(event.jaxis.value > 0){
								stick_d = 1;
								//event.jaxis.value = 0;
							}
							if(event.jaxis.value == 0) {
								stick_u = 0;
								stick_d = 0;
							}
						}
						if(event.jaxis.value > 0){ // 床を抜ける
							if(player[clientID].stand_floor == 1) {
								player[clientID].fall_floor = 1;
							}
						}
						if(player[clientID].exit == 1) {
							if(event.jaxis.value < 0){
								
								//stick_u = 1;
								//event.jaxis.value = 0;
								gotoboss_command(1);
								GAMEStts = 3;
								printf("vwefskdty\n");
							}
						}
					}
	
					break;/*十字キーcase分のbreak!*/
	
	
	
	
	
				 //ジョイパッドボタン操作(押す)
				case SDL_JOYBUTTONDOWN:
	
					//真ん中の12ボタンを押したとき
					if(event.jbutton.button == 11){
						// 関数内ではジョイスティックの開放ができなかったのでここでしている
						SDL_JoystickClose(joystick); 
						SendEndCommand();
					}
	
					//下の3ボタンを押したとき
					if(event.jbutton.button == 2){
						if(player[clientID].fly == 2) {
							player[clientID].fly = 1;
							player[clientID].judge_ladder = 0;
						}
					}
	
					// ボタン7を押した時
					if(event.jbutton.button == 6) {

						if(player[clientID].judge_ladder == 0) {

							if(player[clientID].Chara_info == witch) { // witch
								player[clientID].attack2 = 1;
								player[clientID].attack1 = 0;
							}
	
							if(player[clientID].Chara_info == ninja && player[clientID].judge_weapon == 0) { // Ninja
								SE(SE_Throw);//アシカン（１２／２１）
								player[clientID].attack2 = 1;
								player[clientID].attack1 = 0;
							}

							if(player[clientID].Chara_info == eater) {

								player[clientID].attack2 = 1;
								player[clientID].attack1 = 0;
							}
	
							if(player[clientID].Chara_info == skeleton && player[clientID].judge_weapon == 0) { // skeleton
								player[clientID].attack2 = 1;
								player[clientID].attack1 = 0;
							}
								
						}
					}

					// ボタン8を押した時
					if(event.jbutton.button == 7) {
						if(player[clientID].judge_ladder == 0) {
							SE(SE_Attack);//アシカン（１２／２１）
							if(player[clientID].attack2 == 0) {
								player[clientID].attack1 = 1;
							}
						}
					}

					// 1ボタンを押した時
					if(event.jbutton.button == 0) {
						player[clientID].judge_ladder = 1;
					}

					// 5ボタンを押した時
					if(event.jbutton.button == 4) {
						if(player[clientID].Chara_info == witch) {
							if(player[clientID].magic_mode == 1) { // 炎に変更
								player[clientID].magic_mode = 0;

								player[clientID].magic_time = 700;
								player[clientID].weapon_x = 0;
								player[clientID].weapon_y = 0;
								player[clientID].src_weapon.x = 12;
								player[clientID].src_weapon.y = 17;
								player[clientID].src_weapon.w = 15;
								player[clientID].src_weapon.h = 15;
								player[clientID].dst_weapon.w = 30;
								player[clientID].dst_weapon.h = 30;
								player[clientID].power2 = 8;
							}
						}
					}

					// 6ボタンを押した時
					if(event.jbutton.button == 5) {
						if(player[clientID].Chara_info == witch) {
							if(player[clientID].magic_mode == 0) { // 雷に変更
								player[clientID].magic_mode = 1;

								player[clientID].magic_time = 100;
								player[clientID].weapon_x = 0;
								player[clientID].weapon_y = 0;
								player[clientID].src_weapon.x = 27;
								player[clientID].src_weapon.y = 17;
								player[clientID].src_weapon.w = 42;
								player[clientID].src_weapon.h = 23;
								player[clientID].dst_weapon.w = 30;
								player[clientID].dst_weapon.h = 30;
								player[clientID].power2 = 12;
							}
						}
					}
	
					break;/*ボタン操作case分のbreak!*/     //カン終了（11/5制作）
	
	
				// ジョイパッドボタン操作(離す)
				case SDL_JOYBUTTONUP:
	
					// ボタン7を離した時
					if(event.jbutton.button == 6) {
						if(player[clientID].attack2 == 1) {
							player[clientID].attack2 = 2;
						}
					}
	
					break;
			}
		}
	






/*****************************************************************************************************************
ジャンプに対する処理
*****************************************************************************************************************/


			if(player[clientID].fly == 1) {
				if(loop_count % 3 != 0) {
					player[clientID].y -= 1;
					srcMap.y -= 1;
					player_jump += 1;
					if(player_jump >= 200) {
						player[clientID].fly = 3;
					}
					if(srcMap.y < 0) {
						srcMap.y = 0;
						dstMap.y += 1;
					}
				}
			}


/*****************************************************************************************************************
プレイヤーの通常攻撃に対する処理
******************************************************************************************************************/


			if(player[clientID].attack1 == 1) {
				loop_count_attack++;
				if(loop_count_attack % 120 == 0) {
					if(player[clientID].Chara_info == knite) {
						player[clientID].src_attack1.x = 56;
					}
					else if(player[clientID].Chara_info == witch) {
						player[clientID].src_attack1.x = 40;
					}
					else if(player[clientID].Chara_info == ninja) {
						player[clientID].src_attack1.x = 80;
					}
					else if(player[clientID].Chara_info == eater) {
						player[clientID].src_attack1.x = 80;
					}
					else if(player[clientID].Chara_info == skeleton) {
						player[clientID].src_attack1.x = 80;
					}
				}
				if(loop_count_attack % 240 == 0) {
					player[clientID].src_attack1.x = 0;
					player[clientID].attack1 = 0;
					loop_count_attack = 0;
					player[clientID].attack_one = 0;
				}
			}




/*****************************************************************************************************************
プレイヤーの攻撃2(特殊攻撃)に対する処理
******************************************************************************************************************/


			if(player[clientID].attack2 != 0) {
	
				if(player[clientID].Chara_info == witch) { // witch
					if(player[clientID].attack2 == 1)
						player[clientID].attack_store_count++;
					else if(player[clientID].attack2 == 2) {
						if(player[clientID].attack_store_count > player[clientID].magic_time) {
							player[clientID].attack2 = 3;
							player[clientID].attack_store_count = 0;
							player[clientID].flag_magic = 1;
							info.attack2_act = true;
						}
						else {
							player[clientID].attack2 = 0;
							player[clientID].attack_store_count = 0;
							player[clientID].flag_magic = 0;
							info.attack2_act = false;
						}
					}
	
					else if(player[clientID].attack2 == 3) {
						player[clientID].src_attack2.x = 60;
						player[clientID].src_attack2.w = 60;
						player[clientID].dst_attack2.w = 60;
						player[clientID].attack2 = 4;
						if(player[clientID].direction == 0) {
							player[clientID].weapon_x = player[clientID].x + player[clientID].dst.w + 15;
							player[clientID].weapon_y = player[clientID].y + 18;
						}
						else {
							player[clientID].weapon_x = player[clientID].x - 15;
							player[clientID].weapon_y = player[clientID].y + 18;
						}
					}
	
					else if(player[clientID].attack2 == 4) {
						player[clientID].attack_delay++;
						if(player[clientID].attack_delay > 500) {
							player[clientID].attack_delay = 0;
							player[clientID].attack2 = 0;
							player[clientID].src_attack2.x = 0;
							player[clientID].src_attack2.w = 40;
							player[clientID].dst_attack2.w = 40;
							player[clientID].flag_magic = 0;
							player[clientID].attack2_one = 0;
						}
					} 
				}
						
	
				if(player[clientID].Chara_info == ninja) { // Ninja
					if(player[clientID].attack2 == 2 && player[clientID].judge_weapon == 0) {
						player[clientID].src_attack2.x = 40;
						player[clientID].judge_weapon = 1;
						player[clientID].attack2 = 3;
						player[clientID].weapon_x = player[clientID].x;
						player[clientID].weapon_y = player[clientID].y + 10;
						player[clientID].weapon_direction = player[clientID].direction;
					}
	
					if(player[clientID].attack2 == 3) {
						player[clientID].attack_delay++;
						if(player[clientID].attack_delay > 500) {
							player[clientID].attack_delay = 0;
							player[clientID].attack2 = 0;
							player[clientID].src_attack2.x = 0;
							info.attack2_act = true;

						}
					} 
				}

				if(player[clientID].Chara_info == eater) { // Eater
					if(player[clientID].attack2 == 2) {
						if(loop_count % 100 == 0) {
							player[clientID].src_attack2.x += 80;
							if(player[clientID].src_attack2.x == 720) {
								player[clientID].src_attack2.x = 0;
								player[clientID].attack2 = 3;
								player[clientID].attack2 = 0;
							}
						}
					}
				}

				if(player[clientID].Chara_info == skeleton) { // 骸骨
					if(player[clientID].attack2 == 2 && player[clientID].judge_weapon == 0) {
						player[clientID].src_attack2.x = 40;
						player[clientID].judge_weapon = 1;
						player[clientID].attack2 = 3;
						player[clientID].weapon_x = player[clientID].x;
	
						if(player[clientID].direction == 0)
							player[clientID].weapon_x += Playerw - 10;
	
						player[clientID].weapon_y = player[clientID].y;
						player[clientID].weapon_direction = player[clientID].direction;
					}
	
					if(player[clientID].attack2 == 3) {
						player[clientID].attack_delay++;
						if(player[clientID].attack_delay > 500) {
							player[clientID].attack_delay = 0;
							player[clientID].attack2 = 0;
							player[clientID].src_attack2.x = 0;
	
						}
					} 
				}
	
			}

			// 魔法の軌道
			if(player[clientID].flag_magic == 1) {
				if(player[clientID].magic_mode == 1) { // Thunder
					if(player[clientID].attack_delay > 300) {
						player[clientID].src_weapon.x = 186;
					}
					else if(player[clientID].attack_delay > 100) {
						player[clientID].src_weapon.x = 106;
					}
					else {
						player[clientID].src_weapon.x = 27;
					}
				}
				else { // fire
					if(player[clientID].direction == 0) {
						player[clientID].weapon_x++;
					}
					else {
						player[clientID].weapon_x--;
					}
				}
			}

			// 手裏剣の軌道の計算
			if(player[clientID].Chara_info == ninja) {
				if(player[clientID].judge_weapon == 1) {
	
					if(loop_count % 2 == 0) {
						if(player[clientID].weapon_direction == 0) {
							player[clientID].weapon_x++;
						}
						else {
							player[clientID].weapon_x--;
						}
					}

					player[clientID].dst_weapon.x = player[clientID].weapon_x - player[clientID].x + Playerx;
					player[clientID].dst_weapon.y = player[clientID].weapon_y - player[clientID].y + Playery;
					player[clientID].angle += 10; // 10度ずつ回転

				}
			}

			// 骨の軌道の計算
			if(player[clientID].Chara_info == skeleton) {
				if(player[clientID].judge_weapon != 0) {
	
					if(player[clientID].weapon_direction == 0) {
						if(loop_count % 3 == 0) {
							if(player[clientID].distance_count_bonex < 30) {
								player[clientID].weapon_x++;
								player[clientID].distance_count_bonex++;
							}
							else {
								if(loop_count % 2 == 0) {
									player[clientID].weapon_x++;
									player[clientID].distance_count_bonex++;
								}
							}
						}
						if(player[clientID].distance_count_bonex > 30) {
							if(loop_count % 2 == 0) {
								player[clientID].weapon_y++;
								if(player[clientID].distance_count_bonex > 70)
									player[clientID].weapon_y++;
							}
						}
						else {
							if(loop_count % 4 == 0) {
								player[clientID].weapon_y--;
							}
						}
					}
					else {
						if(loop_count % 3 == 0) {
							player[clientID].weapon_x--;
							player[clientID].distance_count_bonex++;
						}
						if(player[clientID].distance_count_bonex > 30) {
							if(loop_count % 2 == 0) {
								player[clientID].weapon_y++;
								if(player[clientID].distance_count_bonex > 70)
									player[clientID].weapon_y++;
							}
						}
						else {
							if(loop_count % 4 == 0) {
								player[clientID].weapon_y--;
							}
						}
					}

					player[clientID].dst_weapon.x = player[clientID].weapon_x - player[clientID].x + Playerx;
					player[clientID].dst_weapon.y = player[clientID].weapon_y - player[clientID].y + Playery;
					player[clientID].angle += 20; // 10度ずつ回転
				}
			}
		} // 生きている時のプレイヤーの処理の終了

		if(player[clientID].stts == 1) { // 死んでいて何もできない時の処理

			player[clientID].fly = 2; // 落ちている


			if(SDL_PollEvent(&event)) {
				switch(event.type){

				case SDL_KEYDOWN:
					switch (event.key.keysym.sym) {
   	 					case SDLK_ESCAPE:printf("EEEEND\n");
								SendEndCommand();
                       				  		break;
					}
					break;

				 //ジョイパッドボタン操作(押す)
				case SDL_JOYBUTTONDOWN:

					//真ん中の12ボタンを押したとき
					if(event.jbutton.button == 11){
						// 関数内ではジョイスティックの開放ができなかったのでここでしている
						SDL_JoystickClose(joystick); 
						SendEndCommand();
					}
					break;
				}
			}
		} // 死んでいる時の処理終了




/*****************************************************************************************************************
プレイヤーキャラの当たり判定
*****************************************************************************************************************/


// 壁

		// プレイヤーのマスクの決定
		//SDL_Rect player_mask_down = {player[clientID].x + 4, player[clientID].y + player[clientID].dst.h - 5, Playerw - 8, 5};
		player_mask_down.x = player[clientID].x + 4;
		player_mask_down.y = player[clientID].y + player[clientID].dst.h - 5;
		player_mask_down.w = Playerw - 8;
		player_mask_down.h = 5;
	
		x = player[clientID].x / WALL_W;
		y = player[clientID].y / WALL_H;

		// 下の壁との当たり判定
		if(flag_wall_down == 0 && player[clientID].fly != 1) {
			if(mapss[y + 1][x] == 1) {

				Wall_mask.y = 50 * (y + 1);
				Wall_mask.x = 50 * x;
				Wall_mask.w = WALL_W;
				Wall_mask.h = WALL_H;
			
				if(SDL_HasIntersection(&player_mask_down, &Wall_mask)) {
					player[clientID].fly = 2;
					flag_wall_down = 1;
					prev_player_y = player[clientID].y;  // プレイヤーキャラの変化する前のy座標を一時的に保存するための変数
					player[clientID].y = Wall_mask.y - player[clientID].dst.h;
					srcMap.y = srcMap.y - (prev_player_y - player[clientID].y);
	
					// プレイヤーの落下に対する処理
					if(player[clientID].fall_count > 600) {
						player[clientID].hp -= 40;
						player[clientID].fall_count = 0;
					}
					else if(player[clientID].fall_count > 500) {
						player[clientID].hp -= 30;
						player[clientID].fall_count = 0;
					}
	
					if(srcMap.y < 0) {
						dstMap.y -= srcMap.y;
						srcMap.y = 0;
					}
					if(srcMap.y > WALL_H * 49 - 300) {
						srcMap.y--;
						dstMap.y++;
					}
				}
			}
		}

		//SDL_Rect player_mask_left = {player[clientID].x, player[clientID].y + 4, 4, player[clientID].dst.h - 8};
		player_mask_left.x = player[clientID].x;
		player_mask_left.y = player[clientID].y + 4;
		player_mask_left.w = 4;
		player_mask_left.h = player[clientID].dst.h - 8;

		// 左の壁との当たり判定
		if(mapss[y][x] == 1) {
			Wall_mask.y = 50 * y;
			Wall_mask.x = 50 * x;
			Wall_mask.w = WALL_W;
			Wall_mask.h = WALL_H;

			if(SDL_HasIntersection(&player_mask_left, &Wall_mask)) {
				prev_player_x = player[clientID].x; // 変化する前のプレイヤーキャラのx座標を一時的に保存するための変数
				player[clientID].x = Wall_mask.x + WALL_W;
				srcMap.x = srcMap.x - (prev_player_x - player[clientID].x);
			}
		}



		//SDL_Rect player_mask_up = {player[clientID].x + 2, player[clientID].y, Playerw - 4, 5};
		player_mask_up.x = player[clientID].x + 2;
		player_mask_up.y = player[clientID].y;
		player_mask_up.w = Playerw - 4;
		player_mask_up.h = 5;

		// 上の壁との当たり判定
		if(mapss[y][x] == 1) {
			Wall_mask.y = 50 * y;
			Wall_mask.x = 50 * x;
			Wall_mask.w = WALL_W;
			Wall_mask.h = WALL_H;

			if(SDL_HasIntersection(&player_mask_up, &Wall_mask)) {
				player[clientID].fly = 3;
				prev_player_y = player[clientID].y; // 変化する前のプレイヤーキャラのy座標を一時的に保存しておくための変数
				player[clientID].y = Wall_mask.y + WALL_H;
				srcMap.y = srcMap.y - (prev_player_y - player[clientID].y);
				if(srcMap.y < 0) {
					dstMap.y += srcMap.y;
					srcMap.y = 0;
				}
			}
		}









		//SDL_Rect player_mask_right = {player[clientID].x + Playerw - 5, player[clientID].y + 4, 5, player[clientID].dst.h - 8};
		player_mask_right.x = player[clientID].x + Playerw - 5;
		player_mask_right.y = player[clientID].y + 4;
		player_mask_right.w = 5;
		player_mask_right.h = player[clientID].dst.h - 8;

		// 右の壁との当たり判定
		if(flag_wall_right == 0) {
			if(mapss[y][x + 1] == 1) {
				Wall_mask.y = 50 * y;
				Wall_mask.x = 50 * (x + 1);
				Wall_mask.w = WALL_W;
				Wall_mask.h = WALL_H;
	
				if(SDL_HasIntersection(&player_mask_right, &Wall_mask)) {
					flag_wall_right = 1;
					prev_player_x = player[clientID].x; // 変化する前のプレイヤーキャラのx座標を一時的に保存するための変数
					player[clientID].x = Wall_mask.x - Playerw;
					srcMap.x = srcMap.x - (prev_player_x - player[clientID].x);
					if(srcMap.x < 0) {
						dstMap.x -= srcMap.x;
						srcMap.x = 0;
					}
				}
			}
		}


		// 右上の壁との当たり判定
		if(flag_wall_right == 0) {
			if(mapss[y][x + 1] == 1) {
				Wall_mask.y = 50 * y;
				Wall_mask.x = 50 * (x + 1);
				Wall_mask.w = WALL_W;
				Wall_mask.h = WALL_H;

				if(SDL_HasIntersection(&player_mask_up, &Wall_mask)) {
					player[clientID].fly = 3;
					prev_player_y = player[clientID].y; // 変化する前のプレイヤーキャラのy座標を一時的に保存しておくための変数
					player[clientID].y = Wall_mask.y + WALL_H;
					srcMap.y = srcMap.y - (prev_player_y - player[clientID].y);
					if(srcMap.y < 0) {
						dstMap.y += srcMap.y;
						srcMap.y = 0;
					}
				}
			}
		}




		

		// 右下の壁との当たり判定
		if(flag_wall_down == 0 && player[clientID].fly != 1) {
			if(mapss[y + 1][x + 1] == 1) {
	
				Wall_mask.y = 50 * (y + 1);
				Wall_mask.x = 50 * (x + 1);
				Wall_mask.w = WALL_W;
				Wall_mask.h = WALL_H;
				
				if(SDL_HasIntersection(&player_mask_down, &Wall_mask)) {
					flag_wall_down = 1;
					player[clientID].fly = 2;
					prev_player_y = player[clientID].y;  // プレイヤーキャラの変化する前のy座標を一時的に保存するための変数
					player[clientID].y = Wall_mask.y - player[clientID].dst.h;
					srcMap.y = srcMap.y - (prev_player_y - player[clientID].y);
	
					// プレイヤーの落下に対する処理
					if(player[clientID].fall_count > 600) {
						player[clientID].hp -= 40;
						player[clientID].fall_count = 0;
					}
					else if(player[clientID].fall_count > 500) {
						player[clientID].hp -= 30;
						player[clientID].fall_count = 0;
					}
	
					if(srcMap.y < 0) {
						dstMap.y -= srcMap.y;
						srcMap.y = 0;
					}
					if(srcMap.y > WALL_H * 49 - 300) {
						srcMap.y--;
						dstMap.y++;
					}
				}
			}
		}

		

// はしご

		//SDL_Rect player_mask = {player[clientID].x + 5, player[clientID].y, player[clientID].dst.w - 10, player[clientID].dst.h};
		/*player_mask.x = player[clientID].x + 5;
		player_mask.y = player[clientID].y;
		player_mask.w = player[clientID].dst.w - 10;
		player_mask.h = player[clientID].dst.h;*/

		if(mapss[y][x] == 2 && player[clientID].judge_ladder == 1) {
			//SDL_Rect ladder_mask = {x * 50 + 5, y * 50, WALL_W - 10, WALL_H};
			// ハシゴのマスクの設定
			ladder_mask.x = x * 50 + 5;
			ladder_mask.y = y * 50;
			ladder_mask.w = WALL_W - 10;
			ladder_mask.h = WALL_H;

			// プレイヤーのマスクの設定
			player_mask.x = player[clientID].x + player[clientID].dst.w - 15;
			player_mask.y = player[clientID].y;
			player_mask.w = 10;
			player_mask.h = player[clientID].dst.h;

			if(SDL_HasIntersection(&ladder_mask, &player_mask)) {

				player[clientID].fly = 2;
				player[clientID].fall_count = 0;
				player_jump = 0;
			}
			else {
				player[clientID].judge_ladder = 0;
			}
			
				
		}
		/*else if(mapss[y][x + 1] == 2 && player[clientID].judge_ladder == 1) {
			// ハシゴのマスクの設定
			ladder_mask.x = x * 50 + 5;
			ladder_mask.y = y * 50;
			ladder_mask.w = WALL_W - 10;
			ladder_mask.h = WALL_H;
		}*/

		else if(mapss[y + 1][x] == 2 && player[clientID].judge_ladder == 1) {
			// ハシゴのマスクの設定
			ladder_mask.x = x * 50 + 5;
			ladder_mask.y = (y + 1) * 50;
			ladder_mask.w = WALL_W - 10;
			ladder_mask.h = WALL_H;

			// プレイヤーのマスクの設定
			player_mask.x = player[clientID].x + player[clientID].dst.w - 15;
			player_mask.y = player[clientID].y;
			player_mask.w = 10;
			player_mask.h = 20;

			if(SDL_HasIntersection(&ladder_mask, &player_mask)) {

				player[clientID].fly = 2;
				player[clientID].fall_count = 0;
				player_jump = 0;
			}
			else {
				player[clientID].judge_ladder = 0;
			}
			
				
		}

		else {
			player[clientID].judge_ladder = 0;
		}


// 下に抜けることができる床
		
		if(player[clientID].fly != 1 && player[clientID].fall_floor == 0) {
			// 下
			if(mapss[y + 1][x] == 3) {
				Wall_mask.x = x * 50;
				Wall_mask.y = 50 * (y + 1);
				Wall_mask.w = 50;
				Wall_mask.h = 10;

				if(SDL_HasIntersection(&Wall_mask, &player_mask_down)) {
					player[clientID].fly = 2;
					flag_wall_down = 1;
					prev_player_y = player[clientID].y;  // プレイヤーキャラの変化する前のy座標を一時的に保存するための変数
					player[clientID].y = Wall_mask.y - player[clientID].dst.h;
					srcMap.y = srcMap.y - (prev_player_y - player[clientID].y);
					player[clientID].stand_floor = 1;
					flag_wall_down = 1;
	
					// プレイヤーの落下に対する処理
					if(player[clientID].fall_count > 600) {
						player[clientID].hp -= 40;
						player[clientID].fall_count = 0;
					}
					else if(player[clientID].fall_count > 500) {
						player[clientID].hp -= 30;
						player[clientID].fall_count = 0;
					}
	
					if(srcMap.y < 0) {
						dstMap.y -= srcMap.y;
						srcMap.y = 0;
					}
					if(srcMap.y > WALL_H * 49 - 300) {
						srcMap.y--;
						dstMap.y++;
					}
				}
				else {
					if(player[clientID].judge_fall == 1) {
						player[clientID].stand_floor = 0;
					}
				}
			}

			// 下(右)
			if(mapss[y + 1][x + 1] == 3) {
				Wall_mask.y = 50 * (y + 1);
				Wall_mask.x = 50 * (x + 1);
				Wall_mask.w = WALL_W;
				Wall_mask.h = 10;
				
				if(SDL_HasIntersection(&player_mask_down, &Wall_mask)) {
					flag_wall_down = 1;
					player[clientID].fly = 2;
					prev_player_y = player[clientID].y;  // プレイヤーキャラの変化する前のy座標を一時的に保存するための変数
					player[clientID].y = Wall_mask.y - player[clientID].dst.h;
					srcMap.y = srcMap.y - (prev_player_y - player[clientID].y);
					player[clientID].stand_floor = 1;
					flag_wall_down = 1;
	
					// プレイヤーの落下に対する処理
					if(player[clientID].fall_count > 600) {
						player[clientID].hp -= 40;
						player[clientID].fall_count = 0;
					}
					else if(player[clientID].fall_count > 500) {
						player[clientID].hp -= 30;
						player[clientID].fall_count = 0;
					}
	
					if(srcMap.y < 0) {
						dstMap.y -= srcMap.y;
						srcMap.y = 0;
					}
					if(srcMap.y > WALL_H * 49 - 300) {
						srcMap.y--;
						dstMap.y++;
					}
				}
				/*else {
					if(player[clientID].judge_fall == 1) {
						player[clientID].stand_floor = 0;
					}
				}*/
			}

		}
		else {
			player[clientID].stand_floor = 0;
		}

		if(player[clientID].fall_floor == 1) {
			player[clientID].fall_floor_count++;
			if(player[clientID].fall_floor_count > 30) {
				player[clientID].fall_floor = 0;
				player[clientID].fall_floor_count = 0;
			}
		}

// 出口
		if(mapss[y][x] == 7) {
			// 出口のマスク
			exit_mask.x = x * WALL_W + 5;
			exit_mask.y = y * WALL_H + 10;
			exit_mask.w = 40;
			exit_mask.h = 40;

			// プレイヤーのマスク
			player_mask.x = player[clientID].x;
			player_mask.y = player[clientID].y;
			player_mask.w = 20;
			player_mask.h = player[clientID].dst.h;

			if(SDL_HasIntersection(&player_mask, &exit_mask)) {
				player[clientID].exit = 1;
			}
			else {
				player[clientID].exit = 0;
			}
		}
		else {
			player[clientID].exit = 0;
		}



		// 高いところから落ちて,壁や床の上におちたらダメージが入るが,モンスターの上に落ちた場合は,プレイヤーにダメージが入らないようにしている
		if(player[clientID].fly == 2) {
			player[clientID].fall_count = 0;
		}
		

/*********************************************************************************************************************/


/*********************************************************************************************************************/
//プレイヤーが落下中にジャンプできないようにする



		if(player[clientID].fly != 1) {
			if(flag_wall_down == 0) {
				if(player[clientID].judge_ladder == 0) {
					player[clientID].fly = 3;
				}
			}
		}


/**********************************************************************************************************************/


/*********************************************************************************************************************/
//モンスターの動きに対する処理

	for(i = 0; i < Monster_Num; i++) {

		flag_wall_monster = 0;
		flag_wall_monsterr = 0;
		flag_wall_monsterl = 0;
		flag_wall_monsteru = 0;
		flag_wall_monsterd = 0;

		if(monster[i].hp > 0) {

			distance_x = player[clientID].x - monster[i].x;
			distance_y = player[clientID].y - monster[i].y;

			// タゲの設定
			if(slime <= monster[i].Chara_info && monster[i].Chara_info <= bat) {
				if((-400 <= distance_x) && (distance_x <= 400)) {
					monster[i].dst.x = player[clientID].dst.x - distance_x;
					monster[i].flag_byouga_x = 1;		
				}
				else {
					monster[i].flag_byouga_x = 0;
					monster[i].flag_byouga = 0;
				}

				if((-300 <= distance_y) && (distance_y <= 400)) {
					monster[i].dst.y = player[clientID].dst.y - distance_y;
					monster[i].flag_byouga_y = 1;
				}
				else {
					monster[i].flag_byouga_y = 0;
					monster[i].flag_byouga = 0;
				}
	
				if(monster[i].flag_byouga == 0 && monster[i].prev_flag_byouga == 1) {
					monster[i].pattern = 0;
					monster[i].tg=NO_TARGET;
					TargetInfo_command(NO_TARGET,i);
				}

				if(monster[i].flag_byouga_x == 1 && monster[i].flag_byouga_y == 1) {
					monster[i].flag_byouga = 1;
					if(monster[i].tg==NO_TARGET && player[clientID].stts == 0){
						monster[i].tg=clientID;
						if(monster[i].prev_flag_byouga==0){
							if(player[clientID].stts == 0) {
								TargetInfo_command(clientID,i);
							}
						}
					}
				}

				monster[i].prev_flag_byouga=monster[i].flag_byouga;
			}
			else if(dog <= monster[i].Chara_info && monster[i].Chara_info <= golem) {
				if((-500 <= distance_x) && (distance_x <= 500)) {
					monster[i].dst.x = player[clientID].dst.x - distance_x;
					monster[i].flag_byouga_x = 1;		
				}
				else {
					monster[i].flag_byouga_x = 0;
					monster[i].flag_byouga = 0;
				}

				if((-300 <= distance_y) && (distance_y <= 500)) {
					monster[i].dst.y = player[clientID].dst.y - distance_y;
					monster[i].flag_byouga_y = 1;
				}
				else {
					monster[i].flag_byouga_y = 0;
					monster[i].flag_byouga = 0;
				}
	
				if(monster[i].flag_byouga == 0 && monster[i].prev_flag_byouga == 1) {
					monster[i].pattern = 0;
					monster[i].tg=NO_TARGET;
					TargetInfo_command(NO_TARGET,i);
				}

				if(monster[i].flag_byouga_x == 1 && monster[i].flag_byouga_y == 1) {
					monster[i].flag_byouga = 1;
					if(monster[i].tg==NO_TARGET && player[clientID].stts == 0){
						monster[i].tg=clientID;
						if(monster[i].prev_flag_byouga==0){
							if(player[clientID].stts == 0) {
								TargetInfo_command(clientID,i);
							}
						}
					}
				}

				monster[i].prev_flag_byouga=monster[i].flag_byouga;
			}

			// スライム，リザード
			if(monster[i].Chara_info == slime || monster[i].Chara_info == lizard) {
				if(loop_count % 3 == 0 && monster[i].fly != 1) {
					monster[i].y++;
					monster[i].fly = 2;
				}


				// モンスターは常に下だけ当たり判定が入るようにしている
				//SDL_Rect monster_mask_down = {monster[i].x + 4, monster[i].y + monster[i].dst.h - 5, monster[i].dst.w - 8, 5};
				monster_mask_down.x = monster[i].x + 4;
				monster_mask_down.y = monster[i].y + monster[i].dst.h - 5;
				monster_mask_down.w = monster[i].dst.w - 8;
				monster_mask_down.h = 5;
				if(mapss[(monster[i].y / WALL_H) + 1][monster[i].x / WALL_W] == 1) {
	
					Wall_mask.y = 50 * ((monster[i].y / WALL_H) + 1);
					Wall_mask.x = 50 * (monster[i].x / WALL_W);
					Wall_mask.w = WALL_W;
					Wall_mask.h = WALL_H;
				
					if(SDL_HasIntersection(&monster_mask_down, &Wall_mask)) {

						flag_wall_monster = 1;
						monster[i].y = Wall_mask.y - monster[i].dst.h;
						monster[i].fly = 0;				
						
					}
				}
			}

			// コウモリが見えていないときに常にする動き
			else if(monster[i].Chara_info == bat) {
				if(loop_count % 3 == 0 && monster[i].flag_byouga != 1) {
					monster[i].y--;
					monster[i].fly = 2;
				}

				// コウモリは天井に常に張り付いているので，上に対する当たり判定を入れている
				//SDL_Rect monster_mask_up = {monster[i].x + 4, monster[i].y, monster[i].src_attack1.w - 8, 10};
				monster_mask_up.x = monster[i].x + 4;
				monster_mask_up.y = monster[i].y;
				monster_mask_up.w = monster[i].src_attack1.w - 8;
				monster_mask_up.h = 10;

				// 上の壁との当たり判定
				if(flag_wall_monster == 0) {
					if(mapss[monster[i].y / WALL_H][monster[i].x / WALL_W] == 1) {
						Wall_mask.y = 50 * (monster[i].y / WALL_H);
						Wall_mask.x = 50 * (monster[i].x / WALL_W);
						Wall_mask.w = WALL_W;
						Wall_mask.h = WALL_H;

						if(SDL_HasIntersection(&monster_mask_up, &Wall_mask)) {

							flag_wall_monster = 1;
							monster[i].y = Wall_mask.y + WALL_H;
							monster[i].fly = 2;

						}
					}
				}

				// 右上の壁との当たり判定
				if(flag_wall_monster == 0) {
					if(mapss[monster[i].y / WALL_H][(monster[i].x / WALL_W) + 1] == 1) {
						Wall_mask.y = 50 * (monster[i].y / WALL_H);
						Wall_mask.x = 50 * ((monster[i].x / WALL_W) + 1);
						Wall_mask.w = WALL_W;
						Wall_mask.h = WALL_H;

						if(SDL_HasIntersection(&monster_mask_up, &Wall_mask)) {

							flag_wall_monster = 1;
							monster[i].y = Wall_mask.y + WALL_H;
							monster[i].fly = 2;

	
						}
					}
				}
			}

			else if(monster[i].Chara_info == dog) { // 犬
				if(loop_count % 3 == 0 && monster[i].fly != 1) {
					monster[i].y++;
					monster[i].fly = 2;
				}
				// モンスターは常に下だけ当たり判定が入るようにしている
				//SDL_Rect monster_mask_down = {monster[i].x + 5, monster[i].y + monster[i].dst.h - 5, monster[i].dst.w - 5, 5};
				monster_mask_down.x = monster[i].x + 5;
				monster_mask_down.y = monster[i].y + monster[i].dst.h - 5;
				monster_mask_down.w = monster[i].dst.w - 5;
				monster_mask_down.h = 5;
				if(mapss[(monster[i].y / WALL_H) + 2][monster[i].x / WALL_W] == 1) {
	
					Wall_mask.y = 50 * ((monster[i].y / WALL_H) + 2);
					Wall_mask.x = 50 * (monster[i].x / WALL_W);
					Wall_mask.w = WALL_W;
					Wall_mask.h = WALL_H;
				
					if(SDL_HasIntersection(&monster_mask_down, &Wall_mask)) {

						flag_wall_monsteru = 1;
						monster[i].y = Wall_mask.y - monster[i].dst.h;
						monster[i].fly = 0;				
						
					}
				}
				if(flag_wall_monsteru == 0) {
					// 下(右)
					if(mapss[(monster[i].y / WALL_H) + 2][(monster[i].x / WALL_W) + 1] == 1) {
	
						Wall_mask.y = 50 * ((monster[i].y / WALL_H) + 2);
						Wall_mask.x = 50 * ((monster[i].x / WALL_W) + 1);
						Wall_mask.w = WALL_W;
						Wall_mask.h = WALL_H;
				
						if(SDL_HasIntersection(&monster_mask_down, &Wall_mask)) {

							flag_wall_monsteru = 1;
							monster[i].y = Wall_mask.y - monster[i].dst.h;
							monster[i].fly = 0;				
						
						}
					}
				}
			}
			else if(monster[i].Chara_info == golem) { //ゴーレム
				if(loop_count % 3 == 0 && monster[i].fly != 1 && monster[i].pattern != 3) {
					monster[i].y++;
					monster[i].fly = 2;
				}
				// モンスターは常に下だけ当たり判定が入るようにしている
				//SDL_Rect monster_mask_down = {monster[i].x + 5, monster[i].y + monster[i].dst.h - 5, monster[i].dst.w - 5, 5};
				monster_mask_down.x = monster[i].x + 5;
				monster_mask_down.y = monster[i].y + monster[i].dst.h - 5;
				monster_mask_down.w = monster[i].dst.w - 5;
				monster_mask_down.h = 5;
				if(mapss[(monster[i].y / WALL_H) + 2][monster[i].x / WALL_W] == 1) {
	
					Wall_mask.y = 50 * ((monster[i].y / WALL_H) + 2);
					Wall_mask.x = 50 * (monster[i].x / WALL_W);
					Wall_mask.w = WALL_W;
					Wall_mask.h = WALL_H;
				
					if(SDL_HasIntersection(&monster_mask_down, &Wall_mask)) {

						flag_wall_monsteru = 1;
						monster[i].y = Wall_mask.y - monster[i].dst.h;
						monster[i].fly = 0;				
						
					}
				}
				if(flag_wall_monsteru == 0) {
					// 下(右)
					if(mapss[(monster[i].y / WALL_H) + 2][(monster[i].x / WALL_W) + 1] == 1) {
	
						Wall_mask.y = 50 * ((monster[i].y / WALL_H) + 2);
						Wall_mask.x = 50 * ((monster[i].x / WALL_W) + 1);
						Wall_mask.w = WALL_W;
						Wall_mask.h = WALL_H;
				
						if(SDL_HasIntersection(&monster_mask_down, &Wall_mask)) {

							flag_wall_monsteru = 1;
							monster[i].y = Wall_mask.y - monster[i].dst.h;
							monster[i].fly = 0;				
						
						}
					}
				}
			}


/*************************************************************************************************************************/
// 見える範囲のみのモンスターの行動

			/*  パターン 1 判断 */
			if((monster[i].flag_byouga == 1) && (monster[i].tg == clientID) && (monster[i].pattern == 0)) {
				if(slime <= monster[i].Chara_info && monster[i].Chara_info <= lizard) { // スライム,リザード
					if(flag_wall_down == 1) {
						if((mapss[(player[clientID].y / WALL_H) + 1][monster[i].x / WALL_W] == 1) || (mapss[(player[clientID].y / WALL_H) + 1][monster[i].x / WALL_W] == 3)) {
							if(monster[i].y > player[clientID].y + player[clientID].dst.h + WALL_H) {
								if(((monster[i].direction == 0) && (distance_x < 0)) || ((monster[i].direction == 1) && (distance_x > 0))) {
									// 一度初期化しておく
									monster[i].dis_x = 0; // 目的地
									monster[i].prev_playerx = player[clientID].x / WALL_W;
									monster[i].prev_playery = (player[clientID].y / WALL_H) + 1;
									monster[i].prev_monsterx = monster[i].x / WALL_W;
									monster[i].prev_monstery = monster[i].y / WALL_H;
									monster[i].hit_wall_r = 0;
									monster[i].hit_wall_l = 0;
									monster[i].judge_hit_wall = -1;
									monster[i].judge_pattern1 = 0;
									monster[i].pattern = 1;
	
									for(j = 0; ; j++) { // ほぼ無限ループ(右)
										if(mapss[monster[i].prev_monstery][monster[i].prev_monsterx + j] != 1) {
											monster[i].hit_wall_r++;
										}
										if(mapss[monster[i].prev_monstery][monster[i].prev_monsterx + j] == 1) {	
											break;
										}
									}
	
									for(j = 0; ; j++) { // ほぼ無限ループ(左)
										if(mapss[monster[i].prev_monstery][monster[i].prev_monsterx - j] != 1) {
											monster[i].hit_wall_l++;
										}
										if(mapss[monster[i].prev_monstery][monster[i].prev_monsterx - j] == 1) {	
											break;
										}
									}

									if(monster[i].hit_wall_r > monster[i].hit_wall_l) {
										monster[i].judge_hit_wall = 0;
									}
									else {
										monster[i].judge_hit_wall = 1;
									}
	
									if(monster[i].judge_hit_wall == 0) {
										for(j = 0; j < monster[i].hit_wall_r; j++) {
											if(mapss[monster[i].prev_playery][monster[i].prev_monsterx + j] != 1) {
												monster[i].dis_x = (monster[i].prev_monsterx + j) * WALL_W + WALL_W / 2;
												monster[i].judge_pattern1 = 1;
												break;
											}
										}
									}
									else {
										for(j = 0; j < monster[i].hit_wall_l; j++) {
											if(mapss[monster[i].prev_playery][monster	[i].prev_monsterx - j] != 1) {
												monster[i].dis_x = (monster[i].prev_monsterx - j) * WALL_W - 10;
												monster[i].judge_pattern1 = 1;
												break;
											}
										}
									}
									if(monster[i].judge_pattern1 == 0) {
										if(monster[i].judge_hit_wall == 0) {
											for(j = 0; j < monster[i].hit_wall_l; j++) {
												if(mapss[monster[i].prev_playery][monster[i].prev_monsterx - j] != 1) {
													monster[i].dis_x = (monster[i].prev_monsterx - j) * WALL_W - 10;
													monster[i].judge_hit_wall = 1;
													monster[i].judge_pattern1 = 1;
													break;
												}
											}
										}
										else {
											for(j = 0; j < monster[i].hit_wall_r; j++) {
												if(mapss[monster[i].prev_playery][monster[i].prev_monsterx + j] != 1) {
													monster[i].dis_x = (monster[i].prev_monsterx + j) * WALL_W + WALL_W / 2;
													monster[i].judge_hit_wall = 0;
													monster[i].judge_pattern1 = 1;
													break;
												}
											}
										}
									}
									if(monster[i].judge_pattern1 == 0) {
										monster[i].pattern = 0;
									}
								}
							}
						}
					}
				}
				else if(monster[i].Chara_info == dog || monster[i].Chara_info == golem) { // 犬の場合はプレイヤーの下に入ってしまった場合を想定
					if(flag_wall_down == 1) {
						if((mapss[(monster[i].y / WALL_H) + 2][monster[i].x / WALL_W] == 1) || (mapss[(monster[i].y / WALL_H) + 2][monster[i].x / WALL_W + 1] == 1)) {
							if(-80 <= distance_x && distance_x <= 80) {
								if(monster[i].y > player[clientID].y + player[clientID].dst.h + WALL_H) {
									if(((monster[i].direction == 0) && (distance_x < 0)) || ((monster[i].direction == 1) && (distance_x > 0))) {
										// 一度初期化しておく
										monster[i].dis_x = 0; // 目的地
										monster[i].prev_playerx = player[clientID].x / WALL_W;
										monster[i].prev_playery = (player[clientID].y / WALL_H) + 1;
										monster[i].prev_monsterx = monster[i].x / WALL_W;
										monster[i].prev_monstery = monster[i].y / WALL_H;
										monster[i].hit_wall_r = 0;
										monster[i].hit_wall_l = 0;
										monster[i].judge_hit_wall = -1;
										monster[i].judge_pattern1 = 0;
										monster[i].pattern = 1;
	
										for(j = 0; ; j++) { // ほぼ無限ループ(右)
											if(mapss[monster[i].prev_monstery][monster[i].prev_monsterx + j] != 1) {
												monster[i].hit_wall_r++;
											}
											if(mapss[monster[i].prev_monstery][monster[i].prev_monsterx + j] == 1) {	
												break;
											}
										}

										for(j = 0; ; j++) { // ほぼ無限ループ(左)
											if(mapss[monster[i].prev_monstery][monster[i].prev_monsterx - j] != 1) {
												monster[i].hit_wall_l++;
											}
											if(mapss[monster[i].prev_monstery][monster[i].prev_monsterx - j] == 1) {	
												break;
											}
										}

										if(monster[i].hit_wall_r > monster[i].hit_wall_l) {
											monster[i].judge_hit_wall = 0;
										}
										else {
											monster[i].judge_hit_wall = 1;
										}
	
										if(monster[i].judge_hit_wall == 0) {
											for(j = 0; j < monster[i].hit_wall_r; j++) {
												if(mapss[monster[i].prev_playery][monster[i].prev_monsterx + j] != 1) {
													monster[i].dis_x = (monster[i].prev_monsterx + j) * WALL_W + WALL_W / 2;
													monster[i].judge_pattern1 = 1;
													break;
												}
											}
										}
										else {
											for(j = 0; j < monster[i].hit_wall_l; j++) {
												if(mapss[monster[i].prev_playery][monster	[i].prev_monsterx - j] != 1) {
													monster[i].dis_x = (monster[i].prev_monsterx - j) * WALL_W - WALL_W / 2;
													monster[i].judge_pattern1 = 1;
													break;
												}
											}
										}
										if(monster[i].judge_pattern1 == 0) {
											if(monster[i].judge_hit_wall == 0) {
												for(j = 0; j < monster[i].hit_wall_l; j++) {
													if(mapss[monster[i].prev_playery][monster[i].prev_monsterx - j] != 1) {
														monster[i].dis_x = (monster[i].prev_monsterx - j) * WALL_W - WALL_W / 2;
														monster[i].judge_hit_wall = 1;
														monster[i].judge_pattern1 = 1;
														break;
													}
												}
											}
											else {
												for(j = 0; j < monster[i].hit_wall_r; j++) {
													if(mapss[monster[i].prev_playery][monster[i].prev_monsterx + j] != 1) {
														monster[i].dis_x = (monster[i].prev_monsterx + j) * WALL_W + WALL_W / 2;
														monster[i].judge_hit_wall = 0;
														monster[i].judge_pattern1 = 1;
															break;
													}
												}
											}
										}
										if(monster[i].judge_pattern1 == 0) {
											monster[i].pattern = 0;
										}
									}
								}
							}
						}
					}
				}
			}

			/* パターン 2 判断 */
			if((monster[i].flag_byouga == 1) && (monster[i].tg == clientID) && (monster[i].pattern == 0)) {
				if(slime <= monster[i].Chara_info && monster[i].Chara_info <= lizard) { // スライム,リザード
					if(flag_wall_down == 1) {
						if(mapss[(monster[i].y / WALL_H) + 1][monster[i].x / WALL_W] == 1) {
							if(player[clientID].y > monster[i].y + monster[i].dst.h + WALL_H) {
								if(((monster[i].direction == 0) && (distance_x < 0)) || ((monster[i].direction == 1) && (distance_x > 0))) {
									monster[i].dis_x = 0;
									monster[i].prev_monsterx = monster[i].x / WALL_W;
									monster[i].prev_monstery = (monster[i].y / WALL_H) + 1;
									monster[i].prev_playerx = monster[i].x / WALL_W;
									monster[i].prev_playery = monster[i].y / WALL_H;
									monster[i].hole_l = 0;
									monster[i].hole_r = 0;
									monster[i].judge_pattern2 = 0;
									monster[i].judge_hit_wall = -1;
									monster[i].pattern = 2;

									for(j = 0; ; j++) { // ほぼ無限ループ(右)
										if(mapss[monster[i].prev_monstery][monster[i].prev_monsterx + j] == 1) {
											monster[i].hole_r++;
										}
										else {
											if(mapss[monster[i].prev_monstery - 1][monster[i].prev_monsterx + j - 1] == 1) {
												monster[i].hole_r == 0;
												break;
											}
											else {
												break;
											}
										}
									}
									for(j = 0; ; j++) { // ほぼ無限ループ(左)
										if(mapss[monster[i].prev_monstery][monster[i].prev_monsterx - j] == 1) {
											monster[i].hole_l++;
										}
										else {
											if(mapss[monster[i].prev_monstery - 1][monster[i].prev_monsterx + j + 1] == 1) {
												monster[i].hole_l = 0;
												break;
											}
											else {
												break;
											}
										}
									}
									if(monster[i].hole_l == 0 && monster[i].hole_r == 0) {
										monster[i].pattern = 0;
									}

									if(monster[i].pattern == 2) {
										if(monster[i].hole_l < monster[i].hole_r) {
											monster[i].judge_hit_wall = 1;
										}
										else /*if(monster[i].hole_l > monster[i].hole_r)*/ {
											monster[i].judge_hit_wall = 0;
										}
	
										if(monster[i].judge_hit_wall == 1) {
											monster[i].judge_pattern2 = 1;
											monster[i].dis_x = (monster[i].prev_monsterx - monster[i].hole_l) * WALL_W;
										}
										else if(monster[i].judge_hit_wall == 0) {
											monster[i].judge_pattern2 = 1;
											monster[i].dis_x = (monster[i].prev_monsterx + monster[i].hole_r) * WALL_W + 20;
										}

										if(monster[i].judge_pattern2 = 0) {
											monster[i].pattern = 0;
										}
									}
								}
							}
						}
					}
				}
				else if(monster[i].Chara_info == dog || monster[i].Chara_info == golem) { // 犬
					if(flag_wall_down == 1) {
						if((mapss[(monster[i].y / WALL_H) + 2][monster[i].x / WALL_W] == 1) || (mapss[(monster[i].y / WALL_H) + 2][monster[i].x / WALL_W + 1] == 1)) {
							if(player[clientID].y > monster[i].y + monster[i].dst.h + WALL_H) {
								if(((monster[i].direction == 0) && (distance_x < 0)) || ((monster[i].direction == 1) && (distance_x > 0))) {
									monster[i].dis_x = 0;
									monster[i].prev_monsterx = monster[i].x / WALL_W;
									monster[i].prev_monstery = (monster[i].y / WALL_H) + 2;
									monster[i].prev_playerx = monster[i].x / WALL_W;
									monster[i].prev_playery = monster[i].y / WALL_H;
									monster[i].hole_l = 0;
									monster[i].hole_r = 0;
									monster[i].judge_pattern2 = 0;
									monster[i].judge_hit_wall = -1;
									monster[i].pattern = 2;

									for(j = 0; ; j++) { // ほぼ無限ループ(右)
										if(mapss[monster[i].prev_monstery][monster[i].prev_monsterx + j] == 1) {
											monster[i].hole_r++;
										}
										else {
											if(mapss[monster[i].prev_monstery - 1][monster[i].prev_monsterx + j - 1] == 1) {
												monster[i].hole_r == 0;
												break;
											}
											else {
												break;
											}
										}
									}
									for(j = 0; ; j++) { // ほぼ無限ループ(左)
										if(mapss[monster[i].prev_monstery][monster[i].prev_monsterx - j] == 1) {
											monster[i].hole_l++;
										}
										else {
											if(mapss[monster[i].prev_monstery - 1][monster[i].prev_monsterx + j + 1] == 1) {
												monster[i].hole_l = 0;
												break;
											}
											else {
												break;
											}
										}
									}
									if(monster[i].hole_l == 0 && monster[i].hole_r == 0) {
										monster[i].pattern = 0;
									}

									if(monster[i].pattern == 2) {
										if(monster[i].hole_l < monster[i].hole_r) {
											monster[i].judge_hit_wall = 1;
										}
										else /*if(monster[i].hole_l > monster[i].hole_r)*/ {
											monster[i].judge_hit_wall = 0;
										}
	
										if(monster[i].judge_hit_wall == 1) {
											monster[i].judge_pattern2 = 1;
											monster[i].dis_x = (monster[i].prev_monsterx - monster[i].hole_l) * WALL_W - 40;
										}
										else if(monster[i].judge_hit_wall == 0) {
											monster[i].judge_pattern2 = 1;
											monster[i].dis_x = (monster[i].prev_monsterx + monster[i].hole_r) * WALL_W + WALL_W;
										}

										if(monster[i].judge_pattern2 = 0) {
											monster[i].pattern = 0;
										}
									}
								}
							}
						}
					}
				}
			}


			/* パターン 3 判断 */
			if((monster[i].flag_byouga == 1) && (monster[i].tg == clientID) && (0 <= monster[i].pattern && monster[i].pattern <= 2)/* && (monster[i].pattern != 4) && (monster[i].pattern != 5)*/) {
				if(monster[i].Chara_info == dog) {
					if(monster[i].attack1_num >= 5) {
						monster[i].pattern = 3;
						monster[i].pattern3_count++;

						monster[i].dis_x = 0;

						if(monster[i].x > (25 * WALL_W) / 2) {
							monster[i].pattern3_direction = 1;
							monster[i].dis_x = 80;
							monster[i].prev_monstery = monster[i].y;
						}
						else {
							monster[i].pattern3_direction = 0;
							monster[i].dis_x = 23 * WALL_W;
							monster[i].prev_monstery = monster[i].y;
						}

						if(monster[i].dis_x == 0) {
							monster[i].pattern = 0;
						}
					}
				}

				else if(monster[i].Chara_info == golem) { // 体力が 1/4 以下になると
					if(monster[i].pattern3_excute == 0) {
						if(monster[i].hp <= (monster[i].max_hp / 4)) {
							monster[i].dis_x = 0;
							monster[i].dis_y = 0;

							// 岩になるから
							monster[i].rock[3].hp = 100;
							monster[i].rock[3].x = monster[i].x;
							monster[i].rock[3].y = monster[i].y;
							monster[i].rock[3].dst.h = 60;
							monster[i].rock[3].dst.w = 60;

							monster[i].angle = 0;

							monster[i].pattern3_excute = 1;
							monster[i].excute_time = 0;
							monster[i].pattern = 3;
						}
					}
				}
			}

			/* パターン 4 判断 */
			if((monster[i].flag_byouga == 1) && (monster[i].tg == clientID) && (0 <= monster[i].pattern && monster[i].pattern <= 3)) {
				if(monster[i].Chara_info == dog) {
					if(monster[i].hp <= monster[i].max_hp / 4) { // hp が 1/4 以下になると条件を満たす
						if(monster[i].pattern4_excute == 0) {
							monster[i].pattern = 4;
						}
						monster[i].pattern3_count++;
						monster[i].pattern4_excute = 1;

						monster[i].dis_x = 0;
						monster[i].dis_x = (WALL_W + 24 * WALL_W) / 2;

						if(monster[i].x > ((WALL_W + 24 * WALL_W) / 2)) {
							monster[i].pattern4_direction = 1;
						}
						else {
							monster[i].pattern4_direction = 0;
						}

						if(monster[i].dis_x == 0) {
							monster[i].pattern = 0;
						}
					}
				}
			}

			/* パターン 5 判断 */
			if((monster[i].flag_byouga == 1) && (monster[i].tg == clientID) && (0 <= monster[i].pattern && monster[i].pattern <= 3)) {
				if(monster[i].Chara_info == dog) {
					if(monster[i].hp <= monster[i].max_hp / 5) { // hp が 1/8 以下になると条件を満たす
						if(monster[i].pattern5_excute == 0) {
							monster[i].pattern = 5;
							monster[i].pattern5_excute = 1;
							for(j = 12; j < 100; j++) {
								monster[i].fire[j].dst.w = 10;
								monster[i].fire[j].dst.h = 10;
							}
						}
					}
				}
			}

			if(monster[i].Chara_info == dog) {
				if(monster[i].pattern4_excute == 1) {
					monster[i].pattern4_interval++;
					if(monster[i].pattern4_interval > 13000) {
						monster[i].pattern4_interval = 0;
						monster[i].pattern4_excute = 0;
					}
				}
				if(monster[i].pattern5_excute == 1) {
					monster[i].pattern5_interval++;
					if(monster[i].pattern4_interval > 8000) {
						monster[i].pattern5_interval = 0;
						monster[i].pattern5_excute = 0;
					}
				}
			}





			/* パターン 0 (通常) */
			if(monster[i].flag_byouga == 1 && monster[i].tg == clientID) {
				// モンスターの動き方
				if(monster[i].pattern == 0) {
					if(loop_count % 20 == 0) {
						if(monster[i].attack1 == 0 || monster[i].attack1 == 2) { // 攻撃している時以外は動くように設定している

							// 先読みのジャンプをするための処理(犬)
							if(monster[i].Chara_info == dog || monster[i].Chara_info == golem) {
								if(flag_wall_down== 1) {
									if(monster[i].y > player[clientID].y + player[clientID].dst.h + WALL_H) {
										if(monster[i].direction == 0) { // 右
											if(0 <= distance_x && distance_x <= 200) {
												if(!((mapss[(monster[i].y / WALL_H) - 1][(monster[i].x / WALL_W)] == 1) || (mapss[(monster[i].y / WALL_H) - 1][(monster[i].x / WALL_W)] == 1))) {
													if(!((mapss[(monster[i].y / WALL_H) - 1][(monster[i].x / WALL_W) + 1] == 1) || (mapss[(monster[i].y / WALL_H) - 1][(monster[i].x / WALL_W) + 1] == 1))) {
														if(mapss[(monster[i].y / WALL_H) - 1][(monster[i].x / WALL_W) + 3] == 1) {
															if(monster[i].fly == 0) {
																monster[i].fly = 1;
															}
														}
														else if(mapss[(monster[i].y / WALL_H) - 2][(monster[i].x / WALL_W) + 3] == 1) {
															if(monster[i].fly == 0) {
																monster[i].fly = 1;
															}
														}
													}
												}
											}
										}
										else { // 左
											if(-200 <= distance_x && distance_x <= 0) {
												if(!((mapss[(monster[i].y / WALL_H) - 1][(monster[i].x / WALL_W)] == 1) || (mapss[(monster[i].y / WALL_H) - 1][(monster[i].x / WALL_W)] == 1))) {
													if(!((mapss[(monster[i].y / WALL_H) - 1][(monster[i].x / WALL_W) + 1] == 1) || (mapss[(monster[i].y / WALL_H) - 1][(monster[i].x / WALL_W) + 1] == 1))) {
														if(mapss[(monster[i].y / WALL_H) - 1][(monster[i].x / WALL_W) - 2] == 1) {
															if(monster[i].fly == 0) {
																monster[i].fly = 1;
															}
														}
														else if(mapss[(monster[i].y / WALL_H) - 2][(monster[i].x / WALL_W) - 2] == 1) {
															if(monster[i].fly == 0) {
																monster[i].fly = 1;
															}
														}
													}
												}
											}
										}
									}
								}
							}




							if(player[clientID].x < monster[i].x) {
								if(monster[i].Chara_info == slime) { // スライム(左)
									monster[i].direction = 1;
									monster[i].x--;
									monster[i].dst.x--;
								}
								else if(monster[i].Chara_info == lizard) { // リザード(左)
									monster[i].direction = 1;
									monster[i].x -= 2;
									monster[i].dst.x -= 2;
								}
								else if(monster[i].Chara_info == dog) { // 犬(左)
									if(monster[i].attack2 != 1) {
										monster[i].direction = 1;
										monster[i].x -= 3;
										monster[i].dst.x -= 3;
									}
								}
								else if(monster[i].Chara_info == golem) { // ゴーレム(左)
									if(monster[i].attack2 != 1 && monster[i].attack1 == 0) {
										monster[i].direction = 1;
										monster[i].x -= 2;
										monster[i].dst.x -= 2;
									}
								}
							}
							else {
								if(monster[i].Chara_info == slime) { // スライム(右)
									monster[i].direction = 0;
									monster[i].x++;
									monster[i].dst.x++;
								}
								else if(monster[i].Chara_info == lizard) { // リザード(右)
									monster[i].direction = 0;
									monster[i].x += 2;
									monster[i].dst.x += 2;
								}
								else if(monster[i].Chara_info == dog) { // 犬(右)
									if(monster[i].attack2 != 1) {
										monster[i].direction = 0;
										monster[i].x += 3;
										monster[i].dst.x += 3;
									}
								}
								else if(monster[i].Chara_info == golem) { // ゴーレム(右)
									if(monster[i].attack2 != 1 && monster[i].attack1 == 0) {
										monster[i].direction = 0;
										monster[i].x += 2;
										monster[i].dst.x += 2;
									}
								}
							}
						}
					
				

						if(monster[i].Chara_info == 7 && monster[i].attack_one == 0) { // コウモリだけは地面の上を歩くわけではないので，特別に
							monster[i].attack1 = 1;
							if(player[clientID].x < monster[i].x) { // x軸に対して
								monster[i].direction = 1;
								monster[i].x--;
								monster[i].dst.x--;
							}
							else {
								monster[i].direction = 0;
								monster[i].x++;
								monster[i].dst.x++;
							}

							if((player[clientID].y + 20) < monster[i].y) { // y軸に対して
								monster[i].y--;
								monster[i].dst.y--;
							}
							else {
								monster[i].y++;
								monster[i].dst.y++;
							}

							// 地面との当たり判定
							//SDL_Rect monster_mask_down = {monster[i].x + 4, monster[i].y + monster[i].dst.h - 5, monster[i].dst.w - 8, 5};
							monster_mask_down.x = monster[i].x + 4;
							monster_mask_down.y = monster[i].y + monster[i].dst.h - 5;
							monster_mask_down.w = monster[i].dst.w - 8;
							monster_mask_down.h = 5;

							if(mapss[(monster[i].y / WALL_H) + 1][monster[i].x / WALL_W] == 1) {
		
								Wall_mask.y = 50 * ((monster[i].y / WALL_H) + 1);
								Wall_mask.x = 50 * (monster[i].x / WALL_W);
								Wall_mask.w = WALL_W;
								Wall_mask.h = WALL_H;
				
								if(SDL_HasIntersection(&monster_mask_down, &Wall_mask)) {
	
									flag_wall_monster = 1;
									monster[i].y = Wall_mask.y - monster[i].dst.h;
									monster[i].fly = 0;				
							
								}
							}
						}


						// コウモリとプレイヤーが接触した際の行動
						else if(monster[i].Chara_info == 7 && monster[i].attack_one == 1) {

							if(monster[i].parts == 1) {
								monster[i].x -= 2;
								monster[i].dst.x -= 2;
								monster[i].y--;
								monster[i].dst.y -= 2;
								monster[i].leave_x += 2;
								monster[i].leave_y += 2;
								if(monster[i].leave_x > 50) {
									if(monster[i].leave_y > 50) {
										monster[i].parts = 0;
										monster[i].attack_one = 0;
										monster[i].leave_x = 0;
										monster[i].leave_y = 0;
									}
								}
							}
							else if(monster[i].parts == 2) {
								monster[i].x += 2;
								monster[i].dst.x += 2;
								monster[i].y -= 2;
								monster[i].dst.y -= 2;
								monster[i].leave_x += 2;
								monster[i].leave_y += 2;
								if(monster[i].leave_x > 50) {
									if(monster[i].leave_y > 50) {
										monster[i].parts = 0;
										monster[i].attack_one = 0;
										monster[i].leave_x = 0;
										monster[i].leave_y = 0;
									}
								}
							}
						}
					}
				} /* パターン 0 終了 */

				/* パターン 1 */
				else if(monster[i].pattern == 1) {
					if(loop_count % 20 == 0) {
						if(monster[i].attack1 == 0 || monster[i].attack1 == 2) { // 攻撃している時以外は動くように設定している
							if(monster[i].judge_hit_wall == 0) {
								if(monster[i].dis_x <= monster[i].x) {
									if(monster[i].fly != 1) {
										monster[i].fly = 1;
										monster[i].pattern = 0;
									}
								}
							}
							else {
								if(monster[i].dis_x >= monster[i].x) {
									if(monster[i].fly != 1) {
										monster[i].fly = 1;
										monster[i].pattern = 0;
									}
								}
							}

							if(monster[i].dis_x < monster[i].x) {
								if(monster[i].Chara_info == slime) { // スライム(左)
									monster[i].direction = 1;
									monster[i].x--;
									monster[i].dst.x--;
								}
								else if(monster[i].Chara_info == lizard) { // リザード(左)
									monster[i].direction = 1;
									monster[i].x -= 2;
									monster[i].dst.x -= 2;
								}
								else if(monster[i].Chara_info == dog) { // 犬(左)
									if(monster[i].attack2 != 1) {
										monster[i].direction = 1;
										monster[i].x -= 3;
										monster[i].dst.x -= 3;
									}
								}
								else if(monster[i].Chara_info == golem) { // ゴーレム(左)
									if(monster[i].attack2 != 1 && monster[i].attack1 == 0) {
										monster[i].direction = 1;
										monster[i].x -= 2;
										monster[i].dst.x -= 2;
									}
								}
							}
							else {
								if(monster[i].Chara_info == slime) { // スライム(右)
									monster[i].direction = 0;
									monster[i].x++;
									monster[i].dst.x++;
								}
								else if(monster[i].Chara_info == lizard) { // リザード(右)
									monster[i].direction = 0;
									monster[i].x += 2;
									monster[i].dst.x += 2;
								}
								else if(monster[i].Chara_info == dog) { // 犬(右)
									if(monster[i].attack2 != 1) {
										monster[i].direction = 0;
										monster[i].x += 3;
										monster[i].dst.x += 3;
									}
								}
								else if(monster[i].Chara_info == golem) { // ゴーレム(右)
									if(monster[i].attack2 != 1 && monster[i].attack1 == 0) {
										monster[i].direction = 0;
										monster[i].x += 2;
										monster[i].dst.x += 2;
									}
								}
							}
						}
					}
				} /* パターン 1 終了 */

				/* パターン 2 */
				else if(monster[i].pattern == 2) {
					if(loop_count % 20 == 0) {
						if(monster[i].attack1 == 0 || monster[i].attack1 == 2) { // 攻撃している時以外は動くように設定している
							if(monster[i].judge_hit_wall == 0) {
								if(monster[i].x >= monster[i].dis_x) {
									monster[i].pattern = 0;
								}
							}
							else {
								if(monster[i].x <= monster[i].dis_x) {
									monster[i].pattern = 0;
								}
							}

							if(monster[i].dis_x < monster[i].x) {
								if(monster[i].Chara_info == slime) { // スライム(左)
									monster[i].direction = 1;
									monster[i].x--;
									monster[i].dst.x--;
								}
								else if(monster[i].Chara_info == lizard) { // リザード(左)
									monster[i].direction = 1;
									monster[i].x -= 2;
									monster[i].dst.x -= 2;
								}
								else if(monster[i].Chara_info == dog) { // 犬(左)
									if(monster[i].attack2 != 1) {
										monster[i].direction = 1;
										monster[i].x -= 3;
										monster[i].dst.x -= 3;
									}
								}
								else if(monster[i].Chara_info == golem) { // ゴーレム(左)
									if(monster[i].attack2 != 1 && monster[i].attack1 == 0) {
										monster[i].direction = 1;
										monster[i].x -= 2;
										monster[i].dst.x -= 2;
									}
								}
							}
							else {
								if(monster[i].Chara_info == slime) { // スライム(右)
									monster[i].direction = 0;
									monster[i].x++;
									monster[i].dst.x++;
								}
								else if(monster[i].Chara_info == lizard) { // リザード(右)
									monster[i].direction = 0;
									monster[i].x += 2;
									monster[i].dst.x += 2;
								}
								else if(monster[i].Chara_info == dog) { // 犬(右)
									if(monster[i].attack2 != 1) {
										monster[i].direction = 0;
										monster[i].x += 3;
										monster[i].dst.x += 3;
									}
								}
								else if(monster[i].Chara_info == golem) { // ゴーレム(右)
									if(monster[i].attack2 != 1 && monster[i].attack1 == 0) {
										monster[i].direction = 0;
										monster[i].x += 2;
										monster[i].dst.x += 2;
									}
								}
							}
						}
					}
				} /* パターン 2 終了 */

				/* パターン 3 */
				else if(monster[i].pattern == 3) {
					if(monster[i].Chara_info == dog) {
						if(loop_count % 20 == 0) {
							if(monster[i].attack1 == 0 || monster[i].attack1 == 2) { // 攻撃している時以外は動くように設定している
								if(monster[i].pattern3_direction == 0) {
									if(monster[i].x > monster[i].dis_x) {
										monster[i].direction = 1;
										monster[i].pattern3_attack = 1;
										monster[i].attack1 = 1;
										monster[i].attack1_num = 0;
									}
								}
								else {
									if(monster[i].x < monster[i].dis_x) {
										monster[i].direction = 0;
										monster[i].pattern3_attack = 1;
										monster[i].attack1 = 1;
										monster[i].attack1_num = 0;
									}
								}

								if(monster[i].pattern3_attack == 0) {
									if(monster[i].dis_x < monster[i].x) {
										if(monster[i].attack2 != 1) {
											monster[i].direction = 1;
											monster[i].x -= 6;
											monster[i].dst.x -= 6;
										}
									}
									else {
										if(monster[i].attack2 != 1) {
											monster[i].direction = 0;
											monster[i].x += 6;
											monster[i].dst.x += 6;
										}
									}
								}
							}
						}
					}
					else if(monster[i].Chara_info == golem) {
						monster[i].excute_time++;
						monster[i].angle++;
						if(monster[i].excute_time < 1000) {
							if(monster[i].y > player[clientID].y) {
								monster[i].dis_y = player[clientID].y - 10;
							}
							else {
								monster[i].dis_x = player[clientID].y + 10;
							}

							if(monster[i].x > player[clientID].x) {
								monster[i].pattern3_direction = 1;
								monster[i].dis_x = player[clientID].x + 10;
							}
							else {
								monster[i].pattern3_direction = 0;
								monster[i].dis_x = player[clientID].x - 20;
							}
						}
						else if(1000 <= monster[i].excute_time && monster[i].excute_time <= 3500) {
							if(monster[i].pattern3_direction == 0) {
								if(monster[i].x > monster[i].dis_x) {
									monster[i].pattern = 0;
									monster[i].pattern3_interval = 0;
									monster[i].rock[3].hp = 0;
								}
								monster[i].x++;
								if(monster[i].y > player[clientID].y) {
									monster[i].y--;
								}
								else {
									monster[i].y++;
								}
							}
							else {
								if(monster[i].x < monster[i].dis_x) {
									monster[i].pattern = 0;
									monster[i].pattern3_interval = 0;
									monster[i].rock[3].hp = 0;
								}
								monster[i].x--;
								if(monster[i].y > player[clientID].y) {
									monster[i].y--;
								}
								else {
									monster[i].y++;
								}
							}
						}
						else {
							monster[i].pattern = 0;
							monster[i].pattern3_interval = 0;
							monster[i].rock[3].hp = 0;
						}
					}
				} /* パターン 3 終了 */

				/* パターン 4 */
				else if(monster[i].pattern == 4) {
					if(monster[i].Chara_info == dog) {
						if(loop_count % 20 == 0) {
							if(monster[i].attack1 == 0 || monster[i].attack1 == 2) { // 攻撃している時以外は動くように設定している
								if(monster[i].pattern4_direction == 0) {
									if(monster[i].x > monster[i].dis_x) {
										if(monster[i].pattern4_attack == 0) {
											monster[i].attack1_num = 0;
											monster[i].pattern4_attack = 1;
										}
										monster[i].direction = 1;
										monster[i].attack1 = 1;
									}
								}
								else {
									if(monster[i].x < monster[i].dis_x) {
										if(monster[i].pattern4_attack == 0) {
											monster[i].attack1_num = 0;
											monster[i].pattern4_attack = 1;
										}
										monster[i].direction = 0;
										monster[i].attack1 = 1;
									}
								}

								if(monster[i].pattern4_attack == 0) {
									if(monster[i].dis_x < monster[i].x) {
										if(monster[i].attack2 != 1) {
											monster[i].direction = 1;
											monster[i].x -= 5;
											monster[i].dst.x -= 5;
										}
									}
									else {
										if(monster[i].attack2 != 1) {
											monster[i].direction = 0;
											monster[i].x += 5;
											monster[i].dst.x += 5;
										}
									}
								}
							}
						}
					}
				} /* パターン 4 終了 */

				/* パターン 5 */
				else if(monster[i].pattern == 5) {
					if(monster[i].Chara_info == dog) {
						if(monster[i].pattern5_attack == 0) {
							monster[i].dis_x = player[clientID].x;
							monster[i].dis_y = player[clientID].y;
							if(monster[i].x < player[clientID].x) {
								monster[i].pattern5_direction = 0;
								monster[i].direction = 0;
							}
							else {
								monster[i].pattern5_direction = 1;
								monster[i].direction = 1;
							}
							
							monster[i].attack2 = 1;
							monster[i].attack1 = 0;
							if(monster[i].attack2 == 1) {
								if(loop_count % 300 == 0) {
									if(monster[i].src_attack2.x != 160) {
										monster[i].src_attack2.x += 80;
										if(monster[i].src_attack2.x == 240) {
										}
									}
								}
							}
							if(monster[i].src_attack2.x == 160) {
								monster[i].pattern5_attack = 1;
								slope = (double)((double)(monster[i].dis_y - monster[i].y) / (double)(monster[i].dis_x - monster[i].x));
							}
						}
						if(monster[i].pattern5_attack == 1) {
							if(loop_count % 40 == 0) {
								for(j =	12; j < 100; j++) {
									if(monster[i].pattern5_direction == 0) {
										if(monster[i].fire[j].flag_fire_init == 0) {
											monster[i].fire[j].hp = 20;
											monster[i].fire[j].sum_x += 5;
											if(loop_count % 80 == 0) {
												monster[i].fire[j].dst.w += 1;
												monster[i].fire[j].dst.h += 1;
											}
											monster[i].fire[j].x = monster[i].x + monster[i].fire[j].sum_x;
											monster[i].fire[j].y = monster[i].y + (int)(slope * monster[i].fire[j].sum_x);
											monster[i].fire[j].flag_fire_init = 1;
											break;
										}
										else if(monster[i].fire[j].flag_fire_init == 1) {
											if(monster[i].fire[j].hp > 0) {
												monster[i].fire[j].sum_x += 8;
												if(loop_count % 80 == 0) {
													monster[i].fire[j].dst.w += 1;
													monster[i].fire[j].dst.h += 1;
												}
												monster[i].fire[j].x = monster[i].x + monster[i].fire[j].sum_x;
												monster[i].fire[j].y = monster[i].y + (int)(slope * monster[i].fire[j].sum_x);
											}
										}
									}
									else {
										if(monster[i].fire[j].flag_fire_init == 0) {
											monster[i].fire[j].hp = 20;
											monster[i].fire[j].sum_x += 5;
											if(loop_count % 80 == 0) {
												monster[i].fire[j].dst.w += 1;
												monster[i].fire[j].dst.h += 1;
											}
											monster[i].fire[j].x = monster[i].x - monster[i].fire[j].sum_x;
											monster[i].fire[j].y = monster[i].y - (int)(slope * monster[i].fire[j].sum_x);
											monster[i].fire[j].flag_fire_init = 1;
											break;
										}
										else if(monster[i].fire[j].flag_fire_init == 1) {
											if(monster[i].fire[j].hp > 0) {
												monster[i].fire[j].sum_x += 8;
												if(loop_count % 80 == 0) {
													monster[i].fire[j].dst.w += 1;
													monster[i].fire[j].dst.h += 1;
												}
												monster[i].fire[j].x = monster[i].x - monster[i].fire[j].sum_x;
												monster[i].fire[j].y = monster[i].y - (int)(slope * monster[i].fire[j].sum_x);
											}
										}
									}
								}
							}
						}
						// 処理が終了したのでパターンを0に戻す
						if(monster[i].fire[99].flag_fire_init == 1) {
							if(monster[i].fire[99].hp == 0) {
								monster[i].pattern = 0;
								monster[i].src_attack2.x = 0;
								monster[i].attack2 = 2;
							}
						}
					}
				} /* パターン 5 終了 */
								

				if(monster[i].flag_byouga == 1 && monster[i].tg == clientID) {

					// スライム,リザード,コウモリのsrc.xの値の変換
					if(slime <= monster[i].Chara_info && monster[i].Chara_info <= bat) {				
						if(loop_count % 160 == 0) {
							monster[i].src.x += 40;
							if(monster[i].Chara_info == 5) { // スライム
								if(monster[i].src.x == 200) {
									monster[i].src.x = 0;
								}
							}
							else if(monster[i].Chara_info == 6) { // リザード
								if(monster[i].src.x == 160) {
									monster[i].src.x = 0;
								}
							}
							else if(monster[i].Chara_info == 7) { // コウモリ
								monster[i].src.x = 0;
								monster[i].src_attack1.x += 40;
								if(monster[i].src_attack1.x == 160) {
									monster[i].src_attack1.x = 0;
								}
							}
						}
					}
					// 犬 or ゴーレム のsrc.xの値の変換
					else if(monster[i].Chara_info == dog || monster[i].Chara_info == golem) {
						if(loop_count % 80 == 0) {
							monster[i].src.x += 80;
							if(monster[i].src.x == 320) {
								monster[i].src.x = 0;
							}
						}
					}
				}

				flag_wall_monster = 0;
				monster_x = monster[i].x / WALL_W;
				monster_y = monster[i].y / WALL_H;

				//SDL_Rect monster_mask_down = {monster[i].x + 4, monster[i].y + monster[i].dst.h - 5, monster[i].dst.w - 8, 5};
				monster_mask_down.x = monster[i].x + 4;
				monster_mask_down.y = monster[i].y + monster[i].dst.h - 5;
				monster_mask_down.w = monster[i].dst.w - 8;
				monster_mask_down.h = 5;

				if(slime <= monster[i].Chara_info && monster[i].Chara_info <= bat) { // スライム,リザード,コウモリ
					//SDL_Rect monster_mask_left = {monster[i].x, monster[i].y + 4, 4, monster[i].dst.h - 8};
					monster_mask_left.x = monster[i].x;
					monster_mask_left.y = monster[i].y + 4;
					monster_mask_left.w = 4;
					monster_mask_left.h = monster[i].dst.h - 8;

					// 左の壁との当たり判定
					if(flag_wall_monster == 0) {
						if(mapss[monster_y][monster_x] == 1) {

							if(monster[i].Chara_info == 7) { // コウモリのサイズが小さいため，マスクの範囲の再定義
								monster_mask_left.w = 2;
							}

							Wall_mask.y = 50 * monster_y;
							Wall_mask.x = 50 * monster_x;
							Wall_mask.w = WALL_W;
							Wall_mask.h = WALL_H;

							if(SDL_HasIntersection(&monster_mask_left, &Wall_mask)) {

								flag_wall_monster = 1;
								monster[i].x = Wall_mask.x + WALL_W + 1;

								if(monster[i].fly == 0) {
									if(monster[i].direction == 1) {
										monster[i].fly = 1;
									}
								}
								// パターン 終了
								if(monster[i].pattern  != 0) {
									if(mapss[monster_y - 1][monster_x] == 1) {
										monster[i].pattern = 0;
									}
								}
							}
						}
					}
	


		
					//SDL_Rect monster_mask_up = {monster[i].x + 2, monster[i].y, monster[i].dst.w - 4, 5};
					monster_mask_up.x = monster[i].x + 2;
					monster_mask_up.y = monster[i].y;
					monster_mask_up.w = monster[i].dst.w - 4;
					monster_mask_up.h = 5;
					// 上の壁との当たり判定
					if(monster[i].Chara_info != 7) {
						if(flag_wall_monster == 0) {
							if(mapss[monster_y][monster_x] == 1) {
								Wall_mask.y = 50 * monster_y;
								Wall_mask.x = 50 * monster_x;
								Wall_mask.w = WALL_W;
								Wall_mask.h = WALL_H;
		
								if(SDL_HasIntersection(&monster_mask_up, &Wall_mask)) {
	
									flag_wall_monster = 1;
									monster[i].y = Wall_mask.y + WALL_H;
									monster[i].fly = 2;
								}
							}
						}
					}
		
	







		
					//SDL_Rect monster_mask_right = {monster[i].x + monster[i].dst.w - 5, monster[i].y + 4, 5, monster[i].dst.h - 8};
					monster_mask_right.x = monster[i].x + monster[i].dst.w - 5;
					monster_mask_right.y = monster[i].y + 4;
					monster_mask_right.w = 5;
					monster_mask_right.h = monster[i].dst.h - 8;

					// 右の壁との当たり判定
					if(flag_wall_monster == 0) {
						if(mapss[monster_y][monster_x + 1] == 1) {

							if(monster[i].Chara_info == 7) { // コウモリのマスクの判定が小さすぎるため
								monster_mask_right.x = monster[i].x + monster[i].dst.w - 2;
								monster_mask_right.w = 2;
							}

							Wall_mask.y = 50 * monster_y;
							Wall_mask.x = 50 * (monster_x + 1);
							Wall_mask.w = WALL_W;
							Wall_mask.h = WALL_H;

							if(SDL_HasIntersection(&monster_mask_right, &Wall_mask)) {

								flag_wall_monster = 1;
								monster[i].x = Wall_mask.x - monster[i].dst.w - 1;
	
								if(monster[i].fly == 0) {
									if(monster[i].direction == 0) {
										monster[i].fly = 1;
									}
								}
								// パターン 終了
								if(monster[i].pattern  != 0) {
									if(mapss[monster_y - 1][monster_x + 1] == 1) {
										monster[i].pattern = 0;
									}
								}
							}
						}
					}
		

		
					// 右上の壁との当たり判定
					if(monster[i].Chara_info != 7) {
						if(flag_wall_monster == 0) {
							if(mapss[monster_y][monster_x + 1] == 1) {
								Wall_mask.y = 50 * monster_y;
								Wall_mask.x = 50 * (monster_x + 1);
								Wall_mask.w = WALL_W;
								Wall_mask.h = WALL_H;

								if(SDL_HasIntersection(&monster_mask_up, &Wall_mask)) {

									flag_wall_monster = 1;
									monster[i].y = Wall_mask.y + WALL_H;
									monster[i].fly = 2;

								}	
							}
						}
					}




		

		
					// 右下の壁との当たり判定
					if(flag_wall_monster == 0) {
						if(mapss[monster_y + 1][monster_x + 1] == 1) {
	
							Wall_mask.y = 50 * (monster_y + 1);
							Wall_mask.x = 50 * (monster_x + 1);
							Wall_mask.w = WALL_W;
							Wall_mask.h = WALL_H;
	
							if(SDL_HasIntersection(&monster_mask_down, &Wall_mask)) {
		
								flag_wall_monster = 1;
								monster[i].y = Wall_mask.y - monster[i].dst.h;
								monster[i].fly = 0;

							}
						}
					}

					// 通る　床
					if(monster[i].Chara_info != bat) {
						if(monster[i].fly != 1 && monster[i].fall_floor == 0) {
							if(mapss[monster_y + 1][monster_x] == 3) {
								Wall_mask.y = 50 * (monster_y + 1);
								Wall_mask.x = 50 * monster_x;
								Wall_mask.w = WALL_W;
								Wall_mask.h = 10;

								if(SDL_HasIntersection(&monster_mask_down, &Wall_mask)) {
		
									flag_wall_monster = 1;
									monster[i].stand_floor = 1;
									monster[i].y = Wall_mask.y - monster[i].dst.h;
									monster[i].fly = 0;

								}
								else {
									monster[i].stand_floor = 0;
								}
							}
	
							if(mapss[monster_y + 1][monster_x + 1] == 3) {
								Wall_mask.y = 50 * (monster_y + 1);
								Wall_mask.x = 50 * (monster_x + 1);
								Wall_mask.w = WALL_W;
								Wall_mask.h = 10;

								if(SDL_HasIntersection(&monster_mask_down, &Wall_mask)) {
				
									flag_wall_monster = 1;
									monster[i].stand_floor = 1;
									monster[i].y = Wall_mask.y - monster[i].dst.h;
									monster[i].fly = 0;
	
								}
								else {
									monster[i].stand_floor = 0;
								}
							}
						}
						else {
							if(mapss[monster_y + 1][monster_x] != 3) {
								monster[i].fall_floor = 0;
							}
						}

						if(monster[i].stand_floor == 1 && monster[i].attack1 == 0) {
							if(player[clientID].y > monster[i].y) {
								monster[i].fall_floor = 1;
							}
						}

						if(monster[i].fall_floor == 1) {
							monster[i].fall_floor_count++;
							if(monster[i].fall_floor_count > 60) {
								monster[i].fall_floor = 0;
								monster[i].fall_floor_count = 0;
							}
						}
					}
				}

				else if(monster[i].Chara_info == dog) { // 犬の当たり判定
					//SDL_Rect monster_mask_right = {monster[i].x + monster[i].dst.w - 5, monster[i].y + 5, 5, monster[i].dst.h - 10};
					monster_mask_right.x = monster[i].x + monster[i].dst.w - 5;
					monster_mask_right.y = monster[i].y + 10;
					monster_mask_right.w = 5;
					monster_mask_right.h = monster[i].dst.h - 15;
					// 右
					if(mapss[monster_y][monster_x + 2] == 1) {
						Wall_mask.y = 50 * monster_y;
						Wall_mask.x = 50 * (monster_x + 2);
						Wall_mask.w = WALL_W;
						Wall_mask.h = WALL_H;

						if(SDL_HasIntersection(&monster_mask_right, &Wall_mask)) {

							flag_wall_monsterr = 1;
							monster[i].x = Wall_mask.x - monster[i].dst.w;

							if(monster[i].fly == 0) {
								if(monster[i].direction == 0) {
									monster[i].fly = 1;
								}
							}
						}
					}
					// 右(下)
					if(flag_wall_monsterr == 0) {
						if(mapss[monster_y + 1][monster_x + 2] == 1) {
							Wall_mask.y = 50 * (monster_y + 1);
							Wall_mask.x = 50 * (monster_x + 2);
							Wall_mask.w = WALL_W;
							Wall_mask.h = WALL_H;

							if(SDL_HasIntersection(&monster_mask_right, &Wall_mask)) {

								flag_wall_monsterr = 1;
								monster[i].x = Wall_mask.x - monster[i].dst.w;

								if(monster[i].fly == 0) {
									if(monster[i].direction == 0) {
										monster[i].fly = 1;
									}
								}
							}
						}
					}

					//SDL_Rect monster_mask_left = {monster[i].x, monster[i].y + 5, 5, monster[i].dst.h - 10};
					monster_mask_left.x = monster[i].x;
					monster_mask_left.y = monster[i].y + 10;
					monster_mask_left.w = 5;
					monster_mask_left.h = monster[i].dst.h - 15;

					// 左
					if(mapss[monster_y][monster_x] == 1) {
						Wall_mask.y = 50 * monster_y;
						Wall_mask.x = 50 * monster_x;
						Wall_mask.w = WALL_W;
						Wall_mask.h = WALL_H;

						if(SDL_HasIntersection(&monster_mask_left, &Wall_mask)) {

							flag_wall_monsterl = 1;
							monster[i].x = Wall_mask.x + WALL_W;

							if(monster[i].fly == 0) {
								if(monster[i].direction == 1) {
									monster[i].fly = 1;
								}
							}
						}
					}
					// 左(下)
					if(flag_wall_monsterl == 0) {
						if(mapss[monster_y + 1][monster_x] == 1) {
							Wall_mask.y = 50 * (monster_y + 1);
							Wall_mask.x = 50 * monster_x;
							Wall_mask.w = WALL_W;
							Wall_mask.h = WALL_H;

							if(SDL_HasIntersection(&monster_mask_left, &Wall_mask)) {

								flag_wall_monsterl = 1;
								monster[i].x = Wall_mask.x + WALL_W;

								if(monster[i].fly == 0) {
									if(monster[i].direction == 1) {
										monster[i].fly = 1;
									}
								}
							}
						}
					}

					// 上
					//SDL_Rect monster_mask_up = {monster[i].x + 5, monster[i].y, monster[i].dst.w - 10, 5};
					monster_mask_up.x = monster[i].x + 5;
					monster_mask_up.y = monster[i].y;
					monster_mask_up.w = monster[i].dst.w - 10;
					monster_mask_up.h = 10;

					if(mapss[monster_y][monster_x] == 1) {
						Wall_mask.y = 50 * monster_y;
						Wall_mask.x = 50 * monster_x;
						Wall_mask.w = WALL_W;
						Wall_mask.h = WALL_H;

						if(SDL_HasIntersection(&monster_mask_up, &Wall_mask)) {

							flag_wall_monsteru = 1;
							monster[i].y = Wall_mask.y + WALL_H;
							monster[i].fly = 2;

						}
					}

					// 上（右)
					if(mapss[monster_y][monster_x + 1] == 1) {
						Wall_mask.y = 50 * monster_y;
						Wall_mask.x = 50 * (monster_x + 1);
						Wall_mask.w = WALL_W;
						Wall_mask.h = WALL_H;

						if(SDL_HasIntersection(&monster_mask_up, &Wall_mask)) {

							flag_wall_monsteru = 1;
							monster[i].y = Wall_mask.y + WALL_H;
							monster[i].fly = 2;

						}
					}
					// 通る　床
					if(monster[i].fly != 1 && monster[i].fall_floor == 0) {
						if(mapss[monster_y + 2][monster_x] == 3) {
							Wall_mask.y = 50 * (monster_y + 2);
							Wall_mask.x = 50 * monster_x;
							Wall_mask.w = WALL_W;
							Wall_mask.h = 10;

							if(SDL_HasIntersection(&monster_mask_down, &Wall_mask)) {
		
								flag_wall_monster = 1;
								monster[i].stand_floor = 1;
								monster[i].y = Wall_mask.y - monster[i].dst.h;
								monster[i].fly = 0;

							}
						}
						if(mapss[monster_y + 2][monster_x + 1] == 3) {
							Wall_mask.y = 50 * (monster_y + 2);
							Wall_mask.x = 50 * (monster_x + 1);
							Wall_mask.w = WALL_W;
							Wall_mask.h = 10;

							if(SDL_HasIntersection(&monster_mask_down, &Wall_mask)) {
			
								flag_wall_monster = 1;
								monster[i].stand_floor = 1;
								monster[i].y = Wall_mask.y - monster[i].dst.h;
								monster[i].fly = 0;
	
							}
						}
					}
					else {
						monster[i].fall_floor = 0;
					}

					if(monster[i].stand_floor == 1 && monster[i].attack1 == 0 && monster[i].attack2 != 1) {
						if(player[clientID].y > monster[i].y) {
							monster[i].fall_floor = 1;
						}
					}

					if(monster[i].fall_floor == 1) {
						monster[i].fall_floor_count++;
						if(monster[i].fall_floor_count > 60) {
							monster[i].fall_floor = 0;
							monster[i].fall_floor_count = 0;
						}
					}
				}
				else if(monster[i].Chara_info == golem) { // ゴーレム
					//SDL_Rect monster_mask_right = {monster[i].x + monster[i].dst.w - 5, monster[i].y + 5, 5, monster[i].dst.h - 10};
					monster_mask_right.x = monster[i].x + monster[i].dst.w - 5;
					monster_mask_right.y = monster[i].y + 5;
					monster_mask_right.w = 5;
					monster_mask_right.h = monster[i].dst.h - 10;
					// 右
					if(mapss[monster_y][monster_x + 2] == 1) {
						Wall_mask.y = 50 * monster_y;
						Wall_mask.x = 50 * (monster_x + 2);
						Wall_mask.w = WALL_W;
						Wall_mask.h = WALL_H;

						if(SDL_HasIntersection(&monster_mask_right, &Wall_mask)) {

							flag_wall_monsterr = 1;
							monster[i].x = Wall_mask.x - monster[i].dst.w;

							if(monster[i].fly == 0) {
								if(monster[i].direction == 0) {
									monster[i].fly = 1;
								}
							}
						}
					}
					// 右(下)
					if(flag_wall_monsterr == 0) {
						if(mapss[monster_y + 1][monster_x + 2] == 1) {
							Wall_mask.y = 50 * (monster_y + 1);
							Wall_mask.x = 50 * (monster_x + 2);
							Wall_mask.w = WALL_W;
							Wall_mask.h = WALL_H;

							if(SDL_HasIntersection(&monster_mask_right, &Wall_mask)) {

								flag_wall_monsterr = 1;
								monster[i].x = Wall_mask.x - monster[i].dst.w;

								if(monster[i].fly == 0) {
									if(monster[i].direction == 0) {
										monster[i].fly = 1;
									}
								}
							}
						}
					}

					//SDL_Rect monster_mask_left = {monster[i].x, monster[i].y + 5, 5, monster[i].dst.h - 10};
					monster_mask_left.x = monster[i].x;
					monster_mask_left.y = monster[i].y + 5;
					monster_mask_left.w = 5;
					monster_mask_left.h = monster[i].dst.h - 10;

					// 左
					if(mapss[monster_y][monster_x] == 1) {
						Wall_mask.y = 50 * monster_y;
						Wall_mask.x = 50 * monster_x;
						Wall_mask.w = WALL_W;
						Wall_mask.h = WALL_H;

						if(SDL_HasIntersection(&monster_mask_left, &Wall_mask)) {

							flag_wall_monsterl = 1;
							monster[i].x = Wall_mask.x + WALL_W;

							if(monster[i].fly == 0) {
								if(monster[i].direction == 1) {
									monster[i].fly = 1;
								}
							}
						}
					}
					// 左(下)
					if(flag_wall_monsterl == 0) {
						if(mapss[monster_y + 1][monster_x] == 1) {
							Wall_mask.y = 50 * (monster_y + 1);
							Wall_mask.x = 50 * monster_x;
							Wall_mask.w = WALL_W;
							Wall_mask.h = WALL_H;

							if(SDL_HasIntersection(&monster_mask_left, &Wall_mask)) {

								flag_wall_monsterl = 1;
								monster[i].x = Wall_mask.x + WALL_W;

								if(monster[i].fly == 0) {
									if(monster[i].direction == 1) {
										monster[i].fly = 1;
									}
								}
							}
						}
					}

					// 上
					//SDL_Rect monster_mask_up = {monster[i].x + 5, monster[i].y, monster[i].dst.w - 10, 5};
					monster_mask_up.x = monster[i].x + 2;
					monster_mask_up.y = monster[i].y;
					monster_mask_up.w = monster[i].dst.w - 4;
					monster_mask_up.h = 8;

					if(mapss[monster_y][monster_x] == 1) {
						Wall_mask.y = 50 * monster_y;
						Wall_mask.x = 50 * monster_x;
						Wall_mask.w = WALL_W;
						Wall_mask.h = WALL_H;

						if(SDL_HasIntersection(&monster_mask_up, &Wall_mask)) {

							flag_wall_monsteru = 1;
							monster[i].y = Wall_mask.y + WALL_H;
							monster[i].fly = 2;

						}
					}

					// 上（右)
					if(mapss[monster_y][monster_x + 1] == 1) {
						Wall_mask.y = 50 * monster_y;
						Wall_mask.x = 50 * (monster_x + 1);
						Wall_mask.w = WALL_W;
						Wall_mask.h = WALL_H;

						if(SDL_HasIntersection(&monster_mask_up, &Wall_mask)) {

							flag_wall_monsteru = 1;
							monster[i].y = Wall_mask.y + WALL_H;
							monster[i].fly = 2;

						}
					}
					// 通る　床
					if(monster[i].fly != 1 && monster[i].fall_floor == 0) {
						if(mapss[monster_y + 2][monster_x] == 3) {
							Wall_mask.y = 50 * (monster_y + 2);
							Wall_mask.x = 50 * monster_x;
							Wall_mask.w = WALL_W;
							Wall_mask.h = 15;

							if(SDL_HasIntersection(&monster_mask_down, &Wall_mask)) {
		
								flag_wall_monster = 1;
								monster[i].stand_floor = 1;
								monster[i].y = Wall_mask.y - monster[i].dst.h;
								monster[i].fly = 0;

							}
						}
						if(mapss[monster_y + 2][monster_x + 1] == 3) {
							Wall_mask.y = 50 * (monster_y + 2);
							Wall_mask.x = 50 * (monster_x + 1);
							Wall_mask.w = WALL_W;
							Wall_mask.h = 10;

							if(SDL_HasIntersection(&monster_mask_down, &Wall_mask)) {
			
								flag_wall_monster = 1;
								monster[i].stand_floor = 1;
								monster[i].y = Wall_mask.y - monster[i].dst.h;
								monster[i].fly = 0;
	
							}
						}
					}
					else {
						monster[i].fall_floor = 0;
					}

					if(monster[i].stand_floor == 1 && monster[i].attack1 == 0 && monster[i].attack2 != 1) {
						if(player[clientID].y > monster[i].y) {
							monster[i].fall_floor = 1;
						}
					}

					if(monster[i].fall_floor == 1) {
						monster[i].fall_floor_count++;
						if(monster[i].fall_floor_count > 60) {
							monster[i].fall_floor = 0;
							monster[i].fall_floor_count = 0;
						}
					}
					// 通常攻撃時における岩の当たり判定
					if(monster[i].attack1 == 2) {
						for(j = 0; j < 2; j++) {
							if(monster[i].rock[j].hp > 0) {
								rock_x = monster[i].rock[j].x / WALL_W;
								rock_y = monster[i].rock[j].y / WALL_H;
								// 岩のマスクの設定
								rock_mask.x = monster[i].rock[j].x;
								rock_mask.y = monster[i].rock[j].y;

								if(mapss[rock_y][rock_x] == 1) {
									monster[i].rock[j].wall_hit = 1;
								}
								if(mapss[rock_y][rock_x + 1] == 1) {

									Wall_mask.y = rock_y * WALL_H;
									Wall_mask.x = (rock_x + 1) * WALL_W;
									Wall_mask.w = WALL_W;
									Wall_mask.h = WALL_H;

									if(SDL_HasIntersection(&rock_mask, &Wall_mask)) {
										monster[i].rock[j].wall_hit == 1;
									}
								}
								if(mapss[rock_y + 1][rock_x] == 1) {

									Wall_mask.y = (rock_y + 1) * WALL_H;
									Wall_mask.x = rock_x * WALL_W;
									Wall_mask.w = WALL_W;
									Wall_mask.h = WALL_H;

									if(SDL_HasIntersection(&rock_mask, &Wall_mask)) {
										monster[i].rock[j].wall_hit == 1;
									}
								}
							}
						}
					}
				}
					
			}

			// モンスターが描画されない時(動かない時)
			else {
				monster[i].attack1 = 0;
				monster[i].pattern = 0;
			}






/*********************************************************************************************************************************/
// モンスターのジャンプに対する処理

			if(monster[i].Chara_info != 7) { // コウモリ以外
				if(monster[i].fly == 1) {
					if(loop_count % 3 == 0) {
						monster[i].y--;
						monster[i].dst.y--;
						monster[i].jump_count++;
						if(monster[i].jump_count == 200) {
							monster[i].fly = 2;
							monster[i].jump_count = 0;
						}
					}
				}
			}	


/*********************************************************************************************************************************/
// モンスターのプレイヤーに対する通常攻撃(スライム, リザード, コウモリ)
// モンスターのプレイヤーに対する通常攻撃(犬は特別)

			if(slime <= monster[i].Chara_info && monster[i].Chara_info <= bat) {
				if(monster[i].attack1 == 0 && monster[i].tg == clientID) {
					if(-45 <= distance_x && distance_x <= 45) {
						// 画像の大きさが違うため
						if(player[clientID].Chara_info == witch) { // 魔法使い
							if(monster[i].Chara_info == slime) {
								if(distance_y == -22 && monster[i].fly == 0) {
									monster[i].attack1 = 1;
								}
							}
							else if(monster[i].Chara_info == lizard) {
								if(distance_y == -10 && monster[i].fly == 0) {
									monster[i].attack1 = 1;
								}
							}
						}
						else { // 魔法使い以外

							if(monster[i].Chara_info == slime) {
								if(distance_y == -12 && monster[i].fly == 0) {
									monster[i].attack1 = 1;
								}
							}
							else if(monster[i].Chara_info == lizard) {
								if(distance_y == 0 && monster[i].fly == 0) {
									monster[i].attack1 = 1;
								}
							}
						}
					}
				}
			}

			else if(monster[i].Chara_info == dog) { // 犬
				if(monster[i].attack1 == 0 && monster[i].tg == clientID) {
					if(-145 <= distance_x && distance_x <= 185) {
						if(player[clientID].Chara_info == witch) { // witch
							if(monster[i].attack2 == 0 || monster[i].attack2 == 2) {
								if(distance_y == 33 && monster[i].fly == 0) {
									monster[i].attack1 = 1;
									monster[i].attack1_num++;
								}
							}
						}
						else { // witch 以外
							if(monster[i].attack2 == 0 || monster[i].attack2 == 2) {
								if(distance_y == 43 && monster[i].fly == 0) {
									monster[i].attack1 = 1;
									monster[i].attack1_num++;
								}
							}
						}
					}
				}
			}
			else if(monster[i].Chara_info == golem) { // ゴーレム
				if(monster[i].attack1 == 0 && monster[i].tg == clientID && monster[i].pattern != 3 && (monster[i].attack2 == 0 || monster[i].attack2 == 3)) {
					if(-125 <= distance_x && distance_x <= 165) {
						if(player[clientID].Chara_info == witch) { // witch
							if(distance_y == 23 && monster[i].fly == 0) {
								monster[i].attack1 = 1;
								monster[i].attack1_num++;
							}
						}
						else { // witch 以外
							if(distance_y == 33 && monster[i].fly == 0) {
								monster[i].attack1 = 1;
								monster[i].attack1_num++;
							}
						}
					}
				}
			}

			if(monster[i].attack1 == 1 && monster[i].tg != NO_TARGET) {
				if(monster[i].Chara_info == slime) { // スライム
					if(loop_count % 150 == 0) {
						monster[i].y -= 5;
						monster[i].dst.y -= 5;
						monster[i].src_attack1.x += 40;
						if(monster[i].src_attack1.x == 200) {
							monster[i].src_attack1.x = 0;
							monster[i].attack1 = 2;
						}
					}
				}
				if(monster[i].Chara_info == lizard) { // リザード
					if(loop_count % 300 == 0) {
						monster[i].src_attack1.x += 80;
						if(monster[i].src_attack1.x == 160) {
							monster[i].src_attack1.x = 0;
							monster[i].attack1 = 2;
						}
					}
				}
				if(monster[i].Chara_info == dog && monster[i].tg == clientID) { // 犬
					monster[i].attack1_count++;
					if(monster[i].pattern3_attack == 0 && monster[i].pattern4_attack == 0) {
						/*for(j = 0; j < 5; j++) {
							monster[i].zangeki[j].dst.h = 70;
						}*/
						if(monster[i].attack1_count % 100 == 0) {
							monster[i].src_attack1.x += 96;
						}
						if(monster[i].src_attack1.x == 384) {
							monster[i].src_attack1.x = 0;
							monster[i].attack1 = 2;
							monster[i].attack1_count = 0;
							for(j = 0; j < 5; j++) {
	
								if(monster[i].zangeki[j].hp == 0) {
	
									monster[i].zangeki[j].hp = 100;
									if(monster[i].direction == 0) {
										monster[i].zangeki[j].direction = monster[i].direction;
										monster[i].zangeki[j].x = monster[i].x + monster[i
].dst_attack1.w - 10;	
										monster[i].zangeki[j].y = monster[i].y + 10;
										monster[i].zangeki[j].dst.h = 70;
									}
									else {
										monster[i].zangeki[j].direction = monster[i].direction;
										monster[i].zangeki[j].x = monster[i].x + 10;
										monster[i].zangeki[j].y = monster[i].y + 10;
										monster[i].zangeki[j].dst.h = 70;
									}
									break;
								}
							}
						}
					}
					else if(monster[i].pattern3_attack == 1) {
						if(monster[i].src_attack1.x == 0) {
							if(monster[i].attack1_count % 1000 == 0) {
								monster[i].src_attack1.x = 96;
								monster[i].y = 280;
							}
						}
						else {
							if(monster[i].attack1_num != 3) {
								if(monster[i].attack1_count % 100 == 0) {
									monster[i].src_attack1.x += 96;
								}
								if(monster[i].src_attack1.x == 384) {
									monster[i].src_attack1.x = 96;
									monster[i].attack1 = 1;
									monster[i].attack1_count = 0;
									monster[i].attack1_num++;
									for(j = 0; j < 5; j++) {
			
										if(monster[i].zangeki[j].hp == 0) {
			
											monster[i].zangeki[j].hp = 100;
											if(monster[i].direction == 0) {
												monster[i].zangeki[j].direction = monster[i].direction;
												monster[i].zangeki[j].x = monster[i].x + monster[i].dst_attack1.w - 10;
												monster[i].zangeki[j].y = monster[i].y + 10;
											}
											else {
												monster[i].zangeki[j].direction = monster[i].direction;
												monster[i].zangeki[j].x = monster[i].x + 10;
												monster[i].zangeki[j].y = monster[i].y + 10;
											}
											break;
										}
									}
								}
							}
							if(monster[i].attack1_num == 3) {
								monster[i].attack_delay++;
								monster[i].src_attack1.x = 288/*384 - 96*/;
								if(monster[i].attack_delay > 2000) { // 特殊攻撃時のみディレイの計算はここでする
									monster[i].pattern = 0;
									monster[i].src_attack1.x = 0;
									monster[i].attack1 = 0;
									monster[i].attack1_count = 0;
									monster[i].attack1_num = 0;
									monster[i].pattern3_attack = 0;
									monster[i].pattern3_direction = -1;
									monster[i].attack_delay = 0;
									for(j = 0; j < 5; j++) {
										monster[i].zangeki[j].dst.h = 70;
									}
								}
							}
						}
					}
					if(monster[i].pattern4_attack != 0) {
						if(monster[i].pattern4_attack == 1) {
							if(monster[i].src_attack1.x == 0) {
								for(j = 0; j < 5; j++) {
									monster[i].zangeki[j].dst.h = 70;
								}
								if(monster[i].attack1_count % 1000 == 0) {
									monster[i].src_attack1.x = 96;
								}
							}
							else {
								if(monster[i].attack1_num == 4) {
									monster[i].attack_delay++;
									monster[i].src_attack1.x = 288;
									if(monster[i].attack_delay > 1500) { // 特殊攻撃時のみディレイの計算はここでする
										if(monster[i].direction == 0) {
											monster[i].direction = 1;
										}
										else {
											monster[i].direction = 0;
										}
										monster[i].src_attack1.x = 0;
										monster[i].attack1 = 1;
										monster[i].attack1_count = 0;
										monster[i].attack1_num = 0;
										monster[i].pattern4_attack = 2;
										monster[i].attack_delay = 0;
										for(j = 0; j < 5; j++) {
											monster[i].zangeki[j].dst.h = 70;
										}
									}
								}
								else if(monster[i].attack1_num != 4) {
									if(monster[i].attack1_count % 100 == 0) {
										monster[i].src_attack1.x += 96;
									}
									if(monster[i].src_attack1.x == 96 * 4) {
										monster[i].src_attack1.x = 96;
										monster[i].attack1 = 1;
										monster[i].attack1_count = 0;
										monster[i].attack1_num++;
										for(j = 0; j < 5; j++) {
				
											if(monster[i].zangeki[j].hp == 0) {
				
												monster[i].zangeki[j].hp = 100;
												if(monster[i].direction == 0) {
													monster[i].zangeki[j].direction = monster[i].direction;
													monster[i].zangeki[j].x = monster[i].x + monster[i].dst_attack1.w - 10;
													monster[i].zangeki[j].y = monster[i].y + 10;
												}
												else {
													monster[i].zangeki[j].direction = monster[i].direction;
													monster[i].zangeki[j].x = monster[i].x + 10;
													monster[i].zangeki[j].y = monster[i].y + 10;
												}
												break;
											}
										}
									}
								}
							}
						}
						else if(monster[i].pattern4_attack == 2) {
							if(monster[i].attack1_num != 4) {
								if(monster[i].src_attack1.x == 0) {
									monster[i].src_attack1.x = 96;
								}
								if(monster[i].attack1_count % 100 == 0) {
									monster[i].src_attack1.x += 96;
								}
								if(monster[i].src_attack1.x == 384) {
									monster[i].src_attack1.x = 96;
									monster[i].attack1 = 1;
									monster[i].attack1_count = 0;
									monster[i].attack1_num++;
									for(j = 0; j < 5; j++) {

										if(monster[i].zangeki[j].hp == 0) {
				
											monster[i].zangeki[j].hp = 100;
											if(monster[i].direction == 0) {
												monster[i].zangeki[j].direction = monster[i].direction;
												monster[i].zangeki[j].x = monster[i].x + monster[i].dst_attack1.w - 10;
												monster[i].zangeki[j].y = monster[i].y + 10;
											}
											else {
												monster[i].zangeki[j].direction = monster[i].direction;
												monster[i].zangeki[j].x = monster[i].x + 10;
												monster[i].zangeki[j].y = monster[i].y + 10;
											}
											break;
										}
									}
								}
							}
							if(monster[i].attack1_num == 4) {
								monster[i].attack_delay++;
								monster[i].src_attack1.x = 288/*384 - 96*/;
								if(monster[i].attack_delay > 2000) { // 特殊攻撃時のみディレイの計算はここでする
									monster[i].pattern = 0;
									monster[i].src_attack1.x = 0;
									monster[i].attack1 = 0;
									monster[i].attack1_count = 0;
									monster[i].attack1_num = 0;
									monster[i].pattern4_attack = 0;
									monster[i].pattern4_direction = -1;
									monster[i].attack_delay = 0;
									for(j = 0; j < 5; j++) {
										monster[i].zangeki[j].dst.h = 70;
									}
								}
							}
						}
					}
				}
				if(monster[i].Chara_info == golem && monster[i].tg == clientID) { // ゴーレム
					monster[i].attack1_count++;

					/*if(monster[i].attack1_count % 100 == 0) {
						monster[i].src_attack1.x += 120;
					}*/

					if(monster[i].attack1_count > 400) {
						monster[i].src_attack1.x = 360 + 23;
					}
					else if(monster[i].attack1_count > 300) {
						monster[i].src_attack1.x = 240 + 23;
					}
					else if(monster[i].attack1_count > 200) {
						monster[i].src_attack1.x = 120 + 23;
					}

					if(monster[i].src_attack1.x == 360 + 23) {
	
						monster[i].attack1 = 2;
						monster[i].attack1_count = 0;

						// 岩
						for(j = 0; j < 2; j++) {
							monster[i].rock[j].hp = 40;
							if(monster[i].direction == 0) {
								monster[i].rock[j].x = monster[i].x + monster[i].dst.w;
							}
							else {
								monster[i].rock[j].x = monster[i].x;
							}
							monster[i].rock[j].y = monster[i].y + monster[i].dst.h - 10;
							monster[i].rock[j].wall_hit = 0;
							monster[i].rock[j].hit = 0;
						}
					}
				}
			}

			if(monster[i].attack1 == 2 && monster[i].tg == clientID) { // 攻撃した後のディレイ
				monster[i].attack_delay++;
				if(slime <= monster[i].Chara_info && monster[i].Chara_info <= bat) {
					if(monster[i].attack_delay > 1200) {
						monster[i].attack1 = 0;
						monster[i].attack_delay = 0;
						monster[i].attack_one = 0;
					}
				}
				else if(monster[i].Chara_info == dog) {
					if(monster[i].pattern3_attack == 0) {
						if(monster[i].attack_delay > 500) {
							monster[i].attack1 = 0;
							monster[i].attack_delay = 0;
							monster[i].attack_one = 0;
						}
					}
				}
				else if(monster[i].Chara_info == golem) {

					monster[i].src_attack1.x = 23 + 240;
					if(loop_count % 5 == 0) {
						if(monster[i].direction == 0) {
							if(monster[i].rock[0].wall_hit == 0) {
								monster[i].rock[0].x++;
							}
							if(monster[i].rock[1].wall_hit == 0) {
								monster[i].rock[1].x += 2;
							}
						}
						else {
							if(monster[i].rock[0].wall_hit == 0) {
								monster[i].rock[0].x--;
							}
							if(monster[i].rock[1].wall_hit == 0) {
								monster[i].rock[1].x -= 2;
							}
						}
					}
					if(loop_count % 10 == 0) {
						for(j = 0; j < 2; j++) {
							if(monster[i].rock[j].wall_hit == 0) {
								if(monster[i].attack_delay < 700) {
									monster[i].rock[j].y--;
								}
								else {
									monster[i].rock[j].y++;
								}
							}
						}
					}

					if(monster[i].attack_delay > 1000) {
						monster[i].attack1 = 0;
						monster[i].attack_delay = 0;
						monster[i].attack_one = 0;
						monster[i].src_attack1.x = 23;
						for(j = 0; j < 2; j++) {
							monster[i].rock[j].hp = 0;
						}
					}
				}
			}

			// 犬の斬撃の処理
			if(monster[i].Chara_info == dog && monster[i].tg == clientID) {
				for(j = 0; j < 5; j++) {
					if(monster[i].zangeki[j].hp > 0) {
						if(monster[i].pattern3_attack == 0 && monster[i].pattern4_attack == 0) {
							if(monster[i].zangeki[j].direction == 0) {
								if(loop_count % 3 == 0) {
									monster[i].zangeki[j].x++;
								}
							}
							else {
								if(loop_count % 3 == 0) {
									monster[i].zangeki[j].x--;
								}
							}
						}
						else if(monster[i].pattern3_attack == 1) {
							if(monster[i].zangeki[j].direction == 0) {
								if(loop_count % 3 == 0) {
									monster[i].zangeki[j].x++;
									if(loop_count % 4 == 0) {
										monster[i].zangeki[j].y--;
									}
									if(loop_count % 2 == 0) {
										monster[i].zangeki[j].dst.h += 2;
									}
								}
							}
							else {
								if(loop_count % 3 == 0) {
									monster[i].zangeki[j].x--;
									if(loop_count % 4 == 0) {
										monster[i].zangeki[j].y--;
									}
									if(loop_count % 2 == 0) {
										monster[i].zangeki[j].dst.h += 2;
									}
								}
							}
						}
						else if(monster[i].pattern4_attack == 1 || monster[i].pattern4_attack == 2) {
							if(monster[i].zangeki[j].direction == 0) {
								if(loop_count % 3 == 0) {
									monster[i].zangeki[j].x++;
									monster[i].zangeki[j].y--;
									if(loop_count % 2 == 0) {
										monster[i].zangeki[j].dst.h += 2;
									}
								}
							}
							else {
								if(loop_count % 3 == 0) {
									monster[i].zangeki[j].x--;
									monster[i].zangeki[j].y--;
									if(loop_count % 2 == 0) {
										monster[i].zangeki[j].dst.h += 2;
									}
								}
							}
						}
					}
				}
			}
			

/****************************************************************************************************************************/
// モンスターのプレイヤーに対する特殊攻撃

			// 犬の場合
			if(monster[i].Chara_info == dog && monster[i].flag_byouga == 1 && monster[i].tg == clientID) {
				if(monster[i].pattern != 5) {
					if(monster[i].attack2 == 0 || monster[i].attack2 == 1) {
						if(monster[i].hp < (monster[i].max_hp / 2)) {
							monster[i].attack2 = 1;
							monster[i].attack1 = 0;
							if(loop_count % 300 == 0) {
								monster[i].src_attack2.x += 80;
								if(monster[i].src_attack2.x == 240) {
									monster[i].src_attack2.x = 0;
									monster[i].attack2 = 2;
									for(j = 0; j < FIRE_NUM; j++) {
										monster[i].fire[j].hp = 20;
										monster[i].fire_num++;
									}
									for(j = 0; j < FIRE_NUM; j++) { // 元々 80
										monster[i].fire[j].x = monster[i].x + 30 + 200 * cos((j * 30) * PI / 180.0);
										monster[i].fire[j].y = monster[i].y + 40 + 200 * sin((j * 30) * PI / 180.0);
									}

									monster[i].fire_angle = 0;
								}
							}
						}
					}

					else if(monster[i].attack2 == 2) {

						if(loop_count % 8 == 0) {
							monster[i].fire_angle++;
						}

						for(j = 0; j < FIRE_NUM; j++) {
							monster[i].fire[j].x = monster[i].x + 30 + 200 * cos((j * 30 + monster[i].fire_angle) * PI / 180.0);
							monster[i].fire[j].y = monster[i].y + 40 + 200 * sin((j * 30 + monster[i].fire_angle) * PI / 180.0);
						}

						// 出現している火の玉の数がゼロになった場合にもう一回火の玉を出すためにattack2の値を0にしている
						if(monster[i].fire_num == 0) {
							monster[i].attack2 = 0;
						}					

						if(loop_count % 40 == 0) {
							for(j = 0; j < FIRE_NUM; j++) {
								monster[i].fire[j].src.x += 20;
								if(monster[i].fire[j].src.x == 120) {
									monster[i].fire[j].src.x = 0;
								}						
							}
						}
					}
				}
			}

			// ゴーレム (岩)
			else if(monster[i].Chara_info == golem && monster[i].flag_byouga == 1 && monster[i].tg == clientID && monster[i].pattern != 3) {
				if(monster[i].attack2_excute == 0) {
					if(monster[i].hp <= (monster[i].max_hp * 3) / 4) {
						if(monster[i].attack2 == 0 && monster[i].attack1 == 0) {
							if(monster[i].hp > 150) {
								if(20 <= distance_y && distance_y <= 50) {
									monster[i].src_attack2.x = 0;
									monster[i].attack2 = 1;
									monster[i].rock[2].hp = 40;
									monster[i].rock[2].hit = 0;
									monster[i].rock[2].sum_x = 0;
								}
							}
						}
						if(monster[i].attack2 == 1) {
							if(monster[i].direction == 0) {
								monster[i].rock[2].x = monster[i].x - 5;
								monster[i].rock[2].y = monster[i].y - monster[i].rock[2].dst.h + 15;
								monster[i].rock_direction = 0;
							}
							else {
								monster[i].rock[2].x = monster[i].x + monster[i].dst.w - 20;
								monster[i].rock[2].y = monster[i].y - monster[i].rock[2].dst.h + 15;
								monster[i].rock_direction = 1;
							}
							if(loop_count % 400 == 0) {
								monster[i].attack2 = 2;
								monster[i].src_attack2.x = 80;
							}
						}
						else if(monster[i].attack2 == 2) {
							if(monster[i].rock_direction == 0) {
								if(loop_count % 3 == 0) {
									monster[i].rock[2].sum_x++;
									monster[i].rock[2].x++;
								}
								if(monster[i].rock[2].sum_x > 200) {
									if(loop_count % 9 == 0) {
										monster[i].rock[2].y++;
									}
								}
							}
							else {
								if(loop_count % 3 == 0) {
									monster[i].rock[2].sum_x++;
									monster[i].rock[2].x--;
								}
								if(monster[i].rock[2].sum_x > 200) {
									if(loop_count % 9 == 0) {
										monster[i].rock[2].y++;
									}
								}
							}
							if(loop_count % 700 == 0) {
								monster[i].attack2 = 3;
							}
						}
						else if(monster[i].attack2 == 3) {
		
							if(monster[i].rock_direction == 0) {
								if(loop_count % 3 == 0) {
									monster[i].rock[2].sum_x++;
									monster[i].rock[2].x++;
								}
								if(monster[i].rock[2].sum_x > 200) {
									if(loop_count % 9 == 0) {
										monster[i].rock[2].y++;
									}
								}
							}
							else {
								if(loop_count % 3 == 0) {
									monster[i].rock[2].sum_x++;
									monster[i].rock[2].x--;
								}
								if(monster[i].rock[2].sum_x > 200) {
									if(loop_count % 9 == 0) {
										monster[i].rock[2].y++;
									}
								}
							}
						}
					}
				}
			}



/**********************************************************************************************************************************/
// モンスターとプレイヤーキャラの当たり判定

			if(monster[i].flag_byouga == 1 && player[clientID].stts == 0) {

				if(slime <= monster[i].Chara_info && monster[i].Chara_info <= bat) { // スライム,リザード,コウモリ
			
					// モンスターのマスク
					//SDL_Rect monster_mask_down = {monster[i].x + 2, monster[i].y + monster[i].dst.h - 5, monster[i].dst.w - 4, 5};
					monster_mask_down.x = monster[i].x + 2;
					monster_mask_down.y = monster[i].y + monster[i].dst.h - 5;
					monster_mask_down.w = monster[i].dst.w - 4;
					monster_mask_down.h = 5;
					//SDL_Rect monster_mask_left = {monster[i].x, monster[i].y + 4, 5, monster[i].dst.h - 8};
					monster_mask_left.x = monster[i].x;
					monster_mask_left.y = monster[i].y + 4;
					monster_mask_left.w = 5;
					monster_mask_left.h = monster[i].dst.h - 8;
					//SDL_Rect monster_mask_up = {monster[i].x + 2, monster[i].y, monster[i].dst.w - 4, 5};
					monster_mask_up.x = monster[i].x + 2;
					monster_mask_up.y = monster[i].y;
					monster_mask_up.w = monster[i].dst.w - 4;
					monster_mask_up.h = 5;
					//SDL_Rect monster_mask_right = {monster[i].x + monster[i].dst.w - 5, monster[i].y + 4, 5, monster[i].dst.h - 8};
					monster_mask_right.x = monster[i].x + monster[i].dst.w - 5;
					monster_mask_right.y = monster[i].y + 4;
					monster_mask_right.w = 5;
					monster_mask_right.h = monster[i].dst.h - 8;

					// モンスターの攻撃の判定のマスク
					//SDL_Rect monster_hit_mask_left = {monster[i].x - 8, monster[i].y + 4, 8, monster[i].dst.h - 8};
					monster_hit_mask_left.x = monster[i].x - 8;
					monster_hit_mask_left.y = monster[i].y + 2;
					monster_hit_mask_left.w = 8;
					monster_hit_mask_left.h = monster[i].dst.h - 4;
					//SDL_Rect monster_hit_mask_right = {monster[i].x + monster[i].dst.h, monster[i].y + 4, 8, monster[i].dst.h - 8};
					monster_hit_mask_right.x = monster[i].x + monster[i].dst.w;
					monster_hit_mask_right.y = monster[i].y + 2;
					monster_hit_mask_right.w = 8;
					monster_hit_mask_right.h = monster[i].dst.h - 4;

					// プレイヤーのマスク
					//SDL_Rect player_mask_down = {player[clientID].x + 2, player[clientID].y + player[clientID].dst.h - 5, Playerw - 4, 5};
					player_mask_down.x = player[clientID].x + 2;
					player_mask_down.y = player[clientID].y + player[clientID].dst.h - 5;
					player_mask_down.w = Playerw - 4;
					player_mask_down.h = 5;
					//SDL_Rect player_mask_left = {player[clientID].x, player[clientID].y + 2, 5, player[clientID].dst.h - 4};
					player_mask_left.x = player[clientID].x;
					player_mask_left.y = player[clientID].y + 2;
					player_mask_left.w = 5;
					player_mask_left.h = player[clientID].dst.h - 4;
					//SDL_Rect player_mask_up = {player[clientID].x + 2, player[clientID].y, Playerw - 4, 5};
					player_mask_up.x = player[clientID].x + 2;
					player_mask_up.y = player[clientID].y;
					player_mask_up.w = Playerw - 4;
					player_mask_up.h = 5;
					//SDL_Rect player_mask_right = {player[clientID].x + Playerw - 5, player[clientID].y + 2, 5, player[clientID].dst.h - 4};
					player_mask_right.x = player[clientID].x + Playerw - 5;
					player_mask_right.y = player[clientID].y + 2;
					player_mask_right.w = 5;
					player_mask_right.h = player[clientID].dst.h - 4;
					// プレイヤーの当たり判定用のマスク
					//SDL_Rect player_mask = {player[clientID].x, player[clientID].y, player[clientID].dst.h, player[clientID].dst.h};
					player_mask.x = player[clientID].x;
					player_mask.y = player[clientID].y;
					player_mask.w = player[clientID].dst.h;
					player_mask.h = player[clientID].dst.h;


					// プレイヤー右
					if(SDL_HasIntersection(&player_mask_right, &monster_mask_left)) {

						// モンスターとプレイヤーが当たった際にタゲを変更するための処理
						if(monster[i].tg != clientID) {
							monster[i].tg = clientID;
							TargetInfo_command(clientID,i);
						}

						if(monster[i].Chara_info == 7) {
							monster[i].parts = 2;
						}

						player[clientID].x -= 1;
						srcMap.x -= 1;
						if(srcMap.x < 0) {
							dstMap.x += 1;
							srcMap.x = 0;
						}
						if(dstMap.x < 0) {
							dstMap.x += 1;
							srcMap.x += 1;
						}
						monster[i].x += 1;
						monster[i].dst.x += 1;
	
						// モンスターからプレイヤーへのダメージ(コウモリ)
						if(monster[i].Chara_info == bat) {
							if(monster[i].attack_one == 0 && monster[i].attack1 == 1) {
								player[clientID].hp -= monster[i].power;
								monster[i].attack_one = 1;
							}
						}			
					}

					// モンスター攻撃(スライム, リザード)(右)
					if(SDL_HasIntersection(&player_mask, &monster_hit_mask_left)) {
						if(monster[i].Chara_info == slime) {
							if(monster[i].direction == 1) {
								if(monster[i].attack_one == 0 && monster[i].attack1 == 1) {
									if(monster[i].src_attack1.x >= 80) {
										player[clientID].hp -= monster[i].power;
										monster[i].attack_one = 1;
									}
								}
							}
						}
						else if(monster[i].Chara_info == lizard) {
							if(monster[i].direction == 1) {
								if(monster[i].attack_one == 0 && monster[i].attack1 == 1) {
									if(monster[i].src_attack1.x == 80) {
										player[clientID].hp -= monster[i].power;
										monster[i].attack_one = 1;
									}
								}
							}
						}
					}
	
					// プレイヤー左
					if(SDL_HasIntersection(&player_mask_left, &monster_mask_right)) {

						// モンスターとプレイヤーが当たった際にタゲを変えるための処理
						if(monster[i].tg != clientID) {
							monster[i].tg = clientID;
							TargetInfo_command(clientID,i);
						}

						if(monster[i].Chara_info == 7) {
							monster[i].parts = 1;
						}
	
						player[clientID].x += 1;
						srcMap.x += 1;

						if(dstMap.x > 0) {
							dstMap.x -= 1;
							srcMap.x -= 1;
						}

						monster[i].x -= 1;
						monster[i].dst.x -= 1;

						// モンスターからプレイヤーへのダメージ
						if(monster[i].Chara_info == bat) {
							if(monster[i].attack_one == 0 && monster[i].attack1 == 1) {
									player[clientID].hp -= monster[i].power;
									monster[i].attack_one = 1;
							}
						}
						
					}

					// モンスター攻撃(左, スライム,リザード)
					if(SDL_HasIntersection(&player_mask, &monster_hit_mask_right)) {
						if(monster[i].Chara_info == slime) {
							if(monster[i].direction == 0) {
								if(monster[i].attack_one == 0 && monster[i].attack1 == 1) {
									if(monster[i].src_attack1.x >= 80) {
										player[clientID].hp -= monster[i].power;
										monster[i].attack_one = 1;
									}
								}
							}
						}
						else if(monster[i].Chara_info == lizard) {
							if(monster[i].direction == 0) {
								if(monster[i].attack_one == 0 && monster[i].attack1 == 1) {
									if(monster[i].src_attack1.x == 80) {
										player[clientID].hp -= monster[i].power;
										monster[i].attack_one = 1;
									}
								}
							}
						}
					}

					// プレイヤー下
					if(SDL_HasIntersection(&player_mask_up, &monster_mask_down)) {

						// モンスターとプレイヤーが当たった際にタゲを変えるための処理
						if(monster[i].tg != clientID) {
							monster[i].tg = clientID;
							TargetInfo_command(clientID,i);
						}
	
						monster[i].y--;
						monster[i].dst.y--;

					}
	
					// プレイヤー上
					if(SDL_HasIntersection(&player_mask_down, &monster_mask_up)) {

						// モンスターとプレイヤーが当たった際にタゲを変えるための処理
						if(monster[i].tg != clientID) {
							monster[i].tg = clientID;
							TargetInfo_command(clientID,i);
						}
	
						//if(monster[i].Chara_info == 7) {
							//monster[i].parts = 3;
						//}
	
						player[clientID].y -= 1;
						srcMap.y -= 1;
						if(srcMap.y < 0) {
							srcMap.y = 0;
							dstMap.y += 1;
						}

						monster[i].y++;
						monster[i].dst.y++;
						player[clientID].fly = 2;
					}
	
					//SDL_Rect monster_mask;

					// プレイヤーからモンスターへのダメージ判定
					if(player[clientID].attack1 == 1 && monster[i].tg == clientID) { // 攻撃している時
	
						if(monster[i].Chara_info == slime) {
							monster_mask.x = monster[i].x;
							monster_mask.y = monster[i].y;
							monster_mask.w = monster[i].dst.w;
							monster_mask.h = monster[i].dst.h;
						}
						else if(monster[i].Chara_info == lizard) {
							monster_mask.x = monster[i].x;
							monster_mask.y = monster[i].y;
							monster_mask.w = monster[i].dst.w;
							monster_mask.h = monster[i].dst.h;
						}
						else if(monster[i].Chara_info == bat) {
							monster_mask.x = monster[i].x;
							monster_mask.y = monster[i].y;
							monster_mask.w = monster[i].dst.w;
							monster_mask.h = monster[i].dst.h;
						}
						if(player[clientID].direction == 0) {
							//SDL_Rect player_mask_attack = {player[clientID].x + Playerw, player[clientID].y + 20, 15, 5};
							player_mask_attack.x = player[clientID].x + Playerw;
							player_mask_attack.y = player[clientID].y + 20;
							player_mask_attack.w = 15;
							player_mask_attack.h = 5;
							if(SDL_HasIntersection(&player_mask_attack, &monster_mask)) {
								if(player[clientID].attack_one == 0) {
									player[clientID].attack_one = 1;
									monster[i].hp -= player[clientID].power;
								}
							}
						}
						else {
							//SDL_Rect player_mask_attack = { player[clientID].x - 15, player[clientID].y + 20, 15, 5};
							player_mask_attack.x = player[clientID].x - 15;
							player_mask_attack.y = player[clientID].y + 20;
							player_mask_attack.w = 15;
							player_mask_attack.h = 5;
							if(SDL_HasIntersection(&player_mask_attack, &monster_mask)) {
								if(player[clientID].attack_one == 0) {
									player[clientID].attack_one = 1;
									monster[i].hp -= player[clientID].power;
								}
							}
						}
					}
					if(player[clientID].Chara_info == eater) { // eater の　飲み込む時の判定
						if(slime <= monster[i].Chara_info && monster[i].Chara_info <= lizard) {
							if(player[clientID].attack2 == 2) {
								if(monster[i].hp <= monster[i].max_hp / 5) { // 条件は体力が 1/5 以下

									if(player[clientID].direction == 0) {

										// モンスターのマスクの設定
										if(monster[i].Chara_info == slime) {
											monster_mask.x = monster[i].x + (monster[i].dst.w / 2);
											monster_mask.y = monster[i].y;
											monster_mask.w = monster[i].dst.w / 2;
											monster_mask.h = monster[i].dst.h;
										}
										else if(monster[i].Chara_info == lizard) {
											monster_mask.x = monster[i].x + (monster[i].dst.w / 2);
											monster_mask.y = monster[i].y;
											monster_mask.w = monster[i].dst.w / 2;
											monster_mask.h = monster[i].dst.h;
										}
										else if(monster[i].Chara_info == bat) {
											monster_mask.x = monster[i].x + (monster[i].dst.w / 2);
											monster_mask.y = monster[i].y;
											monster_mask.w = monster[i].dst.w / 2;
											monster_mask.h = monster[i].dst.h;
										}

										player_mask_attack.x = player[clientID].x + 40;
										player_mask_attack.y = player[clientID].y;
										player_mask_attack.w = player[clientID].dst.w;
										player_mask_attack.h = player[clientID].dst.h;

										if(SDL_HasIntersection(&monster_mask, &player_mask_attack)) {
											if(player[clientID].src_attack2.x == 240 || player[clientID].src_attack2.x == 320) {
												if(monster[i].Chara_info == slime) {
													if(player[clientID].mode == slime) {
														player[clientID].power += 3;
													}
													else {
														player[clientID].power = 8;
														player[clientID].mode = monster[i].Chara_info;
														player[clientID].judge_pic = 1;
													}
												}
												else if(monster[i].Chara_info == lizard) {
													if(player[clientID].mode == lizard) {
														player[clientID].power += 4;
													}
													else {
														player[clientID].power = 10;
														player[clientID].mode = monster[i].Chara_info;
														player[clientID].judge_pic = 1;
													}
												}
												monster[i].hp = 0;
											}
										}
									}
									else if(player[clientID].direction == 1) {

										// モンスターのマスクの設定
										if(monster[i].Chara_info == slime) {
											monster_mask.x = monster[i].x;
											monster_mask.y = monster[i].y;
											monster_mask.w = monster[i].dst.w / 2;
											monster_mask.h = monster[i].dst.h;
										}
										else if(monster[i].Chara_info == lizard) {
											monster_mask.x = monster[i].x;
											monster_mask.y = monster[i].y;
											monster_mask.w = monster[i].dst.w / 2;
											monster_mask.h = monster[i].dst.h;
										}
										else if(monster[i].Chara_info == bat) {
											monster_mask.x = monster[i].x;
											monster_mask.y = monster[i].y;
											monster_mask.w = monster[i].dst.w / 2;
											monster_mask.h = monster[i].dst.h;
										}

										player_mask_attack.x = player[clientID].x - 40;
										player_mask_attack.y = player[clientID].y;
										player_mask_attack.w = player[clientID].dst.w;
										player_mask_attack.h = player[clientID].dst.h;

										if(SDL_HasIntersection(&monster_mask, &player_mask_attack)) {
											if(player[clientID].src_attack2.x == 240 || player[clientID].src_attack2.x == 320) {
												if(monster[i].Chara_info == slime) {
													if(player[clientID].mode == slime) {
														player[clientID].power += 3;
													}
													else {
														player[clientID].power = 8;
														player[clientID].mode = monster[i].Chara_info;
														player[clientID].judge_pic = 1;
													}
												}
												else if(monster[i].Chara_info == lizard) {
													if(player[clientID].mode == lizard) {
														player[clientID].power += 4;
													}
													else {
														player[clientID].power = 10;
														player[clientID].mode = monster[i].Chara_info;
														player[clientID].judge_pic = 1;
													}
												}
												monster[i].hp = 0;
											}
										}
									}
								}
							}
						}
					}
				}

				else if(monster[i].Chara_info == dog || monster[i].Chara_info == golem) { // 犬 or ゴーレム
					// プレイヤーのマスク
					//SDL_Rect player_mask_down = {player[clientID].x + 2, player[clientID].y + player[cmonster[i].pattern3_attacklientID].dst.h - 5, Playerw - 4, 5};
					player_mask_down.x = player[clientID].x + 2;
					player_mask_down.y = player[clientID].y + player[clientID].dst.h - 5;
					player_mask_down.w = Playerw - 4;
					player_mask_down.h = 5;
					//SDL_Rect player_mask_left = {player[clientID].x, player[clientID].y + 2, 5, player[clientID].dst.h - 4};
					player_mask_left.x = player[clientID].x;
					player_mask_left.y = player[clientID].y + 2;
					player_mask_left.w = 5;
					player_mask_left.h = player[clientID].dst.h - 4;
					//SDL_Rect player_mask_up = {player[clientID].x + 2, player[clientID].y, Playerw - 4, 5};
					player_mask_up.x = player[clientID].x + 2;
					player_mask_up.y = player[clientID].y;
					player_mask_up.w = Playerw - 4;
					player_mask_up.h = 5;
					//SDL_Rect player_mask_right = {player[clientID].x + Playerw - 5, player[clientID].y + 2, 5, player[clientID].dst.h - 4};
					player_mask_right.x = player[clientID].x + Playerw - 5;
					player_mask_right.y = player[clientID].y + 2;
					player_mask_right.w = 5;
					player_mask_right.h = player[clientID].dst.h - 4;

					// プレイヤーの当たり判定用のマスク
					//SDL_Rect player_mask = {player[clientID].x, player[clientID].y, player[clientID].dst.h, player[clientID].dst.h};
					player_mask.x = player[clientID].x;
					player_mask.y = player[clientID].y;
					player_mask.w = player[clientID].dst.h;
					player_mask.h = player[clientID].dst.h;

					// モンスターのマスク
					//SDL_Rect monster_mask_down = {monster[i].x + 5, monster[i].y + monster[i].dst.h - 5, monster[i].dst.w - 10, 5};
					monster_mask_down.x = monster[i].x + 5;
					monster_mask_down.y = monster[i].y + monster[i].dst.h - 5;
					monster_mask_down.w = monster[i].dst.w - 10;
					monster_mask_down.h = 5;
					//SDL_Rect monster_mask_left = {monster[i].x, monster[i].y + 4, 5, monster[i].dst.h - 8};
					monster_mask_left.x = monster[i].x;
					monster_mask_left.y = monster[i].y + 4;
					monster_mask_left.w = 5;
					monster_mask_left.h = monster[i].dst.h - 8;
					//SDL_Rect monster_mask_up = {monster[i].x + 5, monster[i].y, monster[i].dst.w - 10, 5};
					monster_mask_up.x = monster[i].x + 5;
					monster_mask_up.y = monster[i].y;
					monster_mask_up.w = monster[i].dst.w - 10;
					monster_mask_up.h = 5;
					//SDL_Rect monster_mask_right = {monster[i].x + monster[i].dst.w - 5, monster[i].y + 4, 5, monster[i].dst.h - 8};
					monster_mask_right.x = monster[i].x + monster[i].dst.w - 5;
					monster_mask_right.y = monster[i].y + 4;
					monster_mask_right.w = 5;
					monster_mask_right.h = monster[i].dst.h - 8;
//printf("%d\n", monster_mask_left.x);
					// モンスターの攻撃の判定のマスク
					//SDL_Rect monster_hit_mask_left = {monster[i].x - 8, monster[i].y + 4, 8, monster[i].dst.h - 8};
					monster_hit_mask_left.x = monster[i].x - 8;
					monster_hit_mask_left.y = monster[i].y + 4;
					monster_hit_mask_left.w = 8;
					monster_hit_mask_left.h = monster[i].dst.h - 8;
					//SDL_Rect monster_hit_mask_right = {monster[i].x + monster[i].dst.h, monster[i].y + 4, 8, monster[i].dst.h - 8};
					monster_hit_mask_right.x = monster[i].x + monster[i].dst.w;
					monster_hit_mask_right.y = monster[i].y + 4;
					monster_hit_mask_right.w = 8;
					monster_hit_mask_right.h = monster[i].dst.h - 8;

					// プレイヤー右
					if(SDL_HasIntersection(&player_mask_right, &monster_mask_left)) {
						// モンスターとプレイヤーが当たった際にタゲを変更するための処理
						if(monster[i].tg != clientID) {
							if(monster[i].Chara_info == dog) {
								if(!(3 <= monster[i].other_pattern && monster[i].other_pattern <= 5)) {
									monster[i].tg = clientID;
									TargetInfo_command(clientID,i);
								}
							}
							else if(monster[i].Chara_info == golem) {
								monster[i].tg = clientID;
								TargetInfo_command(clientID,i);
							}
						}
						player[clientID].x -= 1;
						srcMap.x -= 1;
						if(srcMap.x < 0) {
							dstMap.x -= srcMap.x;
							srcMap.x = 0;
						}
						
						monster[i].x += 1;
						monster[i].dst.x += 1;

					}


					// プレイヤー左
					if(SDL_HasIntersection(&player_mask_left, &monster_mask_right)) {
						// モンスターとプレイヤーが当たった際にタゲを変更するための処理
						if(monster[i].tg != clientID) {
							if(monster[i].Chara_info == dog) {
								if(!(3 <= monster[i].other_pattern && monster[i].other_pattern <= 5)) {
									monster[i].tg = clientID;
									TargetInfo_command(clientID,i);
								}
							}
							else if(monster[i].Chara_info == golem) {
								monster[i].tg = clientID;
								TargetInfo_command(clientID,i);
							}
						}

						player[clientID].x += 1;
						srcMap.x += 1;

						if(dstMap.x > 0) {
							dstMap.x -= 1;
							srcMap.x -= 1;
							if(dstMap.x < 0)
								dstMap.x = 0;
						}

						monster[i].x -= 1;
						monster[i].dst.x -= 1;
						
					}

					// プレイヤー下
					if(SDL_HasIntersection(&player_mask_up, &monster_mask_down)) {

						// モンスターとプレイヤーが当たった際にタゲを変更するための処理
						if(monster[i].tg != clientID) {
							monster[i].tg = clientID;
							TargetInfo_command(clientID,i);
						}
	
						monster[i].y--;
						monster[i].dst.y--;

					}

					// プレイヤー上
					if(SDL_HasIntersection(&player_mask_down, &monster_mask_up)) {

						// モンスターとプレイヤーが当たった際にタゲを変更するための処理
						if(monster[i].tg != clientID) {
							monster[i].tg = clientID;
							TargetInfo_command(clientID,i);
						}
	
						player[clientID].y -= 1;
						srcMap.y -= 1;
						if(srcMap.y < 0) {
							srcMap.y = 0;
							dstMap.y += 1;
						}

						monster[i].y++;
						monster[i].dst.y++;
						player[clientID].fly = 2;
					}

					// モンスターの左側に対する攻撃の当たり判定
					if(SDL_HasIntersection(&player_mask, &monster_hit_mask_left)) {
						// モンスターからプレイヤーへのダメージ
						if(monster[i].Chara_info == dog && monster[i].direction == 1) {
							if(monster[i].src_attack1.x >= 96 * 2) {
								if(monster[i].attack_one == 0 && monster[i].attack1 == 1) {
									player[clientID].hp -= monster[i].power;
									monster[i].attack_one = 1;
								}
							}
						}
						else if(monster[i].Chara_info == golem) {
							if(monster[i].src_attack1.x >= 120 + 23) {
								if(monster[i].attack_one == 0 && monster[i].attack1 == 1) {
									player[clientID].hp -= monster[i].power;
									monster[i].attack_one = 1;
								}
							}
						}
					}

					// モンスターの右側に対する攻撃の当たり判定
					if(SDL_HasIntersection(&player_mask, &monster_hit_mask_right)) {
						// モンスターからプレイヤーへのダメージ
						if(monster[i].Chara_info == dog && monster[i].direction == 0) {
							if(monster[i].src_attack1.x >= 96 * 2) {
								if(monster[i].attack_one == 0 && monster[i].attack1 == 1) {
									player[clientID].hp -= monster[i].power;
									monster[i].attack_one = 1;
								}
							}
						}
						else if(monster[i].Chara_info == golem) {
							if(monster[i].src_attack1.x >= 120 + 23) {
								if(monster[i].attack_one == 0 && monster[i].attack1 == 1) {
									player[clientID].hp -= monster[i].power;
									monster[i].attack_one = 1;
								}
							}
						}
					}


					//SDL_Rect monster_mask;

					if(player[clientID].attack1 == 1 && monster[i].tg == clientID) { // 攻撃している時
						if(monster[i].Chara_info == dog || monster[i].Chara_info == golem) {
							monster_mask.x = monster[i].x;
							monster_mask.y = monster[i].y;
							monster_mask.w = monster[i].dst.w;
							monster_mask.h = monster[i].dst.h;
						}

						if(player[clientID].direction == 0) {
							//SDL_Rect player_mask_attack = {player[clientID].x + Playerw, player[clientID].y + 20, 15, 5};
							player_mask_attack.x = player[clientID].x + Playerw;
							player_mask_attack.y = player[clientID].y + 20;
							player_mask_attack.w = 15;
							player_mask_attack.h = 5;
							if(SDL_HasIntersection(&player_mask_attack, &monster_mask)) {
								if(player[clientID].attack_one == 0) {
									player[clientID].attack_one = 1;
									monster[i].hp -= player[clientID].power;
								}
							}
						}

						else {
							//SDL_Rect player_mask_attack = { player[clientID].x - 15, player[clientID].y + 20, 15, 5};
							player_mask_attack.x = player[clientID].x - 15;
							player_mask_attack.y = player[clientID].y + 20;
							player_mask_attack.w = 15;
							player_mask_attack.h = 5;
							if(SDL_HasIntersection(&player_mask_attack, &monster_mask)) {
								if(player[clientID].attack_one == 0) {
									player[clientID].attack_one = 1;
									monster[i].hp -= player[clientID].power;
								}
							}
						}
					}
				}
			}


/****************************************************************************************************************************/
// 斬撃 と 壁 or プレイヤー
			if(monster[i].Chara_info == dog && monster[i].tg == clientID) {
				for(j = 0; j < 5; j++) {
					if(monster[i].zangeki[j].hp > 0) {
// プレイヤー
						// 斬撃のマスクの設定
						zangeki_mask.x = monster[i].zangeki[j].x;
						zangeki_mask.y = monster[i].zangeki[j].y;
						zangeki_mask.w = monster[i].zangeki[j].dst.w;
						zangeki_mask.h = monster[i].zangeki[j].dst.h;

						if(monster[i].zangeki[j].hit == 0) {
						// プレイヤーのマスクの設定
							player_mask.x = player[clientID].x;
							player_mask.y = player[clientID].y;
							player_mask.w = player[clientID].dst.w;
							player_mask.h = player[clientID].dst.h;

							if(SDL_HasIntersection(&zangeki_mask, &player_mask)) {
								monster[i].zangeki[j].hit = 1;
								player[clientID].hp = player[clientID].hp - (monster[i].power - 5);
							}
						}

// 壁
						// 壁のマスクの設定
						Wall_mask.x = 0;
						Wall_mask.y = 0;
						Wall_mask.w = WALL_W;
						Wall_mask.h = 15 * WALL_H;

						if(SDL_HasIntersection(&zangeki_mask, &Wall_mask)) {
							monster[i].zangeki[j].hp = 0;
						}

						Wall_mask.x = 25 * WALL_W;

						if(SDL_HasIntersection(&zangeki_mask, &Wall_mask)) {
							monster[i].zangeki[j].hp = 0;
						}
					}
					else {
						monster[i].zangeki[j].hit = 0;
					}
				}
			}




/*****************************************************************************************************************************/
// 火の玉 と 壁 or プレイヤー
			if(monster[i].Chara_info == dog) {

				for(j = 12; j < 100; j++) {
					if(monster[i].fire[j].hp > 0) {
						if(monster[i].fire[j].x > 24 * WALL_W) {
							monster[i].fire[j].hp = 0;
						}
						if(monster[i].fire[j].x < WALL_W) {
							monster[i].fire[j].hp = 0;
						}
					}
				}

				if(monster[i].attack2 == 2) {
					monster[i].fire_num = FIRE_NUM;					

					for(j = 0; j < FIRE_NUM; j++) {
						if(monster[i].fire[j].hp <= 0) {
							monster[i].fire_num--;
						}
					}
	
					for(j = 0; j < FIRE_NUM; j++) {
						if(monster[i].fire[j].hp > 0) {
							//SDL_Rect fire_mask = {monster[i].fire[j].x, monster[i].fire[j].y, 20, 32};
							fire_mask.x = monster[i].fire[j].x;
							fire_mask.y = monster[i].fire[j].y;
							fire_mask.w = 20;
							fire_mask.h = 32;
							//SDL_Rect player_mask = {player[clientID].x, player[clientID].y, player[clientID].dst.w, player[clientID].dst.h};
							player_mask.x = player[clientID].x;
							player_mask.y = player[clientID].y;
							player_mask.w = player[clientID].dst.w;
							player_mask.h = player[clientID].dst.h;

							fire_x = monster[i].fire[j].x / WALL_W;
							fire_y = monster[i].fire[j].y / WALL_H;

// 壁の当たり判定はなし(火の玉)
							/*if(mapss[fire_y][fire_x] == 1) {
	
								Wall_mask.x = fire_x * 50;
								Wall_mask.y = fire_y * 50;
								Wall_mask.w = WALL_W;
								Wall_mask.h = WALL_H;
	
								if(SDL_HasIntersection(&Wall_mask, &fire_mask)) {
									monster[i].fire[j].hp = 0;
								}
	
							}
	
							if(mapss[fire_y][fire_x + 1] == 1) {
	
								Wall_mask.x = (fire_x + 1) * WALL_W;
								Wall_mask.y = fire_y * WALL_H;
								Wall_mask.w = WALL_W;
								Wall_mask.h = WALL_H;
	
								if(SDL_HasIntersection(&Wall_mask, &fire_mask)) {
									monster[i].fire[j].hp = 0;
	
								}
							}*/

							if(player[clientID].hp > 0) {
								if(SDL_HasIntersection(&player_mask, &fire_mask)) {
									monster[i].fire[j].hp = 0;
									player[clientID].hp -= monster[i].power2;
								}
							}
						}
					}
				}
			}



/*****************************************************************************************************************************/
// 特殊攻撃時の岩と壁 or プレイヤー

		if(monster[i].Chara_info == golem) {

			for(j = 0; j < 3; j++) {

				if(monster[i].rock[j].hp > 0) {
					// 岩のマスクの設定
					rock_mask.x = monster[i].rock[j].x;
					rock_mask.y = monster[i].rock[j].y;
					rock_mask.w = monster[i].rock[j].dst.w;
					rock_mask.h = monster[i].rock[j].dst.h;

					if(monster[i].rock[j].hit == 0) {
						// プレイヤーのマスクの設定
						player_mask.x = player[clientID].x;
						player_mask.y = player[clientID].y;
						player_mask.w = player[clientID].dst.w;
						player_mask.h = player[clientID].dst.h;

						if(SDL_HasIntersection(&player_mask, &rock_mask)) {
							monster[i].rock[j].hit = 1;
							player[clientID].hp -= monster[i].power2;
						}
					}
				

					// 壁
					rock_x = monster[i].rock[j].x / WALL_W;
					rock_y = monster[i].rock[j].y / WALL_H;

					if(mapss[rock_y][rock_x] == 1) {
						// 壁のマスクの設定
						Wall_mask.x = rock_x * WALL_W;
						Wall_mask.y = rock_y * WALL_H;
						Wall_mask.w = WALL_W;
						Wall_mask.h = WALL_H;

						if(SDL_HasIntersection(&rock_mask, &Wall_mask)) {
							if(monster[i].attack2 != 0) {
								monster[i].attack2 = 0;
							}
							monster[i].rock[j].hp = 0;
							monster[i].rock[j].dst.w = 40;
							monster[i].rock[j].dst.h = 40;
						}
					}

					if(mapss[rock_y][rock_x + 1] == 1) {
						// 壁のマスクの設定
						Wall_mask.x = (rock_x + 1) * WALL_W;
						Wall_mask.y = rock_y * WALL_H;
						Wall_mask.w = WALL_W;
						Wall_mask.h = WALL_H;

						if(SDL_HasIntersection(&rock_mask, &Wall_mask)) {
							if(monster[i].attack2 != 0) {
								monster[i].attack2 = 0;
							}
							monster[i].rock[j].hp = 0;
							monster[i].rock[j].dst.w = 40;
							monster[i].rock[j].dst.h = 40;
						}
					}
					if(j == 2) {
						if(mapss[rock_y + 1][rock_x] == 1) {
							// 壁のマスクの設定
							Wall_mask.x = rock_x * WALL_W;
							Wall_mask.y = (rock_y + 1) * WALL_H;
							Wall_mask.w = WALL_W;
							Wall_mask.h = WALL_H;

							if(SDL_HasIntersection(&rock_mask, &Wall_mask)) {
								if(monster[i].attack2 != 0) {
									monster[i].attack2 = 0;
								}
								monster[i].rock[j].hp = 0;
								monster[i].rock[j].dst.w = 40;
								monster[i].rock[j].dst.h = 40;
							}
						}
					}
					else {
						if(monster[i].attack_delay >= 700) {
							if(mapss[rock_y + 1][rock_x] == 1) {
								// 壁のマスクの設定
								Wall_mask.x = rock_x * WALL_W;
								Wall_mask.y = (rock_y + 1) * WALL_H;
								Wall_mask.w = WALL_W;
								Wall_mask.h = WALL_H;

								if(SDL_HasIntersection(&rock_mask, &Wall_mask)) {
									if(monster[i].attack2 != 0) {
										monster[i].attack2 = 0;
									}
									monster[i].rock[j].hp = 0;
									monster[i].rock[j].dst.w = 40;
									monster[i].rock[j].dst.h = 40;
								}
							}
						}
					}
				}
			}
		}
								


/******************************************************************************************************************************/
// 手裏剣,骨,魔法使いの炎,雷といろいろな当たり判定

			// モンスターと魔法使いの炎 or 雷
			if(monster[i].flag_byouga == 1 && player[clientID].flag_magic == 1) {
				if(player[clientID].Chara_info == witch && monster[i].tg == clientID) {
					monster[i].dst.x = monster[i].x - player[clientID].x + Playerx;
					monster[i].dst.y = monster[i].y - player[clientID].y + Playery;
					// モンスターの本体
					if(player[clientID].magic_mode == 0) { // 魔法使いの炎
						if(SDL_HasIntersection(&player[clientID].dst_weapon, &monster[i].dst)) {

							player[clientID].flag_magic = 0;
							monster[i].hp -= player[clientID].power2;

						}
						// 犬の炎
						if(monster[i].Chara_info == dog) {
							for(j = 0; j < FIRE_NUM; j++) {
								if(monster[i].fire[j].hp > 0) {

									//SDL_Rect fire_mask = {monster[i].fire[j].x - player[clientID].x + Playerx, monster[i].fire[j].y - player[clientID].y + Playery, 20, 32};
									fire_mask.x = monster[i].fire[j].x - player[clientID].x + Playerx;
									fire_mask.y = monster[i].fire[j].y - player[clientID].y + Playery;
									fire_mask.w = 20;
									fire_mask.h = 32;
									if(SDL_HasIntersection(&player[clientID].dst_weapon, &fire_mask)) {

										monster[i].fire[j].hp -= player[clientID].power2;
										player[clientID].flag_magic = 0;

									}
								}
							}
						}
						// ゴーレムの岩
						if(monster[i].Chara_info == golem) {
							for(j = 0; j < 3; j++) {
								if(monster[i].rock[j].hp > 0) {
									// 岩のマスクの設定
									rock_mask.x = monster[i].rock[j].x - player[clientID].x + Playerx;
									rock_mask.y = monster[i].rock[j].y - player[clientID].y + Playery;
									rock_mask.w = monster[i].rock[j].dst.w;
									rock_mask.h = monster[i].rock[j].dst.h;
									if(SDL_HasIntersection(&player[clientID].dst_weapon, &rock_mask)) {
										player[clientID].flag_magic = 0;
									}
								}
							}
						}
					}
					else { // 魔法使いの雷
						if(player[clientID].attack2_one == 0) {
							if(SDL_HasIntersection(&player[clientID].dst_weapon, &monster[i].dst)) {
								monster[i].hp -= player[clientID].power2;
								player[clientID].attack2_one = 1;
							}
							// 犬の炎
							if(monster[i].Chara_info == dog) {
								for(j = 0; j < FIRE_NUM; j++) {
									if(monster[i].fire[j].hp > 0) {

										//SDL_Rect fire_mask = {monster[i].fire[j].x - player[clientID].x + Playerx, monster[i].fire[j].y - player[clientID].y + Playery, 20, 32};
										fire_mask.x = monster[i].fire[j].x - player[clientID].x + Playerx;
										fire_mask.y = monster[i].fire[j].y - player[clientID].y + Playery;
										fire_mask.w = 20;
										fire_mask.h = 32;
										if(SDL_HasIntersection(&player[clientID].dst_weapon, &fire_mask)) {
											monster[i].fire[j].hp -= player[clientID].power2;
											player[clientID].attack2_one = 1;
										}
									}
								}
							}
							// ゴーレムの岩
							if(monster[i].Chara_info == golem) {
								for(j = 0; j < 3; j++) {
									if(monster[i].rock[j].hp > 0) {
										// 岩のマスクの設定
										rock_mask.x = monster[i].rock[j].x - player[clientID].x + Playerx;
										rock_mask.y = monster[i].rock[j].y - player[clientID].y + Playery;
										rock_mask.w = monster[i].rock[j].dst.w;
										rock_mask.h = monster[i].rock[j].dst.h;
										if(SDL_HasIntersection(&player[clientID].dst_weapon, &rock_mask)) {
											player[clientID].judge_weapon = 0;
											player[clientID].attack2_one = 1;
										}
									}
								}
							}
						}
					}
				}
			}
			// モンスターと  (手裏剣)
			if(monster[i].flag_byouga == 1 && player[clientID].judge_weapon == 1) {
				if(player[clientID].Chara_info == ninja && monster[i].tg == clientID) {
					monster[i].dst.x = monster[i].x - player[clientID].x + Playerx;
					monster[i].dst.y = monster[i].y - player[clientID].y + Playery;
					if(SDL_HasIntersection(&player[clientID].dst_weapon, &monster[i].dst)) {

						player[clientID].judge_weapon = 0;
						monster[i].hp -= player[clientID].power2;

					}
					// 犬の炎
					if(monster[i].Chara_info == dog) {
						for(j = 0; j < FIRE_NUM; j++) {
							if(monster[i].fire[j].hp > 0) {

								//SDL_Rect fire_mask = {monster[i].fire[j].x - player[clientID].x + Playerx, monster[i].fire[j].y - player[clientID].y + Playery, 20, 32};
								fire_mask.x = monster[i].fire[j].x - player[clientID].x + Playerx;
								fire_mask.y = monster[i].fire[j].y - player[clientID].y + Playery;
								fire_mask.w = 20;
								fire_mask.h = 32;
								if(SDL_HasIntersection(&player[clientID].dst_weapon, &fire_mask)) {

									monster[i].fire[j].hp -= player[clientID].power2;
									player[clientID].judge_weapon = 0;

								}
							}
						}
					}
					// ゴーレムの岩
					if(monster[i].Chara_info == golem) {
						for(j = 0; j < 3; j++) {
							if(monster[i].rock[j].hp > 0) {
								// 岩のマスクの設定
								rock_mask.x = monster[i].rock[j].x - player[clientID].x + Playerx;
								rock_mask.y = monster[i].rock[j].y - player[clientID].y + Playery;
								rock_mask.w = monster[i].rock[j].dst.w;
								rock_mask.h = monster[i].rock[j].dst.h;
								if(SDL_HasIntersection(&player[clientID].dst_weapon, &rock_mask)) {
									player[clientID].judge_weapon = 0;
								}
							}
						}
					}
				}
			}

			// モンスターと  (骨)
			if(monster[i].flag_byouga == 1) {
				if(player[clientID].Chara_info == skeleton && monster[i].tg == clientID) {
					monster[i].dst.x = monster[i].x - player[clientID].x + Playerx;
					monster[i].dst.y = monster[i].y - player[clientID].y + Playery;
					if(player[clientID].judge_weapon != 0) {
				
						if(SDL_HasIntersection(&player[clientID].dst_weapon, &monster[i].dst)) {

							player[clientID].judge_weapon = 0;
							monster[i].hp -= player[clientID].power2;
							player[clientID].distance_count_bonex = 0;

						}
						// 犬の炎
						if(monster[i].Chara_info == dog) {
							for(j = 0; j < FIRE_NUM; j++) {
								if(monster[i].fire[j].hp > 0) {
									//SDL_Rect fire_mask = {monster[i].fire[j].x - player[clientID].x + Playerx, monster[i].fire[j].y - player[clientID].y + Playery, 20, 32};
									fire_mask.x = monster[i].fire[j].x - player[clientID].x + Playerx;
									fire_mask.y = monster[i].fire[j].y - player[clientID].y + Playery;
									fire_mask.w = 20;
									fire_mask.h = 32;

									if(SDL_HasIntersection(&player[clientID].dst_weapon, &fire_mask)) {

										monster[i].fire[j].hp -= player[clientID].power2;
										player[clientID].judge_weapon = 0;
										player[clientID].distance_count_bonex = 0;

									}
								}
							}
						}
						// ゴーレムの岩
						if(monster[i].Chara_info == golem) {
							for(j = 0; j < 3; j++) {
								if(monster[i].rock[j].hp > 0) {
									// 岩のマスクの設定
									rock_mask.x = monster[i].rock[j].x - player[clientID].x + Playerx;
									rock_mask.y = monster[i].rock[j].y - player[clientID].y + Playery;
									rock_mask.w = monster[i].rock[j].dst.w;
									rock_mask.h = monster[i].rock[j].dst.h;
									if(SDL_HasIntersection(&player[clientID].dst_weapon, &rock_mask)) {
										player[clientID].judge_weapon = 0;
										player[clientID].distance_count_bonex = 0;
									}
								}
							}
						}
					}
				}
			}

			if(monster[i].Chara_info == golem) {
				monster[i].attack2_interval++;
				if(monster[i].attack2_interval > 4000) {
					monster[i].attack2_excute = 0;
				}
			}

/**************************************************************************************************************************
操作しているプレイヤー以外にタゲが向いている時の処理
***************************************************************************************************************************/

			if(monster[i].flag_byouga == 1 && monster[i].tg != NO_TARGET) {
				if(monster[i].tg != clientID) {

					// モンスターにダメージを与えた時の処理

					// 通常攻撃 のダメージ
					if(player[clientID].attack1 == 1) { // 攻撃している時
	
						if(monster[i].Chara_info == slime) {
							monster_mask.x = monster[i].x;
							monster_mask.y = monster[i].y;
							monster_mask.w = monster[i].dst.w;
							monster_mask.h = monster[i].dst.h;
						}
						else if(monster[i].Chara_info == lizard) {
							monster_mask.x = monster[i].x;
							monster_mask.y = monster[i].y;
							monster_mask.w = monster[i].dst.w;
							monster_mask.h = monster[i].dst.h;
						}
						else if(monster[i].Chara_info == bat) {
							monster_mask.x = monster[i].x;
							monster_mask.y = monster[i].y;
							monster_mask.w = monster[i].dst.w;
							monster_mask.h = monster[i].dst.h;
						}
						if(player[clientID].direction == 0) {
							//SDL_Rect player_mask_attack = {player[clientID].x + Playerw, player[clientID].y + 20, 15, 5};
							player_mask_attack.x = player[clientID].x + Playerw;
							player_mask_attack.y = player[clientID].y + 20;
							player_mask_attack.w = 15;
							player_mask_attack.h = 5;
							if(SDL_HasIntersection(&player_mask_attack, &monster_mask)) {
								if(player[clientID].attack_one == 0) {
									player[clientID].attack_one = 1;
									// ここでダメージを与えたことをサーバーに送る
									
								}
							}
						}
						else {
							//SDL_Rect player_mask_attack = { player[clientID].x - 15, player[clientID].y + 20, 15, 5};
							player_mask_attack.x = player[clientID].x - 15;
							player_mask_attack.y = player[clientID].y + 20;
							player_mask_attack.w = 15;
							player_mask_attack.h = 5;
							if(SDL_HasIntersection(&player_mask_attack, &monster_mask)) {
								if(player[clientID].attack_one == 0) {
									player[clientID].attack_one = 1;
									// ここでダメージを与えたことをサーバーに送る
									
								}
							}
						}
					}

					if(player[clientID].attack1 == 1) { // 攻撃している時
						if(monster[i].Chara_info == dog || monster[i].Chara_info == golem) {
							monster_mask.x = monster[i].x;
							monster_mask.y = monster[i].y;
							monster_mask.w = monster[i].dst.w;
							monster_mask.h = monster[i].dst.h;
						}

						if(player[clientID].direction == 0) {
							//SDL_Rect player_mask_attack = {player[clientID].x + Playerw, player[clientID].y + 20, 15, 5};
							player_mask_attack.x = player[clientID].x + Playerw;
							player_mask_attack.y = player[clientID].y + 20;
							player_mask_attack.w = 15;
							player_mask_attack.h = 5;
							if(SDL_HasIntersection(&player_mask_attack, &monster_mask)) {
								if(player[clientID].attack_one == 0) {
									player[clientID].attack_one = 1;
									// ここでダメージを与えたことをサーバーに送る
									
								}
							}
						}

						else {
							//SDL_Rect player_mask_attack = { player[clientID].x - 15, player[clientID].y + 20, 15, 5};
							player_mask_attack.x = player[clientID].x - 15;
							player_mask_attack.y = player[clientID].y + 20;
							player_mask_attack.w = 15;
							player_mask_attack.h = 5;
							if(SDL_HasIntersection(&player_mask_attack, &monster_mask)) {
								if(player[clientID].attack_one == 0) {
									player[clientID].attack_one = 1;
									// ここでダメージを与えたことをサーバーに送る
									
								}
							}
						}
					}


					




					// ninja の手裏剣に対して
					if(player[clientID].Chara_info == ninja) {
						monster[i].dst.x = monster[i].x - player[clientID].x + Playerx;
						monster[i].dst.y = monster[i].y - player[clientID].y + Playery;
						if(SDL_HasIntersection(&player[clientID].dst_weapon, &monster[i].dst)) {
							player[clientID].judge_weapon = 0;
							// ここで与えたダメージ分だけをサーバーに送る			
	
						}
						if(monster[i].Chara_info == dog) {
							for(j = 0; j < FIRE_NUM; j++) {
								if(monster[i].fire[j].hp > 0) {

									//SDL_Rect fire_mask = {monster[i].fire[j].x - player[clientID].x + Playerx, monster[i].fire[j].y - player[clientID].y + Playery, 20, 32};
									fire_mask.x = monster[i].fire[j].x - player[clientID].x + Playerx;
									fire_mask.y = monster[i].fire[j].y - player[clientID].y + Playery;
									fire_mask.w = 20;
									fire_mask.h = 32;
									if(SDL_HasIntersection(&player[clientID].dst_weapon, &fire_mask)) {
										player[clientID].judge_weapon = 0;
										// ここで与えたダメージ分だけをサーバーに送る
										
									}
								}
							}
						}
						else if(monster[i].Chara_info == golem) {
							for(j = 0; j < 3; j++) {
								if(monster[i].rock[j].hp > 0) {
									// 岩のマスクの設定
									rock_mask.x = monster[i].rock[j].x - player[clientID].x + Playerx;
									rock_mask.y = monster[i].rock[j].y - player[clientID].y + Playery;
									rock_mask.w = monster[i].rock[j].dst.w;
									rock_mask.h = monster[i].rock[j].dst.h;
									if(SDL_HasIntersection(&player[clientID].dst_weapon, &rock_mask)) {
										player[clientID].judge_weapon = 0;
									}
								}
							}
						}
					}
					// skeleton の骨に対して
					if(player[clientID].Chara_info == skeleton) {
						monster[i].dst.x = monster[i].x - player[clientID].x + Playerx;
						monster[i].dst.y = monster[i].y - player[clientID].y + Playery;
						if(player[clientID].judge_weapon != 0) {
							if(SDL_HasIntersection(&player[clientID].dst_weapon, &monster[i].dst)) {
								player[clientID].judge_weapon = 0;
								player[clientID].distance_count_bonex = 0;
								// ここでモンスターに与えた分のダメージだけサーバーに送る
								
							}
							// 犬の炎
							if(monster[i].Chara_info == dog) {
								for(j = 0; j < FIRE_NUM; j++) {
									if(monster[i].fire[j].hp > 0) {
										//SDL_Rect fire_mask = {monster[i].fire[j].x - player[clientID].x + Playerx, monster[i].fire[j].y - player[clientID].y + Playery, 20, 32};
										fire_mask.x = monster[i].fire[j].x - player[clientID].x + Playerx;
										fire_mask.y = monster[i].fire[j].y - player[clientID].y + Playery;
										fire_mask.w = 20;
										fire_mask.h = 32;

										if(SDL_HasIntersection(&player[clientID].dst_weapon, &fire_mask)) {
											player[clientID].judge_weapon = 0;
											player[clientID].distance_count_bonex = 0;
											// ここで炎に与えたダメージ分だけサーバに送る
											
										}
									}
								}
							}
							// ゴーレムの岩
							if(monster[i].Chara_info == golem) {
								for(j = 0; j < 3; j++) {
									if(monster[i].rock[j].hp > 0) {
										// 岩のマスクの設定
										rock_mask.x = monster[i].rock[j].x - player[clientID].x + Playerx;
										rock_mask.y = monster[i].rock[j].y - player[clientID].y + Playery;
										rock_mask.w = monster[i].rock[j].dst.w;
										rock_mask.h = monster[i].rock[j].dst.h;
										if(SDL_HasIntersection(&player[clientID].dst_weapon, &rock_mask)) {
											player[clientID].judge_weapon = 0;
											player[clientID].distance_count_bonex = 0;
										}
									}
								}
							}
						}
					}

					// 斬撃や炎に対するダメージ処理(ダメージを受けるのはプレイヤー)
					if(monster[i].Chara_info == dog) {
						for(j = 0; j < 5; j++) {
							if(monster[i].zangeki[j].hp > 0) {
								// 斬撃のマスクの設定
								zangeki_mask.x = monster[i].zangeki[j].x;
								zangeki_mask.y = monster[i].zangeki[j].y;
								zangeki_mask.w = monster[i].zangeki[j].dst.w;
								zangeki_mask.h = monster[i].zangeki[j].dst.h;
								if(monster[i].zangeki[j].hit == 0) {
									// プレイヤーのマスクの設定
									player_mask.x = player[clientID].x;
									player_mask.y = player[clientID].y;
									player_mask.w = player[clientID].dst.w;
									player_mask.h = player[clientID].dst.h;
									if(SDL_HasIntersection(&player_mask, &zangeki_mask)) {
										monster[i].zangeki[j].hit = 1;
										player[clientID].hp = player[clientID].hp - (monster[i].power - 5);
									}
								}
							}
						}
						for(j = 0; j < 20; j++) {
							if(monster[i].fire[j].hp > 0) {
								// 炎のマスクの設定
								fire_mask.x = monster[i].fire[j].x;
								fire_mask.y = monster[i].fire[j].y;
								fire_mask.w = monster[i].fire[j].dst.w;
								fire_mask.h = monster[i].fire[j].dst.h;
								if(player[clientID].hp > 0) {
									if(SDL_HasIntersection(&player_mask, &fire_mask)) {
										monster[i].fire[j].hp = 0;
										player[clientID].hp -= monster[i].power2;
										// ここでサーバーに炎の体力が0になったことを送る
										//mon_atk_info_command(atk_info, j, 3);
									}
								}
							}
						}
					}

					// 岩に対するダメージ処理
					if(monster[i].Chara_info == golem) {
						for(j = 0; j < 4; j++) {
							if(monster[i].rock[j].hp > 0) {
								// 岩のマスクの設定
								rock_mask.x = monster[i].rock[j].x;
								rock_mask.y = monster[i].rock[j].y;
								rock_mask.w = monster[i].rock[j].dst.w;
								rock_mask.h = monster[i].rock[j].dst.h;
								if(monster[i].rock[j].hit == 0) {
									// プレイヤーのマスクの設定
									player_mask.x = player[clientID].x;
									player_mask.y = player[clientID].y;
									player_mask.w = player[clientID].dst.w;
									player_mask.h = player[clientID].dst.h;
									if(SDL_HasIntersection(&player_mask, &rock_mask)) {
										monster[i].rock[j].hit = 1;
										player[clientID].hp -= monster[i].power2;
									}
								}
							}
						}
					}
				}
			}

/***************************************************************************************************************************
****************************************************************************************************************************
****************************************************************************************************************************/


			// 保険(モンスターの当たり判定がおかしくなったときにコアダンプしないために)
			if(monster[i].x < 0)
				monster[i].hp = 0;
			if(monster[i].x > 3100)
				monster[i].hp = 0;
			if(monster[i].y < 0)
				monster[i].hp = 0;
			if(monster[i].y > 2500)
				monster[i].hp = 0;

		}

		if(monster[i].tg==clientID){
			moninfo[i].xx=monster[i].x;
			moninfo[i].yy=monster[i].y;
			moninfo[i].hp=monster[i].hp;

			if(monster[i].direction==1){
				moninfo[i].direction=lleft;
			}
			else{
				moninfo[i].direction=rright;
			}	
			if(monster[i].attack1==1){
				moninfo[i].attack1=true;

			}
			else{
				moninfo[i].attack1=false;
			}
			if(monster[i].Chara_info == dog) {
				if(monster[i].attack2 == 2) {
					moninfo[i].attack2 = true;
				}
				else {
					moninfo[i].attack2 = false;
				}
			}
			else if(monster[i].Chara_info == golem) {
				
			}
			else {
				moninfo[i].attack2 = false;
			}
			if(slime <= monster[i].Chara_info && monster[i].Chara_info <= bat) {
				moninfo[i].pattern = 0;
			}
			else {
				if(0 <= monster[i].pattern && monster[i].pattern <= 2) {
					moninfo[i].pattern = 0;
				}
				else { // pattern 3, 4, 5(犬)
					moninfo[i].pattern = monster[i].pattern;
				}
			}

			moninfo_command(moninfo[i],i);
		}

		// 情報を送るのかについての判断
		if(monster[i].Chara_info == dog && monster[i].tg == clientID) {
			for(j = 0; j < 5; j++) {
				if(monster[i].zangeki[j].hp > 0) {
					monster[i].zangeki[j].flag_zangeki = 1;
				}
			}
			for(j = 0; j < 30; j++) {
				if(monster[i].fire[j].hp > 0) {
					monster[i].zangeki[j].flag_fire = 1;
				}
			}
		}
		else if(monster[i].Chara_info == golem && monster[i].tg == clientID) {
			for(j = 0; j < 4; j++) {
				if(monster[i].rock[j].hp > 0) {
					monster[i].rock[j].flag_rock = 1;
				}
			}
		}
		// 犬 と ゴーレムの特殊攻撃をサーバーに送る
		if(monster[i].Chara_info == dog && monster[i].tg == clientID) {
			for(j = 0; j < 5; j++) {
				if(monster[i].zangeki[j].flag_zangeki == 1) { // 斬撃(0)
					atk_info.xx = monster[i].zangeki[j].x;
					atk_info.yy = monster[i].zangeki[j].y;
					atk_info.dst_w = monster[i].zangeki[j].dst.w;
					atk_info.dst_h = monster[i].zangeki[j].dst.h;
					atk_info.hp = monster[i].zangeki[j].hp;
					atk_info.cid = i;
					if(monster[i].zangeki[j].direction == 0) {
						atk_info.direction = lleft;
					}
					else {
						atk_info.direction = rright;
					}
					mon_atk_info_command(atk_info, j, 0);
					if(monster[i].zangeki[j].hp == 100) {
						monster[i].zangeki[j].hp = 90;
					}
					if(monster[i].zangeki[j].hp == 0) {
						monster[i].zangeki[j].flag_zangeki = 0;
					}
				}
			}
			for(j = 0; j < 30; j++) {
				if(monster[i].fire[j].flag_fire == 1) { // 炎(1)
					atk_info.xx = monster[i].fire[j].x;
					atk_info.yy = monster[i].fire[j].y;
					atk_info.dst_w = monster[i].fire[j].dst.w;
					atk_info.dst_h = monster[i].fire[j].dst.h;
					atk_info.hp = monster[i].fire[j].hp;
					atk_info.direction = lleft;
					atk_info.cid = i;
					mon_atk_info_command(atk_info, j, 1);
					if(monster[i].fire[j].hp <= 0) {
						monster[i].zangeki[j].flag_fire = 0;
					}
				}
			}
		}
		else if(monster[i].Chara_info == golem && monster[i].tg == clientID) {
			for(j = 0; j < 4; j++) {
				if(monster[i].rock[j].flag_rock == 1) { // 岩(2)
					atk_info.xx = monster[i].rock[j].x;
					atk_info.yy = monster[i].rock[j].y;
					atk_info.dst_w = monster[i].rock[j].dst.w;
					atk_info.dst_h = monster[i].rock[j].dst.h;
					atk_info.hp = monster[i].rock[j].hp;
					atk_info.direction = lleft;
					atk_info.cid = i;
					mon_atk_info_command(atk_info, j, 2);
					if(monster[i].rock[j].hp == 40) {
						monster[i].rock[j].hp = 30;
					}
					if(monster[i].rock[j].hp == 0) {
						monster[i].rock[j].flag_rock = 0;
					}
				}
			}
		}

		// プレイヤーが死んだ際に自分に向いているtgをなくすための処理
		if(player[clientID].hp <= 0) {
			if(player[clientID].stts == 0) {
				player[clientID].stts = 1;
				player[clientID].hp = 0;
				
				for(j = 0; j < Monster_Num; j++) {
					if(monster[j].tg == clientID) {
						monster[j].tg=NO_TARGET;
						TargetInfo_command(NO_TARGET,j);
					}
				}
			}
		}

			


	}//iループ終了	

	// 壁 炎
	if(player[clientID].flag_magic == 1 && player[clientID].Chara_info == witch) {
		if(player[clientID].magic_mode == 0) {
			if(mapss[player[clientID].weapon_y / WALL_H][player[clientID].weapon_x / WALL_W] == 1) {
				player[clientID].flag_magic = 0;
			}
		}
	}
	// 壁(右はごまかす)  手裏剣
	if(player[clientID].judge_weapon == 1 && player[clientID].Chara_info == ninja) {
		if(mapss[player[clientID].weapon_y / WALL_H][player[clientID].weapon_x / WALL_W] == 1) {
			player[clientID].judge_weapon = 0;
			player[clientID].angle = 0;
		}

	}


	// 壁  骨
	if(player[clientID].Chara_info == skeleton) {
		if(player[clientID].judge_weapon == 1) {
			if(mapss[player[clientID].weapon_y / WALL_H][player[clientID].weapon_x / WALL_W] == 1) {
				/*if(player[clientID].distance_count_bonex < 20) {
					player[clientID].judge_weapon = 3;
					player[clientID].distance_count_bonex = 20;
					player[clientID].weapon_y = (player[clientID].weapon_y / WALL_H) * 50 + WALL_H + 1;
				}
				else {*/
					player[clientID].judge_weapon = 2;
					player[clientID].weapon_x = (player[clientID].weapon_x / WALL_W) * 50 + WALL_W + 1; 
				//}
				player[clientID].distance_count_bonex = 0;
				player[clientID].weapon_direction = 0;
			}
			if(mapss[player[clientID].weapon_y / WALL_H][(player[clientID].weapon_x / WALL_W) + 1] == 1) {
				//SDL_Rect wall_mask = {((player[clientID].weapon_x / WALL_W) + 1) * 50, (player[clientID].weapon_y / WALL_H) * 50, WALL_W, WALL_H};
				wall_mask.x = ((player[clientID].weapon_x / WALL_W) + 1) * 50;
				wall_mask.y = (player[clientID].weapon_y / WALL_H) * 50;
				wall_mask.w = WALL_W;
				wall_mask.h = WALL_H;

				//SDL_Rect bone_mask = {player[clientID].weapon_x, player[clientID].weapon_y, 20, 20};
				bone_mask.x = player[clientID].weapon_x;
				bone_mask.y = player[clientID].weapon_y;
				bone_mask.w = 20;
				bone_mask.h = 20;

				if(SDL_HasIntersection(&wall_mask, &bone_mask)) {
					/*if(player[clientID].distance_count_bonex < 20) {
						player[clientID].judge_weapon = 3;
						player[clientID].distance_count_bonex = 20;
						player[clientID].weapon_y = (player[clientID].weapon_y / WALL_H) * 50 + WALL_H;
					}
					else {*/
						player[clientID].judge_weapon = 2;
						player[clientID].weapon_x = ((player[clientID].weapon_x / WALL_W) + 1) * 50 - 21;
					//}
					player[clientID].distance_count_bonex = 0;
					player[clientID].weapon_direction = 1;
				}
			}
		}
		else if(player[clientID].judge_weapon == 2 || player[clientID].judge_weapon == 3) {
			if(mapss[player[clientID].weapon_y / WALL_H][player[clientID].weapon_x / WALL_W] == 1) {
				player[clientID].judge_weapon = 0;
				player[clientID].angle = 0;
				player[clientID].distance_count_bonex = 0;
			}
			if(mapss[player[clientID].weapon_y / WALL_H][(player[clientID].weapon_x / WALL_W) + 1] == 1) {
				//SDL_Rect wall_mask = {((player[clientID].weapon_x / WALL_W) + 1) * 50, (player[clientID].weapon_y / WALL_H) * 50, WALL_W, WALL_H};
				wall_mask.x = ((player[clientID].weapon_x / WALL_W) + 1) * 50;
				wall_mask.y = (player[clientID].weapon_y / WALL_H) * 50;
				wall_mask.w = WALL_W;
				wall_mask.h = WALL_H;

				//SDL_Rect bone_mask = {player[clientID].weapon_x, player[clientID].weapon_y, 20, 20};
				bone_mask.x = player[clientID].weapon_x;
				bone_mask.y = player[clientID].weapon_y;
				bone_mask.w = 20;
				bone_mask.h = 20;

				if(SDL_HasIntersection(&wall_mask, &bone_mask)) {
					player[clientID].judge_weapon = 0;
					player[clientID].angle = 0;
					player[clientID].distance_count_bonex = 0;
				}
			}
		}
	}


/****************************************************************************************************************************/
// 操作しているキャラのhpが0以下になった時の処理

	if(player[clientID].hp <= 0) {
		// 死んでいる（動けない)
		if(player[clientID].stts == 1) {
			info.stts=false;
			player[clientID].src.x = 0;
			player[clientID].src.y = 0;
			for(i = 0; i < Client_Num; i++) {
				if(i != clientID) {
	
					if(player[i].Chara_info != 4 && player[i].stts == 0) {

						player_distance_x = player[i].x - player[clientID].x;
						player_distance_y = player[i].y - player[clientID].y;

						if((-30 <= player_distance_x && player_distance_x <= player[clientID].dst.h + 30) && (-80 <= player_distance_y && player_distance_y <= 10)) { // 仲間のプレイヤーが近づいてくると復活する

							player[clientID].src.x = 0;
							player[clientID].src.y = 3;
							player[clientID].src.w = Playerw;
							player[clientID].src.h = Playerh;
							player[clientID].dst.h = Playerh;

							player[clientID].src_attack1.x = 0;
							player[clientID].src_attack1.y = 0;
							player[clientID].src_attack1.w = Playerw + 15;
							player[clientID].src_attack1.h = Playerh;

							player[clientID].dst_attack1.x = Playerx;
							player[clientID].dst_attack1.y = Playery;
							player[clientID].dst_attack1.w = Playerw + 15;
							player[clientID].dst_attack1.h = Playerh;

							player[clientID].src_attack2.x = 0;
							player[clientID].src_attack2.y = 0;
							player[clientID].src_attack2.w = Playerw;
							player[clientID].src_attack2.h = Playerh;

							player[clientID].dst_attack2.x = Playerx;
							player[clientID].dst_attack2.y = Playery;
							player[clientID].dst_attack2.w = Playerw;
							player[clientID].dst_attack2.h = Playerh;

							player[clientID].judge_weapon = 0;
							player[clientID].angle = 0;
							player[clientID].weapon_direction = 0;
							player[clientID].src_weapon.x = 10;
							player[clientID].src_weapon.y = 8;
							player[clientID].src_weapon.w = 20;
							player[clientID].src_weapon.h = 20;

							player[clientID].dst_weapon.w = 20;
							player[clientID].dst_weapon.h = 20;

							player[clientID].Chara_info = 4;
							player[clientID].hp = 100;
							player[clientID].power = 3;
							player[clientID].power2 = 5;

							player[clientID].attack_one = 0;
							player[clientID].attack2 = 0;
							player[clientID].stts = 0;

							info.stts=true;
						}
					}
				}
			}
		}
	}


/****************************************************************************************************************************/
//自分の操作しているキャラ以外が骸骨の死んでいる状態から生きている骸骨になる時
	for(i = 0; i < Client_Num; i++) {
		if(i != clientID) {
			if(player[i].prev_stts == 1 && player[i].stts == 0) {

				player[i].src.x = 0;
				player[i].src.y = 3;
				player[i].src.w = Playerw;
				player[i].src.h = Playerh;
				player[i].dst.h = Playerh;

				player[i].src_attack1.x = 0;
				player[i].src_attack1.y = 0;
				player[i].src_attack1.w = Playerw + 15;
				player[i].src_attack1.h = Playerh;

				player[i].dst_attack1.x = Playerx;
				player[i].dst_attack1.y = Playery;
				player[i].dst_attack1.w = Playerw + 15;
				player[i].dst_attack1.h = Playerh;

				player[i].src_attack2.x = 0;
				player[i].src_attack2.y = 0;
				player[i].src_attack2.w = Playerw;
				player[i].src_attack2.h = Playerh;

				player[i].dst_attack2.x = Playerx;
				player[i].dst_attack2.y = Playery;
				player[i].dst_attack2.w = Playerw;
				player[i].dst_attack2.h = Playerh;

				player[i].judge_weapon = 0;
				player[i].angle = 0;
				player[i].weapon_direction = 0;
				player[i].src_weapon.x = 10;
				player[i].src_weapon.y = 8;
				player[i].src_weapon.w = 20;
				player[i].src_weapon.h = 20;

				player[i].dst_weapon.w = 20;
				player[i].dst_weapon.h = 20;

				player[i].Chara_info = 4;
				player[i].max_hp = 100;
				player[i].power = 3;
				player[i].power2 = 5;

				player[i].attack_one = 0;
				player[i].attack2 = 0;
			}
			player[i].prev_stts = player[i].stts;
		}
	}

/**************************************************************************************************************************/

	// ゲームオーバーの判定
	alive_player = 0;
	for(i = 0; i < Client_Num; i++) {
		if((player[clientID].Chara_info == skeleton) || (player[clientID].hp <= 0)) {
			alive_player++;
		}
	}
	if(alive_player == Client_Num) {
		// 関数
		
	}


/***************************************************************************************************************************/
// 画像の貼り付け(処理)
		
		SDL_RenderCopy(renderer,texture,&(srcMap),&(dstMap));

		// eater の時の画像の切り替え
		if(player[clientID].Chara_info == eater) {
			if(player[clientID].judge_pic == 1) {
				SDL_DestroyTexture(texture_Player_attack1[3]);
				if(player[clientID].mode == slime) {
					texture_Player_attack1[3] = SDL_CreateTextureFromSurface(renderer, img_playerE_attack1_1);
				}
				else if(player[clientID].mode == lizard) {
					texture_Player_attack1[3] = SDL_CreateTextureFromSurface(renderer, img_playerE_attack1_2);
				}
				player[clientID].judge_pic = 0;
			}
		}



		// モンスターの貼り付け
		for(i = 0; i < Monster_Num; i++) {
			if((monster[i].flag_byouga == 1) && (monster[i].hp > 0)) {
				monster[i].dst.x = monster[i].x - player[clientID].x + Playerx;
				monster[i].dst.y = monster[i].y - player[clientID].y + Playery;
				if(monster[i].attack1 == 1) {
					monster[i].dst_attack1.x = monster[i].dst.x - 8;
					monster[i].dst_attack1.y = monster[i].dst.y;
					if(monster[i].Chara_info == golem) {
						monster[i].dst_attack1.x = monster[i].dst.x;
					}
				}
				if(monster[i].attack2 == 1) {
					monster[i].dst_attack2.x = monster[i].x - player[clientID].x + Playerx;
					monster[i].dst_attack2.y = monster[i].y - player[clientID].y + Playery;
				}
				if(slime <= monster[i].Chara_info && monster[i].Chara_info <= bat) {
					if(monster[i].direction == 0) {
						if(monster[i].attack1 == 1) {
							monster[i].dst_attack1.x = monster[i].dst.x;
							monster[i].dst_attack1.y = monster[i].dst.y;
							SDL_RenderCopy(renderer,texture_monster_attack[monster[i].Chara_info - 5], &(monster[i].src_attack1), &(monster[i].dst_attack1));
						}
						else {
							SDL_RenderCopy(renderer,texture_monster[monster[i].Chara_info - 5], &(monster[i].src), &(monster[i].dst));
						}
					}
					else if(monster[i].direction == 1) {
						if(monster[i].attack1 == 1) {
							monster[i].dst_attack1.x = monster[i].dst.x;
							monster[i].dst_attack1.y = monster[i].dst.y;
							if(monster[i].Chara_info == lizard) {
								monster[i].dst_attack1.x -= 15;
							}
							SDL_RenderCopyEx(renderer, texture_monster_attack[monster[i].Chara_info - 5], &(monster[i].src_attack1), &(monster[i].dst_attack1), 0, NULL, SDL_FLIP_HORIZONTAL);
						}
						else {
							SDL_RenderCopyEx(renderer, texture_monster[monster[i].Chara_info - 5], &(monster[i].src), &(monster[i].dst), 0, NULL, SDL_FLIP_HORIZONTAL);
						}
					}
				}
				// 犬
				else if(monster[i].Chara_info == dog) {
					if(monster[i].direction == 1) {
						if(monster[i].attack2 == 1) {
							SDL_RenderCopy(renderer,texture_Bossmonster_attack2[monster[i].Chara_info - dog], &(monster[i].src_attack2), &(monster[i].dst_attack2));
						}
						else if(monster[i].attack1 == 1) {
							SDL_RenderCopy(renderer,texture_Bossmonster_attack1[monster[i].Chara_info - dog], &(monster[i].src_attack1), &(monster[i].dst_attack1));
						}
						else {
							SDL_RenderCopy(renderer,texture_Bossmonster[monster[i].Chara_info - dog], &(monster[i].src), &(monster[i].dst));
						}
					}
					else if(monster[i].direction == 0) {
						if(monster[i].attack2 == 1) {
							SDL_RenderCopyEx(renderer, texture_Bossmonster_attack2[monster[i].Chara_info - dog], &(monster[i].src_attack2), &(monster[i].dst_attack2), 0, NULL, SDL_FLIP_HORIZONTAL);
						}
						else if(monster[i].attack1 == 1) {
							SDL_RenderCopyEx(renderer, texture_Bossmonster_attack1[monster[i].Chara_info - dog], &(monster[i].src_attack1), &(monster[i].dst_attack1), 0, NULL, SDL_FLIP_HORIZONTAL);
						}
						else {
							SDL_RenderCopyEx(renderer, texture_Bossmonster[monster[i].Chara_info - dog], &(monster[i].src), &(monster[i].dst), 0, NULL, SDL_FLIP_HORIZONTAL);
						}
					}

					/*if(monster[i].attack2 == 2) { // 火の玉の描画
						for(j = 0; j < 20; j++) {
							if(monster[i].fire[j].hp > 0) {
								monster[i].fire[j].dst.x = monster[i].fire[j].x - player[clientID].x + Playerx;
								monster[i].fire[j].dst.y = monster[i].fire[j].y - player[clientID].y + Playery;
								SDL_RenderCopy(renderer,texture_Bossmonster_weapon[monster[i].Chara_info - dog], &(monster[i].fire[j].src), &(monster[i].fire[j].dst));
							}
						}
					}*/
				}
				// ゴーレム
				else if(monster[i].Chara_info == golem) {
					if(monster[i].rock[3].hp <= 0) {
						if(monster[i].direction == 1) {
							if(monster[i].attack2 == 1 || monster[i].attack2 == 2) {
								monster[i].dst_attack2.x = monster[i].x - player[clientID].x + Playerx;
								monster[i].dst_attack2.y = monster[i].y - player[clientID].y + Playery;
								SDL_RenderCopy(renderer,texture_Bossmonster_attack2[monster[i].Chara_info - dog], &(monster[i].src_attack2), &(monster[i].dst_attack2));
							}
							else if(monster[i].attack1 == 1 || monster[i].attack1 == 2) {
								if(monster[i].attack1 == 2) {
									monster[i].dst_attack1.x = monster[i].dst.x;
									monster[i].dst_attack1.y = monster[i].dst.y;
								}
								SDL_RenderCopy(renderer,texture_Bossmonster_attack1[monster[i].Chara_info - dog], &(monster[i].src_attack1), &(monster[i].dst_attack1));
							}
							else {
								SDL_RenderCopy(renderer,texture_Bossmonster[monster[i].Chara_info - dog], &(monster[i].src), &(monster[i].dst));
							}
						}
						else if(monster[i].direction == 0) {
							if(monster[i].attack2 == 1 || monster[i].attack2 == 2) {
								monster[i].dst_attack2.x = monster[i].x - player[clientID].x + Playerx;
								monster[i].dst_attack2.y = monster[i].y - player[clientID].y + Playery;
								SDL_RenderCopyEx(renderer, texture_Bossmonster_attack2[monster[i].Chara_info - dog], &(monster[i].src_attack2), &(monster[i].dst_attack2), 0, NULL, SDL_FLIP_HORIZONTAL);
							}
							else if(monster[i].attack1 == 1 || monster[i].attack1 == 2) {
								if(monster[i].attack1 == 2) {
									monster[i].dst_attack1.x = monster[i].dst.x;
									monster[i].dst_attack1.y = monster[i].dst.y;
								}
								SDL_RenderCopyEx(renderer, texture_Bossmonster_attack1[monster[i].Chara_info - dog], &(monster[i].src_attack1), &(monster[i].dst_attack1), 0, NULL, SDL_FLIP_HORIZONTAL);
							}
							else {
								SDL_RenderCopyEx(renderer, texture_Bossmonster[monster[i].Chara_info - dog], &(monster[i].src), &(monster[i].dst), 0, NULL, SDL_FLIP_HORIZONTAL);
							}
						}
					}
				}
			}
			if(monster[i].hp > 0) {
				if(monster[i].Chara_info == dog) {
					// 斬撃の描画
					for(j = 0; j < 5; j++) {
						if(monster[i].zangeki[j].hp > 0) {
							monster[i].zangeki[j].dst.x = monster[i].zangeki[j].x - player[clientID].x + Playerx;
							monster[i].zangeki[j].dst.y = monster[i].zangeki[j].y - player[clientID].y + Playery;
							if(monster[i].zangeki[j].direction == 0) {
								SDL_RenderCopyEx(renderer, texture_Bossmonster_weapon2[monster[i].Chara_info - dog], &(monster[i].zangeki[j].src), &(monster[i].zangeki[j].dst), 0, NULL, SDL_FLIP_HORIZONTAL);
							}
							else {
								SDL_RenderCopy(renderer,texture_Bossmonster_weapon2[monster[i].Chara_info - dog], &(monster[i].zangeki[j].src), &(monster[i].zangeki[j].dst));
							}
						}
					}
					// 炎の描画
					for(j = 0; j < 100; j++) {
						if(monster[i].fire[j].hp > 0) {
							monster[i].fire[j].dst.x = monster[i].fire[j].x - player[clientID].x + Playerx;
							monster[i].fire[j].dst.y = monster[i].fire[j].y - player[clientID].y + Playery;
							SDL_RenderCopy(renderer,texture_Bossmonster_weapon[monster[i].Chara_info - dog], &(monster[i].fire[j].src), &(monster[i].fire[j].dst));
						}
					}
				}

				else if(monster[i].Chara_info == golem) {
					// 岩
					if(monster[i].Chara_info == golem) {
						for(j = 0; j < 4; j++) {
							if(monster[i].rock[j].hp > 0) {
								monster[i].rock[j].dst.x = monster[i].rock[j].x - player[clientID].x + Playerx;
								monster[i].rock[j].dst.y = monster[i].rock[j].y - player[clientID].y + Playery;
								if(j == 3) {
									monster[i].rock[j].dst.x = monster[i].x - player[clientID].x + Playerx;
									monster[i].rock[j].dst.y = monster[i].y - player[clientID].y + Playery;
								}
								if(0 <= j && j <= 2) {
									SDL_RenderCopy(renderer,texture_Bossmonster_weapon[monster[i].Chara_info - dog], &(monster[i].rock[j].src), &(monster[i].rock[j].dst));
								}
								else {
									SDL_RenderCopyEx(renderer, texture_Bossmonster_weapon[monster[i].Chara_info - dog], &(monster[i].rock[j].src), &(monster[i].rock[j].dst), monster[i].angle, NULL, SDL_FLIP_HORIZONTAL);
								}
							}
						}
					}
				}
			}
		}
		


/*****************************************************************************************************************************/
// 操作していないキャラのsrcの計算( 通常攻撃 と 特殊攻撃 )

	for(i = 0; i < Client_Num; i++) {
		if(i != clientID) {
			if(player[i].attack1 == 0) { // 通常攻撃
				player[i].attack1_count = 0;
				player[i].src_attack1.x = 0;
			}
			else {
				player[i].attack1_count++;
				if(player[i].attack1_count % 120 == 0) {
					if(player[i].Chara_info == 0) {
						player[i].src_attack1.x = 56;
					}
					else if(player[i].Chara_info == 1) {
						player[i].src_attack1.x = 40;
					}
					else if(player[i].Chara_info == 2) {
						player[i].src_attack1.x = 80;
					}
					else if(player[i].Chara_info == 4) {
						player[i].src_attack1.x = 80;
					}
				}
			}

			if(player[i].attack2 != 0) { // 特殊攻撃
				if(player[i].Chara_info == 2) { // witch
					if(player[i].attack2 == 1) {
						player[i].src_attack2.x = 0;
					}
					else if(player[i].attack2 == 3) {
						player[i].src_attack2.x = 60;
					}
				}
				else { // witch or skeleton
					if(player[i].attack2 == 1) {
						player[i].src_attack2.x = 0;
					}
					else if(player[i].attack2 == 2) {
						player[i].src_attack2.x = 40;
					}
				}
			}
		}
	}





/*****************************************************************************************************************************/





		// プレイヤーの貼り付け(操作していないキャラのみ)
		for(i = 0; i < num; i++) {
			if(i != clientID) {

				player[i].dst.x = player[i].x - player[clientID].x + Playerx;
				player[i].dst.y = player[i].y - player[clientID].y + Playery;

				if(player[i].x != player[i].prev_x) { // 動いている時
					player[i].judge_stop = 0;
					player[i].stop_count = 0;
					if(loop_count % 10 == 0) {
						player[i].src.x += Playerw;
					
						if(player[i].Chara_info == knite) { // knite
							if(player[i].src.x == Playerw * 2) {
								player[i].src.x = 0;
							}
						}
						else if(player[i].Chara_info == witch) { // witch
							if(player[i].src.x == Playerw * 4 + 5) {
								player[i].src.x = 5;
							}
						}
						else if(player[i].Chara_info == ninja) { // Ninja
							if(player[i].src.x == Playerw * 4) {
								player[i].src.x = 0;
							}
						}
						else if(player[i].Chara_info == eater) { // eater
							if(player[i].src.x == Playerw * 4) {
								player[i].src.x = 0;
							}
						}
						else if(player[i].Chara_info == skeleton) { // skeleton
							if(player[i].src.x == Playerw * 4) {
								player[i].src.x = 0;
							}
						}
					}
				}

				/*else { // 動いていない時
					player[i].stop_count++;
					if(player[i].stop_count > 10) {
						player[i].judge_stop = 1;
					}
				}*/



				if(player[i].stts == 1) {
					player[i].src.x=0;
					SDL_RenderCopy(renderer,texture_Player_death,&player[i].src,&player[i].dst);
				}
				else if(player[i].judge_ladder == 1) {
					SDL_RenderCopy(renderer,texture_Player_back[player[i].Chara_info],&player[i].src_ladder,&player[i].dst);
				}
				else if(player[i].judge_stop == 1 &&  player[i].attack1 == 0 && player[i].attack2 == 0) {
					player[i].src.x = 0;
					if(player[i].Chara_info == witch) {
						player[i].src.x = 5;
					}
					if(player[i].direction == 0) {
						SDL_RenderCopy(renderer,texture_Player_stand[player[i].Chara_info],&player[i].src,&player[i].dst);
					}
					else {
						SDL_RenderCopyEx(renderer, texture_Player_stand[player[i].Chara_info], &player[i].src, &player[i].dst, 0, NULL, SDL_FLIP_HORIZONTAL);
					}
				}
				
				else if(player[i].direction == 0 && player[i].attack1 == 0 && player[i].attack2 == 0) { // プレイヤー(右向き)
					SDL_RenderCopy(renderer,texture_Player[player[i].Chara_info],&player[i].src,&player[i].dst);
				}
				else if(player[i].direction == 1 && player[i].attack1 == 0 && player[i].attack2 == 0) {  // プレイヤー(左向き)
					SDL_RenderCopyEx(renderer, texture_Player[player[i].Chara_info], &player[i].src, &player[i].dst, 0, NULL, SDL_FLIP_HORIZONTAL);
				}

				else if(player[i].attack1 != 0) { // 攻撃のときの描画
					if(player[i].direction == 0) {
						player[i].dst_attack1.x = player[i].dst.x;
						player[i].dst_attack1.x = player[i].dst.x + 5;
						player[i].dst_attack1.y = player[i].dst.y;

						SDL_RenderCopy(renderer,texture_Player_attack1[player[i].Chara_info],&player[i].src_attack1,&player[i].dst_attack1);
					}
					else {
						player[i].dst_attack1.x = player[i].dst.x;
						player[i].dst_attack1.x = player[i].dst.x - 15;
						player[i].dst_attack1.y = player[i].dst.y;

						SDL_RenderCopyEx(renderer, texture_Player_attack1[player[i].Chara_info], &player[i].src_attack1, &player[i].dst_attack1, 0, NULL, SDL_FLIP_HORIZONTAL);
					}
				}

				else if(player[i].attack2 != 0) { // 特殊攻撃のときの描画
					player[i].dst_attack2.x = player[i].x - player[clientID].x + Playerx;
					player[i].dst_attack2.y = player[i].y - player[clientID].y + Playery;
					player[i].src_attack2.x = 0;
					player[i].src_attack2.w = 40;
					player[i].dst_attack2.w = 40;
					if(player[i].attack2 == 3) {
						if(player[i].Chara_info == witch) {
							player[i].src_attack2.x = 60;
							player[i].src_attack2.w = 60;
							player[i].dst_attack2.w = 60;
						}
						else if(player[i].Chara_info == ninja) {
							player[i].src_attack2.x = 40;
						}
					}
					if(player[i].direction == 0) {
						SDL_RenderCopy(renderer,texture_Player_attack2[player[i].Chara_info],&player[i].src_attack2,&player[i].dst_attack2);
					}
					else {
						SDL_RenderCopyEx(renderer, texture_Player_attack2[player[i].Chara_info], &player[i].src_attack2, &player[i].dst_attack2, 0, NULL, SDL_FLIP_HORIZONTAL);
					}
				}

				// 手裏剣の描画
				if(player[i].Chara_info == ninja) {
					if(player[i].judge_weapon == 1) {
						SDL_RenderCopyEx(renderer, texture_Player_weapon[player[i].Chara_info], &player[i].src_weapon, &player[i].dst_weapon, player[i].angle, NULL, SDL_FLIP_NONE);
					}
				}

				// 骨の描画
				if(player[i].Chara_info == skeleton) {
					if(player[i].judge_weapon != 0) {
						SDL_RenderCopyEx(renderer, texture_Player_weapon[player[i].Chara_info], &player[i].src_weapon, &player[i].dst_weapon, player[i].angle, NULL, SDL_FLIP_NONE);
					}
				}
			}
			player[i].prev_x = player[i].x;
			player[i].prev_y = player[i].y;	
		}














		// プレイヤーの貼り付け(操作しているキャラのみ)
		// 死んでいる時
		if(player[clientID].stts == 1) {
			SDL_RenderCopy(renderer,texture_Player_death,&player[clientID].src,&player[clientID].dst);
		}
		else if(player[clientID].judge_ladder == 1) {
			/*if(player[clientID].Chara_info == witch || player[clientID].Chara_info == ninja || player[clientID].Chara_info == eater || player[clientID].Chara_info == skeleton) {*/
				SDL_RenderCopy(renderer,texture_Player_back[player[clientID].Chara_info],&player[clientID].src_ladder,&player[clientID].dst);
			//}
		}

		// 止まっている時
		else if((stick_l == 0) && (stick_r == 0) && /*((player[clientID].Chara_info == witch) || (player[clientID].Chara_info == ninja) || (player[clientID].Chara_info == skeleton)) &&*/ (player[clientID].attack1 == 0) && (player[clientID].attack2 == 0) && (player[clientID].fly == 2)) {
			player[clientID].src.x = 0;

			if(player[clientID].Chara_info == witch)
				player[clientID].src.x = 5;

			if(player[clientID].direction == 0) {
				if(!(player[clientID].Chara_info == eater || player[clientID].Chara_info == knite)) {
					SDL_RenderCopy(renderer,texture_Player_stand[player[clientID].Chara_info],&player[clientID].src,&player[clientID].dst);
				}
				else {
					SDL_RenderCopy(renderer,texture_Player[player[clientID].Chara_info],&player[clientID].src,&player[clientID].dst);
				}
			}
			else {
				if(!(player[clientID].Chara_info == eater || player[clientID].Chara_info == knite)) {
					SDL_RenderCopyEx(renderer, texture_Player_stand[player[clientID].Chara_info], &player[clientID].src, &player[clientID].dst, 0, NULL, SDL_FLIP_HORIZONTAL);
				}
				else {
					SDL_RenderCopyEx(renderer, texture_Player[player[clientID].Chara_info], &player[clientID].src, &player[clientID].dst, 0, NULL, SDL_FLIP_HORIZONTAL);
				}
			}
		}

		// 動いている時
		else if((player[clientID].direction == 0) && (player[clientID].attack1 == 0) && (player[clientID].attack2 == 0)) { // プレイヤー(右向き)
			//info.direction=rright;
			SDL_RenderCopy(renderer,texture_Player[player[clientID].Chara_info],&player[clientID].src,&player[clientID].dst);
		}
		else if((player[clientID].direction == 1) && (player[clientID].attack1 == 0) && (player[clientID].attack2 == 0)) {  // プレイヤー(左向き)
			//info.direction=lleft;
			SDL_RenderCopyEx(renderer, texture_Player[player[clientID].Chara_info], &player[clientID].src, &player[clientID].dst, 0, NULL, SDL_FLIP_HORIZONTAL);
		}

		else if(player[clientID].attack2 != 0) { // 特殊攻撃のときの描画
			if(player[clientID].direction == 0) {
				SDL_RenderCopy(renderer,texture_Player_attack2[player[clientID].Chara_info],&player[clientID].src_attack2,&player[clientID].dst_attack2);
			}
			else {
				if(player[clientID].Chara_info == eater) {
					player[clientID].dst_attack2.x -= 40;
					SDL_RenderCopyEx(renderer, texture_Player_attack2[player[clientID].Chara_info], &player[clientID].src_attack2, &player[clientID].dst_attack2, 0, NULL, SDL_FLIP_HORIZONTAL);
					player[clientID].dst_attack2.x += 40;
				}
				else {
					SDL_RenderCopyEx(renderer, texture_Player_attack2[player[clientID].Chara_info], &player[clientID].src_attack2, &player[clientID].dst_attack2, 0, NULL, SDL_FLIP_HORIZONTAL);
				}
			}
		}


		else if(player[clientID].attack1 != 0) { // 通常攻撃のときの描画
			info.attack1=true;
			if(player[clientID].direction == 0) {
		
				player[clientID].dst_attack1.x = Playerx;
				player[clientID].dst_attack1.x = Playerx + 5;
				SDL_RenderCopy(renderer,texture_Player_attack1[player[clientID].Chara_info],&player[clientID].src_attack1,&player[clientID].dst_attack1);
			}
			else {
				player[clientID].dst_attack1.x = Playerx;
				player[clientID].dst_attack1.x = player[clientID].dst_attack1.x - 15;
				SDL_RenderCopyEx(renderer, texture_Player_attack1[player[clientID].Chara_info], &player[clientID].src_attack1, &player[clientID].dst_attack1, 0, NULL, SDL_FLIP_HORIZONTAL);
			}
		}

		// 魔法の描画
		if(player[clientID].Chara_info == witch) {
			if(player[clientID].flag_magic == 1) {
				player[clientID].dst_weapon.x = player[clientID].weapon_x - player[clientID].x + Playerx;
				player[clientID].dst_weapon.y = player[clientID].weapon_y - player[clientID].y + Playery;
				if(player[clientID].direction == 0) {
					SDL_RenderCopyEx(renderer, texture_magic[player[clientID].magic_mode], &player[clientID].src_weapon, &player[clientID].dst_weapon, 0, NULL, SDL_FLIP_NONE);
				}
				else {
					SDL_RenderCopyEx(renderer, texture_magic[player[clientID].magic_mode], &player[clientID].src_weapon, &player[clientID].dst_weapon, 180, NULL, SDL_FLIP_NONE);
				}
			}
		}

		// 手裏剣の描画
		if(player[clientID].Chara_info == ninja) {
			if(player[clientID].judge_weapon == 1) {
				SDL_RenderCopyEx(renderer, texture_Player_weapon[player[clientID].Chara_info], &player[clientID].src_weapon, &player[clientID].dst_weapon, player[clientID].angle, NULL, SDL_FLIP_NONE);
			}
		}

		// 骨の描画
		if(player[clientID].Chara_info == skeleton) {
			if(player[clientID].judge_weapon != 0) {
				SDL_RenderCopyEx(renderer, texture_Player_weapon[player[clientID].Chara_info], &player[clientID].src_weapon, &player[clientID].dst_weapon, player[clientID].angle, NULL, SDL_FLIP_NONE);
			}
		}

// hpの表示
		// 上の部分を黒く塗りつぶしている

		//SDL_Rect rectangle_rect = {0, 0, 1000, 70};
		rectangle_rect.x = 0;
		rectangle_rect.y = 0;
		rectangle_rect.w = 1000;
		rectangle_rect.h = 70;
		SDL_RenderFillRect(renderer, &rectangle_rect);

		SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // 青に設定している
		//SDL_Rect rectangle_dst11 = {5, 15, 200, 20}; // 枠組み
		rectangle_dst11.x = 5;
		rectangle_dst11.y = 15;
		rectangle_dst11.w = 200;
		rectangle_dst11.h = 20;
		//SDL_Rect rectangle_dst12 = {4, 35, 201, 30};
		rectangle_dst12.x = 4;
		rectangle_dst12.y = 35;
		rectangle_dst12.w = 201;
		rectangle_dst12.h = 30;
		SDL_RenderDrawRect(renderer, &rectangle_dst11);
		SDL_RenderDrawRect(renderer, &rectangle_dst12);

		sprintf(player_hp_str[clientID], "%d / %d", player[clientID].hp, player[clientID].max_hp);
		SDL_RenderCopy(renderer, texture_name[clientID], &name_src1, &name_dst1);

		if(player[clientID].Chara_info == witch) { // hpの最大値が他のキャラとは違うため(魔法使い)
			if(player[clientID].hp > 0) {
				for(i = 0; i < player[clientID].hp; i++) {
					SDL_SetRenderDrawColor(renderer, 255, 123, 10, 255); // に設定している
					if(i < 40) {
						//SDL_Rect rectangle_dst13 = {5 + i * 3, 35, 3, 30};
						rectangle_dst13.x = 5 + i * 3;
						rectangle_dst13.y = 35;
						rectangle_dst13.w = 3;
						rectangle_dst13.h = 30;
						SDL_RenderFillRect(renderer, &rectangle_dst13);
					}
					else {
						//SDL_Rect rectangle_dst13 = {120 + (i - 39) * 4, 35, 4, 30};
						rectangle_dst13.x = 120 + (i - 39) * 4;
						rectangle_dst13.y = 35;
						rectangle_dst13.w = 4;
						rectangle_dst13.h = 30;
						SDL_RenderFillRect(renderer, &rectangle_dst13);
					}
				}
			}
		}
		else { // 魔法使い以外
			if(player[clientID].hp > 0) {
				for(i = 0; i < player[clientID].hp; i++) {
					SDL_SetRenderDrawColor(renderer, 255, 123, 10, 255); // に設定している
					//SDL_Rect rectangle_dst13 = {5 + i * 2, 35, 2, 30};
					rectangle_dst13.x = 5 + i * 2;
					rectangle_dst13.y = 35;
					rectangle_dst13.w = 2;
					rectangle_dst13.h = 30;
					SDL_RenderFillRect(renderer, &rectangle_dst13);
				}
			}
		}

		strings_hp = TTF_RenderUTF8_Blended(ttf[1], player_hp_str[clientID], white);
		texture_hp[clientID] = SDL_CreateTextureFromSurface(renderer, strings_hp);
		//SDL_Rect hp_src1 = {0, 0, strings_hp->w, strings_hp->h};
		hp_src1.x = 0;
		hp_src1.y = 0;
		hp_src1.w = strings_hp->w;
		hp_src1.h = strings_hp->h;
		//SDL_Rect hp_dst1 = {70, 40, 50, 20};
		hp_dst1.x = 70;
		hp_dst1.y = 40;
		hp_dst1.w = 50;
		hp_dst1.h = 20;
		SDL_RenderCopy(renderer, texture_hp[clientID], &hp_src1, &hp_dst1);
		SDL_DestroyTexture(texture_hp[clientID]);
		SDL_FreeSurface(strings_hp);

		// 操作しているキャラ以外のhpの表示
		for(i = 0; i < Client_Num - 1; i++) {
			SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // 青に設定している
			//SDL_Rect rectangle_dst21 = {220 + i * 215, 15, 200, 20}; // 枠組み
			rectangle_dst21.x = 220 + i * 215;
			rectangle_dst21.y = 15;
			rectangle_dst21.w = 200;
			rectangle_dst21.h = 20;
			//SDL_Rect rectangle_dst22 = {rectangle_dst21.x - 1, 35, 201, 30};
			rectangle_dst22.x = rectangle_dst21.x - 1;
			rectangle_dst22.y = 35;
			rectangle_dst22.w = 201;
			rectangle_dst22.h = 30;
			SDL_RenderDrawRect(renderer, &rectangle_dst21);
			SDL_RenderDrawRect(renderer, &rectangle_dst22);
		}
		for(i = 0; i < Client_Num; i++) {
			if(i != clientID) {
				sprintf(player_hp_str[i], "%d / %d", player[i].hp, player[i].max_hp);
				if(i > clientID) {
					//SDL_Rect name_src2 = {0, 0, strings_name->w, strings_name->h};
					name_src2.x = 0;
					name_src2.y = 0;
					name_src2.w = strings_name[i]->w;
					name_src2.h = strings_name[i]->h;
					//SDL_Rect name_dst2 = {8 + i * 215, 17, strlen(name_str[i]) * 8, 15};
					name_dst2.x = 8 + i * 215;
					name_dst2.y = 17;
					name_dst2.w = strlen(name_str[i]) * 8;
					name_dst2.h = 15;
					SDL_RenderCopy(renderer, texture_name[i], &name_src2, &name_dst2);

					if(player[i].hp > 0) {
						if(player[i].Chara_info == witch) {
							for(j = 0; j < player[i].hp; j++) {
								SDL_SetRenderDrawColor(renderer, 255, 123, 10, 255); // に設定している
								if(j < 40) {
									//SDL_Rect rectangle_dst23 = {5 + j * 3 + i * 215, 35, 3, 30};
									rectangle_dst23.x = 5 + j * 3 + i * 215;
									rectangle_dst23.y = 35;
									rectangle_dst23.w = 3;
									rectangle_dst23.h = 30;
									SDL_RenderFillRect(renderer, &rectangle_dst23);
								}
								else {
									//SDL_Rect rectangle_dst23 = {120 + (j - 39) * 4 + i * 215, 35, 4, 30};
									rectangle_dst23.x = 120 + (j - 39) * 4 + i * 215;
									rectangle_dst23.y = 35;
									rectangle_dst23.w = 4;
									rectangle_dst23.h = 30;
									SDL_RenderFillRect(renderer, &rectangle_dst23);
								}
							}
						}
						else {
							for(j = 0; j < player[i].hp; j++) {
								SDL_SetRenderDrawColor(renderer, 255, 123, 10, 255); // に設定している
								//SDL_Rect rectangle_dst23 = {5 + j * 2 + i * 215, 35, 2, 30};
								rectangle_dst23.x = 5 + j * 2 + i * 215;
								rectangle_dst23.y = 35;
								rectangle_dst23.w = 2;
								rectangle_dst23.h = 30;
								SDL_RenderFillRect(renderer, &rectangle_dst23);
							}
						}
					}

					strings_hp = TTF_RenderUTF8_Blended(ttf[1], player_hp_str[i], white);
					texture_hp[i] = SDL_CreateTextureFromSurface(renderer, strings_hp);
					//SDL_Rect hp_src2 = {0, 0, strings_hp->w, strings_hp->h};
					hp_src2.x = 0;
					hp_src2.y = 0;
					hp_src2.w = strings_hp->w;
					hp_src2.h = strings_hp->h;
					//SDL_Rect hp_dst2 = {70 + i * 215, 40, 50, 20};
					hp_dst2.x = 70 + i * 215;
					hp_dst2.y = 40;
					hp_dst2.w = 50;
					hp_dst2.h = 20;
					SDL_RenderCopy(renderer, texture_hp[i], &hp_src2, &hp_dst2);

					SDL_DestroyTexture(texture_hp[i]);
					SDL_FreeSurface(strings_hp);

				}
				else {
					//SDL_Rect name_src2 = {0, 0, strings_name->w, strings_name->h};
					name_src2.x = 0;
					name_src2.y = 0;
					name_src2.w = strings_name[i]->w;
					name_src2.h = strings_name[i]->h;
					//SDL_Rect name_dst2 = {8 + (i + 1) * 215, 17, strlen(name_str[i]) * 8, 15};
					name_dst2.x = 8 + (i + 1) * 215;
					name_dst2.y = 17;
					name_dst2.w = strlen(name_str[i]) * 8;
					name_dst2.h = 15;
					SDL_RenderCopy(renderer, texture_name[i], &name_src2, &name_dst2);

					if(player[i].hp > 0) {
						if(player[i].Chara_info == witch) {
							for(j = 0; j < player[i].hp; j++) {
								SDL_SetRenderDrawColor(renderer, 255, 123, 10, 255); // に設定している
								if(j < 40) {
									//SDL_Rect rectangle_dst23 = {5 + j * 3 + (i + 1) * 215, 35, 3, 30};
									rectangle_dst23.x = 5 + j * 3 + (i + 1) * 215;
									rectangle_dst23.y = 35;
									rectangle_dst23.w = 3;
									rectangle_dst23.h = 30;
									SDL_RenderFillRect(renderer, &rectangle_dst23);
								}
								else {
									//SDL_Rect rectangle_dst23 = {120 + (j - 39) * 4 + (i + 1) * 215, 35, 4, 30};
									rectangle_dst23.x = 120 + (j - 39) * 4 + (i + 1) * 215;
									rectangle_dst23.y = 35;
									rectangle_dst23.w = 4;
									rectangle_dst23.h = 30;
									SDL_RenderFillRect(renderer, &rectangle_dst23);
								}
							}
						}
						else {
							for(j = 0; j < player[i].hp; j++) {
								SDL_SetRenderDrawColor(renderer, 255, 123, 10, 255); // に設定している
								//SDL_Rect rectangle_dst23 = {5 + j * 2 + (i + 1) * 215, 35, 2, 30};
								rectangle_dst23.x = 5 + j * 2 + (i + 1) * 215;
								rectangle_dst23.y = 35;
								rectangle_dst23.w = 2;
								rectangle_dst23.h = 30;
								SDL_RenderFillRect(renderer, &rectangle_dst23);
							}
						}
					}

					strings_hp = TTF_RenderUTF8_Blended(ttf[1], player_hp_str[i], white);
					texture_hp[i] = SDL_CreateTextureFromSurface(renderer, strings_hp);
					//SDL_Rect hp_src2 = {0, 0, strings_hp->w, strings_hp->h};
					hp_src2.x = 0;
					hp_src2.y = 0;
					hp_src2.w = strings_hp->w;
					hp_src2.h = strings_hp->h;
					//SDL_Rect hp_dst2 = {70 + (i + 1) * 215, 40, 50, 20};
					hp_dst2.x = 70 + (i + 1) * 215;
					hp_dst2.y = 40;
					hp_dst2.w = 50;
					hp_dst2.h = 20;
					SDL_RenderCopy(renderer, texture_hp[i], &hp_src2, &hp_dst2);

					SDL_DestroyTexture(texture_hp[i]);
					SDL_FreeSurface(strings_hp);

				}
			}
		}
					



//printf("%d  %d  %d  %d\n", player[clientID].hp, player[clientID].attack1, monster[0].hp, monster[0].src_attack1.x);
//printf("%d  %d  %d\n", monster[0].dst.x, monster[0].x, monster[0].y);
//printf("%d  %d  %d\n", monster[0].attack1, monster[0].attack_one, monster[0].parts);
//printf("%d\n", player[clientID].attack2);
//printf("%d  %d\n", player[clientID].Chara_info, player[clientID].hp);
//printf("%d\n", player[clientID].attack_store_count);
//printf("%d  %d\n", player[clientID].judge_weapon, player[clientID].weapon_direction);
//printf("%d  %d\n", player[clientID].weapon_x, player[clientID].weapon_y);
//printf("%d  %d\n", player[1].attack1_count, player[1].attack1);
//printf("%d\n", player[1].src_attack1.x);
//printf("[1] : %d  %d\n", player[1].judge_stop, player[1].stop_count);
//printf("[0] : %d  %d\n", player[0].judge_stop, player[0].stop_count);
//printf("%d  %d\n", player[clientID].x, monster[0].x);
//printf("%d\n", player[clientID].hp);
//printf("%f\n", sin(135 * PI / 180.0));
//printf("%d  %d\n", player[clientID].fall_count, player[clientID].fly);
//printf("%d\n", monster[0].tg);
//printf("%d\n", player[clientID].judge_ladder);
//printf("%d\n", flag_wall_down);
//printf("%d  %d\n", monster[0].attack1, monster[0].attack2);
//printf("%d\n", monster[0].rock[2].x);
//printf("%d\n", player[clientID].exit);
//printf("%d  %d  %d  %d\n", player[clientID].x, player[clientID].y, srcMap.x, srcMap.y);
/*if(monster[0].Chara_info == dog) {
	for(i = 0; i < 3; i++) {
		//printf("%d : %d\n", i, monster[0].zangeki[i].hp);
		printf("%d : %d\n", i, monster[0].zangeki[i].x);
	}
}*/
/*if(monster[0].Chara_info == dog)
printf("%d  %d  %d  %d\n", monster[0].attack1_num, monster[0].pattern4_attack, monster[0].pattern, monster[0].src_attack1.x);*/
//printf("%d\n", player[clientID].src.x);
/*if(player[clientID].Chara_info == eater) {
	printf("%d  %d  %d\n", player[clientID].mode, player[clientID].judge_pic, player[clientID].power);
}*/
//printf("%d\n", monster[0].src_attack1.x);
/*if(monster[0].Chara_info == golem)
	printf("%d %d\n", monster[0].hp, monster[0].pattern);*/
/*if(player[clientID].Chara_info == ninja)
	printf("%d\n", player[clientID].judge_weapon);*/
//printf("%d\n", player[clientID].magic_mode);
if(monster[0].Chara_info == dog) {
	printf("%d  %d\n", monster[0].pattern, monster[0].hp);
}


	SDL_RenderPresent(renderer);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // 黒に設定し直している

	info.xx=player[clientID].x;
	info.yy=player[clientID].y;
	info.hp=player[clientID].hp;
	if(player[clientID].direction == 0) {
		info.direction = rright;
	}
	else {
		info.direction = lleft;
	}
	if(player[clientID].attack2 != 0) {
		info.attack2 = true;
	}
	else {
		info.attack2 = false;
		info.attack2_act = false;
	}
	if(player[clientID].judge_ladder == 0) {
		info.ladder = false;
	}
	else {
		info.ladder = true;
	}

	//キャラ更新(サーバに送る)
	Charainfo_command(info);

	if(player[clientID].Chara_info == ninja) {
		if(player[clientID].judge_weapon == 1) {
			// 手裏剣の情報をサーバーに送る
			
		}
	}
	else if(player[clientID].Chara_info == skeleton) {
		if(player[clientID].judge_weapon != 0) {
			// 投げた骨の情報をサーバーに送る
			
		}
	}

	





}
