
/*
* +-------------------------------------+
* File   : [itemSlider.cpp]
* Author : 小原崚介
* Date   : 2026/11/30
*
*
* ステージで使うアイテムスライダー playerにgimmickTypeを渡したりする
* +-------------------------------------+
*/
#include "itemSlider.h"
#include "keyboard.h"
#include "gamePadControl.h"
#include "Gimmick.h"
#include "Block.h"
#include "JumpingPlatform.h"
#include "Split.h"
#include "Boost.h"
//#include "stagePlayer.h"
#include "gameScene.h"

#include "sprite.h"

static constexpr int MAX_SLIDER = 4;

static constexpr float SLIDER_LEFT_POS = 400.0f;

static constexpr float SLIDER_RIGHT_POS = 800.0f;

static constexpr float SLIDER_DOWN_POS = 100.0f;

static constexpr float SLIDER_UP_POS = 500.0f;

static constexpr XMFLOAT4 SELECT_COLOR{ 1.0f,1.0f,1.0f,1.0f };

static constexpr XMFLOAT4 UNSELECT_COLOR{ 1.0f,1.0f,1.0f,0.5f };

static constexpr XMFLOAT4 SELECT_BACKGROUND_COLOR{ 1.0f,1.0f,1.0f,1.0f };




static GameObject g_background({ 0.0f,0.0f }, { 400.0f,400.0f }, 0.0f);


static Gimmick* g_pItemSlider[MAX_SLIDER];

static GIMMICK_TYPE g_lastSelect = GIMMICK_TYPE::BLOCK;

static ITEMSLIDER_STATE g_itemSliderState = ITEMSLIDER_STATE::NONE;




static void GetGimmickTypeToPos(XMFLOAT2 pos);

static void SelectToNone(void);


void InitializeItemSlider(void)
{
	g_pItemSlider[0] = new Block;

	g_pItemSlider[1] = new Boost;

	g_pItemSlider[2] = new Split;

	g_pItemSlider[3] = new JumpingPlatform;

	g_lastSelect = GIMMICK_TYPE::BLOCK;

	g_itemSliderState = ITEMSLIDER_STATE::NONE;

	g_background.SetTextureId(L"Asset\\Fade.png");

	//ギミックデータと同じ表示(テクスチャ サイズetc...)にするために初期化
	for (int i = 0; i < MAX_SLIDER; i++)
	{
		if (g_pItemSlider[i] != nullptr)
		{
			g_pItemSlider[i]->Initialize();
			
			switch (i)
			{
			case 0:
				g_pItemSlider[i]->SetPosition({ SLIDER_LEFT_POS,SLIDER_UP_POS });
				break;
			case 1:
				g_pItemSlider[i]->SetPosition({ SLIDER_RIGHT_POS,SLIDER_UP_POS });
				break;
			case 2:
				g_pItemSlider[i]->SetPosition({ SLIDER_LEFT_POS,SLIDER_DOWN_POS });
				break;
			case 3:
				g_pItemSlider[i]->SetPosition({ SLIDER_RIGHT_POS,SLIDER_DOWN_POS });
				break;
			default:
				break;
			}

		}
	}

}

