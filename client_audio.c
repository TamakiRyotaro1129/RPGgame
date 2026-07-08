#include<stdio.h>
#include<SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include "common.h"


////////音声再生宣言/////////////////////////////////////////////////////////////////////////
    Mix_Music *sMusic = NULL;
	Mix_Music *gMusic = NULL;
	Mix_Music *bMusic = NULL;

    Mix_Chunk *gSelect = NULL; 
    Mix_Chunk *gEnter  = NULL;
	Mix_Chunk *cJunp = NULL; 
	Mix_Chunk *cAttack = NULL;
	Mix_Chunk *cThrow = NULL;
/////////////////////////////////////////////////////////////////////////////////////////////


int Init_audio(void){

 SDL_Init(SDL_INIT_AUDIO  );                // SDL初期化
 MUSIC_number mu;
 Mix_OpenAudio(22050,AUDIO_S16,2,4096);    // SDL_Mixerオープン


 ///音声を格納//////////////////////////////////////////////////////////////////////////////////
    sMusic  = Mix_LoadMUS("MUSIC/BGM1.mp3");
	gMusic  = Mix_LoadMUS("MUSIC/BGM_STAGE.mp3");
	bMusic  = Mix_LoadMUS("MUSIC/BGM_BOSS.mp3");

    gEnter  = Mix_LoadWAV("MUSIC/enter.wav");
    gSelect = Mix_LoadWAV("MUSIC/select1.wav");
	cAttack = Mix_LoadWAV("MUSIC/attack1.wav");
	cThrow  = Mix_LoadWAV("MUSIC/shuriken.wav");
 //////////////////////////////////////////////////////////////////////////////////////////////


 Mix_AllocateChannels(-1);                // 同時発声数を設定


 return 0;

}



void SE(int flag){

	switch(flag){

		//音楽を止める
		case Stop: Mix_HaltMusic();            
			SDL_Delay(1); 
		break;

		//スタート画面のBGM
		case BGM_Start : Mix_PlayMusic(sMusic, -1); 
			SDL_Delay(1);
		break;

		//ゲーム中のBGM
		case BGM_Field : Mix_PlayMusic(gMusic, -1); 
			SDL_Delay(1);
		break;

		//ボス時のBGM
		case BGM_Boss : Mix_PlayMusic(bMusic, -1); 
			SDL_Delay(1);
		break;

		//矢印が動いたときのSE
		case SE_Select : Mix_PlayChannel( -1, gSelect, 0 );
			SDL_Delay(1);
		break;

		//ボタンを押したときのSE
		case SE_Enter : Mix_PlayChannel( -1, gEnter, 0 );
			SDL_Delay(1);
		break;

		//プレイヤーが殴ったときのSE
		case SE_Attack : Mix_PlayChannel( -1, cAttack, 0 );
			SDL_Delay(1);
		break;

		//プレイヤーが投げたときのSE
		case SE_Throw : Mix_PlayChannel( -1, cThrow, 0 );
			SDL_Delay(1);
		break;

		//プレイヤーのジャンプ
		case SE_Junp : Mix_PlayChannel( -1, cJunp, 0 );
			SDL_Delay(1);
		break;

	}
	

}



void Destroy_audio(void){
	Mix_FreeMusic(sMusic);
	Mix_FreeMusic(bMusic);
	Mix_FreeMusic(gMusic);
	                
	Mix_FreeChunk(gSelect);                    // ロードした効果音1を開放
	Mix_FreeChunk(gEnter);
	Mix_FreeChunk(cAttack);
	Mix_FreeChunk(cJunp);
	Mix_FreeChunk(cThrow);

	                    
	
	Mix_CloseAudio();                        // SDL_Mixerクローズ

	SDL_Quit();                                // SDL使用終了

}


