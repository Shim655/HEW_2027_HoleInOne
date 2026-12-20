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
#include "Camera.h"
#include "keyboard.h"
#include "mouse.h"
#include "Gimmick.h"
#include "Block.h"
#include "JumpingPlatform.h"
#include "Split.h"
#include "Boost.h"
#include "stage.h"
#include "gamePadControl.h"
#include "itemSlider.h"
#include "stagePlayer.h"
#include "text.h"

using namespace DirectX;

static constexpr float ROTATION_SPEED = 0.03f;
static constexpr float PLAYER_SPEED = 3.0f;


static Gimmick* g_pPlayer{ nullptr };
static GameObject g_playerIcon;
static bool g_settingOku{ false };

//-------------------------------------
//ここからプロトタイプ宣言
static XMFLOAT2 GetMousePositionByCamera(void);
static void ControllerPlayer(void);
static void KeyboardPlayer(void);
//ここまで
//-------------------------------------

void InitializeStagePlayer(void)
{
	g_playerIcon.SetTextureId(L"Asset\\UI_Arrow.png");
	g_playerIcon.SetPosition({ (float)SCREEN_WIDTH * 0.5f,(float)SCREEN_HEIGHT * 0.5f });
	g_playerIcon.SetSize({ 30.0f,30.0f });
	g_settingOku = false;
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
		ControllerPlayer();
	}
	else
	{
		KeyboardPlayer();
	}
}

void DrawStagePlayer(void)
{
	if (g_pPlayer)
	{
		DrawSpriteScroll(g_pPlayer->GetPosition(), g_pPlayer->GetSize(), g_pPlayer->GetRotation(), g_pPlayer->GetTextureID(), g_pPlayer->GetColor(), g_settingOku);
	}
	else
	{
		if (GetGamePadConnected())
		{
			DrawSpriteScroll(g_playerIcon.GetPosition(), g_playerIcon.GetSize(), g_playerIcon.GetRotation(), g_playerIcon.GetTextureID(), g_playerIcon.GetColor(), g_settingOku);
		}
	}

	constexpr XMFLOAT2 textPosition = { 10.0f,700.0f };
	constexpr float textSize = 0.5f;
	if (g_settingOku)
	{
		DrawSpriteText(L"奥", textPosition, textSize);
	}
	else
	{
		DrawSpriteText(L"手前", textPosition, textSize);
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

	case GIMMICK_TYPE::BOOST:
		g_pPlayer = new Boost;
		break;

	default:
		return;
	}

	g_pPlayer->Initialize();
	g_pPlayer->SetPosition(g_playerIcon.GetPosition());
}

