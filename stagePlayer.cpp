/*
* +-------------------------------------+
* File   : [stagePlayer.cpp]
* Author : 沈揆賢
* Date   : 2026/11/29
*
*
* ステージ上のプレイヤー
* +-------------------------------------+
*/
#include "main.h"
#include "sprite.h"
#include "camera.h"
#include "keyboard.h"
#include "mouse.h"
#include "Gimmick.h"
#include "Block.h"
#include "JumpingPlatform.h"
#include "Split.h"
#include "stage.h"
#include "gamePadControl.h"
using namespace DirectX;

static constexpr float ROTATION_SPEED = 0.03f;
static constexpr float PLAYER_SPEED = 3.0f;


static Gimmick* g_pPlayer{ nullptr };
static GameObject g_playerIcon;

//-------------------------------------
//ここからプロトタイプ宣言
static void PlayerGetGimmick(GIMMICK_TYPE type);
static XMFLOAT2 GetMousePositionByCamera(void);
//ここまで
//-------------------------------------

void InitializeStagePlayer(void)
{
	g_playerIcon.SetTextureId(L"Asset\\UI_Arrow.png");
	g_playerIcon.SetPosition({ (float)SCREEN_WIDTH * 0.5f,(float)SCREEN_HEIGHT * 0.5f });
	g_playerIcon.SetSize({ 30.0f,30.0f });
}

void FinalizeStagePlayer(void)
{
	if (g_pPlayer)
	{
		delete g_pPlayer;
		g_pPlayer = nullptr;
	}
}

void UpdateStagePlayer(void)
{
	if (GetGamePadConnected())
	{

	}
	else
	{
		g_playerIcon.SetPosition(GetMousePositionByCamera());
	}
	//ギミックを持っている
	if (g_pPlayer)
	{
		XMFLOAT2 playerPosition = g_pPlayer->GetPosition();

		//コントローラーが接続されている場合はコントローラーのみ操作可能
		//接続されていない場合はマウスの位置となる
		if (GetGamePadConnected())
		{
			//コントローラーが接続されている場合


			const GamePad::State state = GetGamePadState();

			const XMFLOAT2 stickPos = GetLeftStickPos();

			if (stickPos.x > 0.0f)
			{
				playerPosition.x += PLAYER_SPEED;
			}
			else if (stickPos.x < 0.0f)
			{
				playerPosition.x -= PLAYER_SPEED;
			}


			if (stickPos.y > 0.0f)
			{
				playerPosition.y -= PLAYER_SPEED;
			}
			else if (stickPos.y < 0.0f)
			{
				playerPosition.y += PLAYER_SPEED;
			}

			g_pPlayer->SetPosition(playerPosition);


			//回転
			if (state.IsLeftShoulderPressed())
			{
				g_pPlayer->SetRotation(g_pPlayer->GetRotation() - ROTATION_SPEED);
			}
			else if (state.IsRightShoulderPressed())
			{
				g_pPlayer->SetRotation(g_pPlayer->GetRotation() + ROTATION_SPEED);
			}

			if (GetStateGamePad(BUTTONSTATE::A_TRIGGER))
			{
				SetGimmick(g_pPlayer->GetGimmickType(), g_pPlayer->GetPosition(), g_pPlayer->GetRotation());
			}
		}
		else //コントローラーが接続できていない場合
		{
			g_pPlayer->SetPosition(GetMousePositionByCamera());

			if (Keyboard_IsKeyDown(KK_Q))
			{
				g_pPlayer->SetRotation(g_pPlayer->GetRotation() - ROTATION_SPEED);
			}
			if (Keyboard_IsKeyDown(KK_E))
			{
				g_pPlayer->SetRotation(g_pPlayer->GetRotation() + ROTATION_SPEED);
			}

			//配置
			if (GetMouseState(MOUSE::BUTTON_LEFT_UP))
			{
				SetGimmick(g_pPlayer->GetGimmickType(), g_pPlayer->GetPosition(), g_pPlayer->GetRotation());
				delete g_pPlayer;
				g_pPlayer = nullptr;
			}

			//削除
			if (Keyboard_IsKeyTrigger(KK_DELETE))
			{
				delete g_pPlayer;
				g_pPlayer = nullptr;
			}
		}
	}
	//ギミックを持っていない
	else
	{
		if (GetGamePadConnected())
		{

		}
		else
		{
			//ステージ上のギミックを選択
			const OverlapContext overlap = CheckOverlap(GetMousePositionByCamera(), { 5.0f,5.0f }, 0.0f);
			if (overlap.hit && GetMouseState(MOUSE::BUTTON_LEFT_UP))
			{
				const GIMMICK_TYPE type = overlap.gimmickOverlap->GetGimmickType();

				if (type == GIMMICK_TYPE::BLOCK ||
					type == GIMMICK_TYPE::JUMP ||
					type == GIMMICK_TYPE::SPLIT)
				{
					DeleteGimmick(overlap.gimmickOverlap->GetRigidBody()->GetBodyID());
					PlayerGetGimmick(type);
				}
			}
		}
	}

	if (Keyboard_IsKeyTrigger(KK_D1))
	{
		PlayerGetGimmick(GIMMICK_TYPE::BLOCK);
	}
	if (Keyboard_IsKeyTrigger(KK_D2))
	{
		PlayerGetGimmick(GIMMICK_TYPE::JUMP);
	}
	if (Keyboard_IsKeyTrigger(KK_D3))
	{
		PlayerGetGimmick(GIMMICK_TYPE::SPLIT);
	}
}

void DrawStagePlayer(void)
{
	if (g_pPlayer)
	{
		DrawSpriteScroll(g_pPlayer->GetPosition(), g_pPlayer->GetSize(), g_pPlayer->GetRotation(), g_pPlayer->GetTextureID(), g_pPlayer->GetColor());
	}
	else
	{
		if (GetGamePadConnected())
		{
			DrawSprite(g_playerIcon.GetPosition(), g_playerIcon.GetSize(), g_playerIcon.GetRotation(), g_playerIcon.GetTextureID(), g_playerIcon.GetColor());
		}
	}
}

void PlayerGetGimmick(GIMMICK_TYPE type)
{
	if (g_pPlayer)
	{
		delete g_pPlayer;
		g_pPlayer = nullptr;
	}

	switch (type)
	{
	case GIMMICK_TYPE::BLOCK:
		g_pPlayer = new Block;
		break;

	case GIMMICK_TYPE::JUMP:
		g_pPlayer = new JumpingPlatform;
		break;

	case GIMMICK_TYPE::SPLIT:
		g_pPlayer = new Split;
		break;

	default:
		break;
	}

	g_pPlayer->Initialize();
	g_pPlayer->SetPosition(g_playerIcon.GetPosition());
}

XMFLOAT2 GetMousePositionByCamera(void)
{
	XMFLOAT2 playerPosition;
	//マウスの座標をカメラに合わせて補正
	const XMINT2 mousePosition = GetMousePosition();
	const XMFLOAT3 cameraOffset = GetCameraOffset();
	const float centerX = SCREEN_WIDTH * 0.5f;
	const float centerY = SCREEN_HEIGHT * 0.5f;
	playerPosition.x = (float)mousePosition.x;
	playerPosition.y = (float)mousePosition.y;
	playerPosition.x = centerX + (playerPosition.x - centerX) / cameraOffset.z;
	playerPosition.y = centerY + (playerPosition.y - centerY) / cameraOffset.z;
	playerPosition.x -= cameraOffset.x;
	playerPosition.y -= cameraOffset.y;

	return playerPosition;
}