static void SelectToNone()
{
	if (g_lastSelect != GIMMICK_TYPE::NONE)
	{
		//最後に選択したTypeでプレイヤーを初期化
		//PlayerGetGimmick(g_lastSelect);
		GetStage()->PlayerGetGimmick(g_lastSelect);
	}

	//スライダー終了
	g_itemSliderState = ITEMSLIDER_STATE::NONE;
}
void UpdateItemSlider(void)
{

	switch (g_itemSliderState)
	{
	case ITEMSLIDER_STATE::NONE:
		if (GetGamePadConnected())
		{
			if (GetStateGamePad(BUTTONSTATE::L2_TRIGGER))
			{
				g_itemSliderState = ITEMSLIDER_STATE::SELECT;
			}

		}
		else
		{
			if (Keyboard_IsKeyTrigger(KK_RIGHTSHIFT))
			{
				g_itemSliderState = ITEMSLIDER_STATE::SELECT;
			}
		}
		break;
	case ITEMSLIDER_STATE::SELECT:

		if (GetGamePadConnected())
		{
			if (GetStateGamePad(BUTTONSTATE::L2_RELESE))
			{
				SelectToNone();
			}
			else
			{
				GetGimmickTypeToStick();
			}
		}
		else
		{
			if (Keyboard_IsKeyUp(KK_RIGHTSHIFT))
			{
				SelectToNone();
			}
			else
			{
				GetGimmickTypeToKeyborad();
			}
		}
		break;
	default:
		break;
	}
	



	for (int i = 0; i < MAX_SLIDER; i++)
	{
		if (g_pItemSlider[i] == nullptr) continue;

		if (g_pItemSlider[i]->GetGimmickType() == g_lastSelect)
		{
			g_pItemSlider[i]->SetColor(SELECT_COLOR);
		}
		else
		{
			g_pItemSlider[i]->SetColor(UNSELECT_COLOR);
		}
	}
}
void FinalizeItemSlider(void)
{
	for (int i = 0; i < MAX_SLIDER; i++)
	{
		if (g_pItemSlider[i])
		{
			delete g_pItemSlider[i];
			g_pItemSlider[i] = nullptr;
		}
	}
	g_background.ReleaseTextureId();
}
void DrawItemSlider(void)
{
	switch (g_itemSliderState)
	{
	case ITEMSLIDER_STATE::NONE:
		//スライダーが開かれていない時は何も表示しない
		break;
	case ITEMSLIDER_STATE::SELECT:


		for (int i = 0; i < MAX_SLIDER; i++)
		{

			if (g_pItemSlider[i] == nullptr) continue;


			DrawSprite(g_pItemSlider[i]->GetPosition(), g_background.GetSize(), 0.0f, g_background.GetTextureID(), g_pItemSlider[i]->GetColor());

			DrawSprite(g_pItemSlider[i]->GetPosition(),
				g_pItemSlider[i]->GetSize(),
				g_pItemSlider[i]->GetRotation(),
				g_pItemSlider[i]->GetTextureID(),
				g_pItemSlider[i]->GetColor());

		}


		break;
	default:
		break;
	}

}

static void GetGimmickTypeToPos(XMFLOAT2 pos)
{
	
	GIMMICK_TYPE selectType = GIMMICK_TYPE::NONE;

	//右上

	if (pos.x < 0.0f && pos.y < 0.0f)
	{
		selectType = g_pItemSlider[0]->GetGimmickType();
	}
	//左上
	else if (pos.x > 0.0f && pos.y < 0.0f)
	{
		selectType = g_pItemSlider[1]->GetGimmickType();
	}
	//右下
	else if (pos.x < 0.0f && pos.y > 0.0f)
	{
		selectType = g_pItemSlider[2]->GetGimmickType();
	}
	//左下
	else if (pos.x > 0.0f && pos.y > 0.0f)
	{
		selectType = g_pItemSlider[3]->GetGimmickType();
	}

	if (selectType != GIMMICK_TYPE::NONE)
	{
		g_lastSelect = selectType;
	}

}
void GetGimmickTypeToStick()
{
	GetGimmickTypeToPos(GetRightStickPos());
}


void GetGimmickTypeToKeyborad()
{
	XMFLOAT2 pos = { 0.0f,0.0f };

	if (Keyboard_IsKeyDown(KK_LEFT))
	{
		pos.x = -1.0f;
	}
	else if (Keyboard_IsKeyDown(KK_RIGHT))
	{
		pos.x = 1.0f;
	}



	if (Keyboard_IsKeyDown(KK_UP))
	{
		pos.y = 1.0f;
	}
	else if (Keyboard_IsKeyDown(KK_DOWN))
	{
		pos.y = -1.0f;
	}

	GetGimmickTypeToPos(pos);
}

ITEMSLIDER_STATE GetItemSliderState()
{
	return g_itemSliderState;
}