XMFLOAT2 GetMousePositionByCamera(void)
{
	XMFLOAT2 playerPosition;
	//マウスの座標をカメラに合わせて補正
	const XMINT2 mousePosition = GetMousePosition();
	XMFLOAT3 cameraOffset = GetCamera()->GetOffset();
	if (g_settingOku)
	{
		cameraOffset.x *= OFFSET_OKU;
		cameraOffset.y *= OFFSET_OKU;
		cameraOffset.z *= OFFSET_OKU;
	}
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

void ControllerPlayer()
{
	{
		XMFLOAT2 playerPosition = g_playerIcon.GetPosition();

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

		g_playerIcon.SetPosition(playerPosition);
	}

	if (g_pPlayer)
	{
		XMFLOAT2 playerPosition = g_pPlayer->GetPosition();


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
		if (GetStateGamePad(BUTTONSTATE::L1_PRESS))
		{
			g_pPlayer->SetRotation(g_pPlayer->GetRotation() - ROTATION_SPEED);
		}
		else if (GetStateGamePad(BUTTONSTATE::R1_PRESS))
		{
			g_pPlayer->SetRotation(g_pPlayer->GetRotation() + ROTATION_SPEED);
		}


		//キャンセル
		if (GetStateGamePad(BUTTONSTATE::B_TRIGGER))
		{
			delete g_pPlayer;
			g_pPlayer = nullptr;
		}

		//キャンセルと同じタイミングでやったらまずいのでもう一度チェック
		if (g_pPlayer)
		{
			if (GetStateGamePad(BUTTONSTATE::A_TRIGGER))
			{
				SetGimmick(g_pPlayer->GetGimmickType(), g_pPlayer->GetPosition(), g_pPlayer->GetRotation(), g_settingOku);
				delete g_pPlayer;
				g_pPlayer = nullptr;
			}
		}


		//DrawSpriteText(L" ZR 設置 B 削除", { 120.0f,300.0f }, 1.9f);


	}
	else
	{
		if (GetStateGamePad(BUTTONSTATE::A_TRIGGER))
		{
			//ステージ上のギミックを選択
			const OverlapContext overlap = CheckOverlap(g_playerIcon.GetPosition(), { 50.0f,50.0f }, 0.0f, g_settingOku);
			if (overlap.hit)
			{
				const GIMMICK_TYPE type = overlap.gimmickOverlap->GetGimmickType();

				if (type == GIMMICK_TYPE::BLOCK ||
					type == GIMMICK_TYPE::JUMP ||
					type == GIMMICK_TYPE::SPLIT ||
					type == GIMMICK_TYPE::BOOST)
				{
					DeleteGimmick(overlap.gimmickOverlap->GetRigidBody()->GetBodyID());
					PlayerGetGimmick(type);
				}
			}
		}
	}



	//以下、カメラ処理
	//プレイヤー(アイコン)がカメラの外に出ると、カメラ内の位置に補正する

	const XMFLOAT3 cameraOffset = GetCamera()->GetOffset();


	XMFLOAT2 playerPosition = g_playerIcon.GetPosition();

	XMFLOAT2 playerSize = g_playerIcon.GetSize();

	// カメラが見える範囲
	float centerX = SCREEN_WIDTH * 0.5f;
	float centerY = SCREEN_HEIGHT * 0.5f;


	float cameraLeft = centerX - centerX / cameraOffset.z - cameraOffset.x;

	float cameraRight = centerX + centerX / cameraOffset.z - cameraOffset.x;

	float cameraUp = centerY - centerY / cameraOffset.z - cameraOffset.y;

	float cameraDown = centerY + centerY / cameraOffset.z - cameraOffset.y;

	float halfWidth = playerSize.x * cameraOffset.z * 0.5f;
	float halfHeight = playerSize.y * cameraOffset.z * 0.5f;


	if (playerPosition.x - halfWidth < cameraLeft)
	{
		playerPosition.x = cameraLeft + halfWidth;
	}



	if (playerPosition.x + halfWidth > cameraRight)
	{
		playerPosition.x = cameraRight - halfWidth;

	}

	if (playerPosition.y - halfHeight < cameraUp)
	{
		playerPosition.y = cameraUp + halfHeight;
	}

	if (playerPosition.y + halfHeight > cameraDown)
	{
		playerPosition.y = cameraDown - halfHeight;
	}
	g_playerIcon.SetPosition(playerPosition);

	if (g_pPlayer)
	{

		playerPosition = g_pPlayer->GetPosition();
		playerSize = g_pPlayer->GetSize();

		halfWidth = playerSize.x * cameraOffset.z * 0.5f;
		halfHeight = playerSize.y * cameraOffset.z * 0.5f;


		if (playerPosition.x - halfWidth < cameraLeft)
		{
			playerPosition.x = cameraLeft + halfWidth;
		}



		if (playerPosition.x + halfWidth > cameraRight)
		{
			playerPosition.x = cameraRight - halfWidth;

		}

		if (playerPosition.y - halfHeight < cameraUp)
		{
			playerPosition.y = cameraUp + halfHeight;
		}

		if (playerPosition.y + halfHeight > cameraDown)
		{
			playerPosition.y = cameraDown - halfHeight;
		}

		g_pPlayer->SetPosition(playerPosition);
	}
}

void KeyboardPlayer()
{
	g_playerIcon.SetPosition(GetMousePositionByCamera());

	if (g_pPlayer)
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
			SetGimmick(g_pPlayer->GetGimmickType(), g_pPlayer->GetPosition(), g_pPlayer->GetRotation(), g_settingOku);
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
	else
	{
		//ステージ上のギミックを選択
		const OverlapContext overlap = CheckOverlap(GetMousePositionByCamera(), { 50.0f,50.0f }, 0.0f, g_settingOku);
		if (overlap.hit && GetMouseState(MOUSE::BUTTON_LEFT_UP))
		{
			const GIMMICK_TYPE type = overlap.gimmickOverlap->GetGimmickType();

			if (type == GIMMICK_TYPE::BLOCK ||
				type == GIMMICK_TYPE::JUMP ||
				type == GIMMICK_TYPE::SPLIT ||
				type == GIMMICK_TYPE::BOOST)
			{
				DeleteGimmick(overlap.gimmickOverlap->GetRigidBody()->GetBodyID());
				PlayerGetGimmick(type);
			}
		}
	}

	if (Keyboard_IsKeyTrigger(KK_Z))
	{
		g_settingOku = !g_settingOku;
	}
}
