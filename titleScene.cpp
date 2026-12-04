/*
* +-------------------------------------+
* File   : タイトルシーン[titleScene.cpp]
* Author : 沈揆賢 山田行人
* Date   : 2026/11/15　11/27 11/30
*
*
*
* +-------------------------------------+
*/
#include "main.h"
#include "sprite.h"
#include "keyboard.h"
#include "GameObject.h"
#include "fade.h"
#include "Sound.h"

#include "gamePadControl.h"

static GameObject g_background({ (float)SCREEN_WIDTH * 0.5f,(float)SCREEN_HEIGHT * 0.5f }, { (float)SCREEN_WIDTH,(float)SCREEN_HEIGHT }, 0.0f);
static Sound g_bgm;


void InitializeTitleScene(void)
{
	g_background.SetTextureId(L"Asset\\lie_title.png");
	g_bgm.SetSound("Asset\\Audio\\BGM\\Exploration.wav");
	g_bgm.PlayBGM(0.5f);
}

void FinalizeTitleScene(void)
{
	g_bgm.StopBGM();
}

void UpdateTitleScene(void)
{
	//フェードが使われていない時のみ処理する
	if (GetFade() == FADE_NONE)
	{
		if (GetGamePadConnected())
		{
			//ゲームパッドが接続されている場合
			if (GetStateGamePad(BUTTONSTATE::Y_TRIGGER))
			{
				//スーっと暗くなるやつ入れる　フェードアウトフェードイン
				StartFade(SCENE::STAGE_SELECT);
			}
		}
		else
		{
			//キーボードの場合
			if ((Keyboard_IsKeyTrigger(KK_ENTER)))
			{
				//スーっと暗くなるやつ入れる　フェードアウトフェードイン
				StartFade(SCENE::STAGE_SELECT);
			}
		}
	}
}

void DrawTitleScene(void)
{
	DrawSprite(g_background.GetPosition(), g_background.GetSize(), 0.0f, g_background.GetTextureID());
}
