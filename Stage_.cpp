/*
* +-------------------------------------+
* File   : [Stage_.cpp]
* Author : 沈揆賢
* Date   : 2026/12/15
*
*
* 全てのステージの親クラス
* ステージの共通処理
*
* +-------------------------------------+
*/
#include <cassert>
#include <fstream>
#include <sstream>
#include "Stage_.h"
#include "Gimmick.h"
#include "Ball.h"
#include "Block.h"
#include "Goal.h"
#include "JumpingPlatform.h"
#include "Split.h"
#include "Boost.h"
#include "BlockBreakable.h"
#include "BallBounce.h"
#include "Warp.h"
#include "BlockSpeedBreakable.h"
#include "BlockSpike.h"
#include "keyboard.h"
#include "mouse.h"
#include "gamePadControl.h"
#include "sprite.h"
#include "Camera.h"
#include "main.h"
using namespace DirectX;

void Stage_::InitializeStage(const wchar_t* fileName)
{
	std::ifstream stageData;
	stageData.open(fileName);
	assert(stageData.is_open());

	std::string line;
	char comma;
	char enter;

	//重力データ
	b2Vec2 gravity;

	std::getline(stageData, line);
	std::stringstream ss(line);
	ss >> gravity.x;
	ss >> comma;
	ss >> gravity.y;
	ss >> enter;

	//-------------------------------------
	//ここからBox2Dを使った物理エンジンの設定
	//Worldを作成
	b2WorldDef world = b2DefaultWorldDef();

	//重力設定
	world.gravity = gravity;
	m_worldId = b2CreateWorld(&world);
	m_worldOku = b2CreateWorld(&world);


	//ここまで
	//-------------------------------------

	//Worldを作成した後にギミックを追加する
	//ギミックデータ
	while (std::getline(stageData, line))
	{
		std::stringstream ss2(line);

		int type;
		XMFLOAT2 position;
		float rotation;
		int isOku;

		ss2 >> type;
		ss2 >> comma;
		ss2 >> position.x;
		ss2 >> comma;
		ss2 >> position.y;
		ss2 >> comma;
		ss2 >> rotation;
		ss2 >> comma;
		ss2 >> isOku;
		ss2 >> enter;

		if (isOku == 0)
		{
			SetGimmick((GIMMICK_TYPE)type, position, rotation, false);
		}
		else
		{
			SetGimmick((GIMMICK_TYPE)type, position, rotation, true);
		}
	};


	stageData.close();

	m_stageState = STATE::SETTING;
}

void Stage_::FinalizeStage(void)
{
	for (int i = 0;i < MAX_GIMMICK;i++)
	{
		if (m_pGimmicks[i])
		{
			delete m_pGimmicks[i];
			m_pGimmicks[i] = nullptr;
		}
	}

	//Box2dのWorldを破壊
	b2DestroyWorld(m_worldId);
	b2DestroyWorld(m_worldOku);
}

void Stage_::UpdateStage(void)
{
	switch (m_stageState)
	{
	case Stage_::STATE::SETTING:
		Setting();
		break;

	case Stage_::STATE::RUN:
		Run();
		break;

	default:
		break;
	}

	//破壊状態になったギミックを実際に破壊する
	for (Gimmick*& gimmick : m_pGimmicks)
	{
		if (gimmick == nullptr)
		{
			continue;
		}

		if (gimmick->GetIsDestroy())
		{
			b2DestroyBody(gimmick->GetRigidBody()->GetBodyID());
			delete gimmick;
			gimmick = nullptr;
		}
	}
}

void Stage_::DrawStage(void) const
{
	//奥
	for (const Gimmick* gimmick : m_pGimmicks)
	{
		if (gimmick == nullptr || gimmick->GetEnable() == false || gimmick->GetIsDestroy() || gimmick->GetGimmickType() == GIMMICK_TYPE::GOAL)
		{
			continue;
		}

		if (gimmick->GetIsOku())
		{
			gimmick->Draw();
		}
	}
	for (const Gimmick* gimmick : m_pGimmicks)
	{
		if (gimmick == nullptr || gimmick->GetEnable() == false || gimmick->GetIsDestroy())
		{
			continue;
		}

		if (gimmick->GetGimmickType() == GIMMICK_TYPE::GOAL && gimmick->GetIsOku())
		{
			gimmick->Draw();
		}
	}

	//手前
	for (const Gimmick* gimmick : m_pGimmicks)
	{
		if (gimmick == nullptr || gimmick->GetEnable() == false || gimmick->GetIsDestroy() || gimmick->GetGimmickType() == GIMMICK_TYPE::GOAL)
		{
			continue;
		}

		if (gimmick->GetIsOku() == false)
		{
			gimmick->Draw();
		}
	}
	for (const Gimmick* gimmick : m_pGimmicks)
	{
		if (gimmick == nullptr || gimmick->GetEnable() == false || gimmick->GetIsDestroy())
		{
			continue;
		}

		if (gimmick->GetGimmickType() == GIMMICK_TYPE::GOAL && gimmick->GetIsOku() == false)
		{
			gimmick->Draw();
		}
	}
}

void Stage_::InitializePlayer(void)
{
	m_playerIcon.SetTextureId(L"Asset\\UI_Arrow.png");
	m_playerIcon.SetPosition({ (float)SCREEN_WIDTH * 0.5f,(float)SCREEN_HEIGHT * 0.5f });
	m_playerIcon.SetSize({ 30.0f,30.0f });
}

void Stage_::FinalizePlayer(void)
{
	if (m_pPlayer)
	{
		delete m_pPlayer;
		m_pPlayer = nullptr;
	}
}

void Stage_::UpdatePlayer(void)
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

void Stage_::DrawPlayer(void) const
{
	if (m_pPlayer)
	{
		DrawSpriteScroll(m_pPlayer->GetPosition(), m_pPlayer->GetSize(), m_pPlayer->GetRotation(), m_pPlayer->GetTextureID(), m_pPlayer->GetColor());
	}
	else
	{
		if (GetGamePadConnected())
		{
			DrawSpriteScroll(m_playerIcon.GetPosition(), m_playerIcon.GetSize(), m_playerIcon.GetRotation(), m_playerIcon.GetTextureID(), m_playerIcon.GetColor());
		}
	}
}

Gimmick* Stage_::SetGimmick(GIMMICK_TYPE type, DirectX::XMFLOAT2 position, float rotation, bool isOku, DirectX::XMFLOAT2 linearVelocity)
{
	b2WorldId worldId;
	if (isOku)
	{
		worldId = m_worldOku;

	}
	else
	{
		worldId = m_worldId;
	}

	for (int i = 0;i < MAX_GIMMICK;i++)
	{
		if (m_pGimmicks[i])
		{
			continue;
		}

		switch (type)
		{
		case GIMMICK_TYPE::BALL:
			m_pGimmicks[i] = new Ball(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::GOAL:
			m_pGimmicks[i] = new Goal(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::BLOCK:
			m_pGimmicks[i] = new Block(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::JUMP:
			m_pGimmicks[i] = new JumpingPlatform(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::SPLIT:
			m_pGimmicks[i] = new Split(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::WARP:
			m_pGimmicks[i] = new Warp(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::BOOST:
			m_pGimmicks[i] = new Boost(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::BLOCK_BREAKABLE:
			m_pGimmicks[i] = new BlockBreakable(worldId, position, rotation, 1);
			break;
		case GIMMICK_TYPE::BALL_BOUNCE:
			m_pGimmicks[i] = new BallBounce(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::BLOCK_SPEED_BREAKABLE:
			m_pGimmicks[i] = new BlockSpeedBreakable(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::BLOCK_SPIKE:
			m_pGimmicks[i] = new BlockSpike(worldId, position, rotation);
			break;
		default:
			break;
		}

		if (m_pGimmicks[i])
		{
			m_pGimmicks[i]->Initialize();
			m_pGimmicks[i]->SetOku(isOku);
			b2Body_SetLinearVelocity(m_pGimmicks[i]->GetRigidBody()->GetBodyID(), { linearVelocity.x,linearVelocity.y });
			return m_pGimmicks[i];
		}
	}

	return nullptr;
}

void Stage_::PlayerGetGimmick(GIMMICK_TYPE type)
{
	if (m_pPlayer)
	{
		delete m_pPlayer;
		m_pPlayer = nullptr;
	}

	switch (type)
	{
	case GIMMICK_TYPE::BLOCK:
		m_pPlayer = new Block;
		break;

	case GIMMICK_TYPE::JUMP:
		m_pPlayer = new JumpingPlatform;
		break;

	case GIMMICK_TYPE::SPLIT:
		m_pPlayer = new Split;
		break;

	case GIMMICK_TYPE::BOOST:
		m_pPlayer = new Boost;
		break;

	default:
		return;
	}

	m_pPlayer->Initialize();
	m_pPlayer->SetPosition(m_playerIcon.GetPosition());
}

void Stage_::Setting(void)
{
	if (GetGamePadState().IsConnected())
	{
		if (GetStateGamePad(BUTTONSTATE::Y_TRIGGER))
		{
			m_stageState = STATE::RUN;
		}
	}
	else
	{
		if (Keyboard_IsKeyTrigger(KK_ENTER))
		{
			m_stageState = STATE::RUN;
		}
	}
}

void Stage_::Run(void)
{
	if (GetGamePadState().IsConnected())
	{
		if (GetStateGamePad(BUTTONSTATE::Y_TRIGGER))
		{
			RunToSettingState();
			return;
		}
	}
	else
	{
		if (Keyboard_IsKeyTrigger(KK_ENTER))
		{
			RunToSettingState();
			return;
		}
	}

	//-------------------------------------
	//ここから物理のシミュレーション
	//更新フレーム
	constexpr float timeStep = 1.0f / 60.0f;//60fps

	//シミュレーションする回数
	//数字が高いほどリアルになるが、処理が重くなる
	constexpr int subStepCount = 6;

	b2World_Step(m_worldId, timeStep, subStepCount);
	b2World_Step(m_worldOku, timeStep, subStepCount);

	//ここまで
	//-------------------------------------

	for (Gimmick* gimmick : m_pGimmicks)
	{
		if (gimmick == nullptr || gimmick->GetEnable() == false || gimmick->GetIsDestroy())
		{
			continue;
		}

		if (gimmick->GetIsOku())
		{
			gimmick->Update(m_worldOku);
		}
		else
		{
			gimmick->Update(m_worldId);
		}
	}
}

void Stage_::RunToSettingState(void)
{
	//ギミックの状態をリセット
	for (Gimmick* gimmick : m_pGimmicks)
	{
		if (gimmick == nullptr)
		{
			continue;
		}
		gimmick->Reset();
	}

	m_stageState = STATE::SETTING;
}



void Stage_::ControllerPlayer(void)
{
	{
		XMFLOAT2 playerPosition = m_playerIcon.GetPosition();

		const XMFLOAT2 stickPos = GetLeftStickPos();

		if (stickPos.x > 0.0f)
		{
			playerPosition.x += PLAYER_MOVE_SPEED;
		}
		else if (stickPos.x < 0.0f)
		{
			playerPosition.x -= PLAYER_MOVE_SPEED;
		}


		if (stickPos.y > 0.0f)
		{
			playerPosition.y -= PLAYER_MOVE_SPEED;
		}
		else if (stickPos.y < 0.0f)
		{
			playerPosition.y += PLAYER_MOVE_SPEED;
		}

		m_playerIcon.SetPosition(playerPosition);
	}

	if (m_pPlayer)
	{
		XMFLOAT2 playerPosition = m_pPlayer->GetPosition();


		const XMFLOAT2 stickPos = GetLeftStickPos();

		if (stickPos.x > 0.0f)
		{
			playerPosition.x += PLAYER_MOVE_SPEED;
		}
		else if (stickPos.x < 0.0f)
		{
			playerPosition.x -= PLAYER_MOVE_SPEED;
		}


		if (stickPos.y > 0.0f)
		{
			playerPosition.y -= PLAYER_MOVE_SPEED;
		}
		else if (stickPos.y < 0.0f)
		{
			playerPosition.y += PLAYER_MOVE_SPEED;
		}

		m_pPlayer->SetPosition(playerPosition);


		//回転
		if (GetStateGamePad(BUTTONSTATE::L1_PRESS))
		{
			m_pPlayer->SetRotation(m_pPlayer->GetRotation() - PLAYER_ROTATION_SPEED);
		}
		else if (GetStateGamePad(BUTTONSTATE::R1_PRESS))
		{
			m_pPlayer->SetRotation(m_pPlayer->GetRotation() + PLAYER_ROTATION_SPEED);
		}


		//キャンセル
		if (GetStateGamePad(BUTTONSTATE::B_TRIGGER))
		{
			delete m_pPlayer;
			m_pPlayer = nullptr;
		}

		//キャンセルと同じタイミングでやったらまずいのでもう一度チェック
		if (m_pPlayer)
		{
			if (GetStateGamePad(BUTTONSTATE::A_TRIGGER))
			{
				SetGimmick(m_pPlayer->GetGimmickType(), m_pPlayer->GetPosition(), m_pPlayer->GetRotation(),false);
				delete m_pPlayer;
				m_pPlayer = nullptr;
			}
		}


		//DrawSpriteText(L" ZR 設置 B 削除", { 120.0f,300.0f }, 1.9f);


	}
	else
	{
		if (GetStateGamePad(BUTTONSTATE::A_TRIGGER))
		{
			//ステージ上のギミックを選択
			const OverlapContext overlap = CheckOverlap(m_playerIcon.GetPosition(), { 50.0f,50.0f }, 0.0f, false);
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


	XMFLOAT2 playerPosition = m_playerIcon.GetPosition();

	XMFLOAT2 playerSize = m_playerIcon.GetSize();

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
	m_playerIcon.SetPosition(playerPosition);

	if (m_pPlayer)
	{

		playerPosition = m_pPlayer->GetPosition();
		playerSize = m_pPlayer->GetSize();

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

		m_pPlayer->SetPosition(playerPosition);
	}
}

void Stage_::KeyboardPlayer(void)
{
	m_playerIcon.SetPosition(GetMousePositionByCamera());

	if (m_pPlayer)
	{
		m_pPlayer->SetPosition(GetMousePositionByCamera());

		if (Keyboard_IsKeyDown(KK_Q))
		{
			m_pPlayer->SetRotation(m_pPlayer->GetRotation() - PLAYER_ROTATION_SPEED);
		}
		if (Keyboard_IsKeyDown(KK_E))
		{
			m_pPlayer->SetRotation(m_pPlayer->GetRotation() + PLAYER_ROTATION_SPEED);
		}

		//配置
		if (GetMouseState(MOUSE::BUTTON_LEFT_UP))
		{
			SetGimmick(m_pPlayer->GetGimmickType(), m_pPlayer->GetPosition(), m_pPlayer->GetRotation(), false);
			delete m_pPlayer;
			m_pPlayer = nullptr;
		}

		//削除
		if (Keyboard_IsKeyTrigger(KK_DELETE))
		{
			delete m_pPlayer;
			m_pPlayer = nullptr;
		}
	}
	else
	{
		//ステージ上のギミックを選択
		const OverlapContext overlap = CheckOverlap(GetMousePositionByCamera(), { 50.0f,50.0f }, 0.0f, false);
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

#ifdef _DEBUG
	
#endif // _DEBUG

}

XMFLOAT2 Stage_::GetMousePositionByCamera(bool isOku)
{
	XMFLOAT2 playerPosition;
	//マウスの座標をカメラに合わせて補正
	const XMINT2 mousePosition = GetMousePosition();
	XMFLOAT3 cameraOffset = GetCamera()->GetOffset();
	if (isOku)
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

Stage_::OverlapContext Stage_::CheckOverlap(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size, float rotation, bool isOku)
{
	b2WorldId worldId;
	if (isOku)
	{
		worldId = m_worldOku;

	}
	else
	{
		worldId = m_worldId;
	}

	//仮想の物体を作成
	b2Polygon box = b2MakeBox(size.x * 0.5f, size.y * 0.5f);
	b2ShapeProxy proxy = b2MakeOffsetProxy(
		box.vertices, box.count, box.radius,
		{ position.x,position.y }, b2MakeRot(rotation));

	//フィルター
	b2QueryFilter filter = b2DefaultQueryFilter();

	//当たり判定の結果
	OverlapContext result;

	//当たり判定を行う
	b2World_OverlapShape(
		worldId,
		{ 0.0f,0.0f },
		&proxy,
		filter,
		OverlapCallback,
		&result);


	return result;
}

void Stage_::DeleteGimmick(b2BodyId bodyId)
{
	for (Gimmick*& gimmick : m_pGimmicks)
	{
		if (gimmick == nullptr)
		{
			continue;
		}

		if (B2_ID_EQUALS(bodyId, gimmick->GetRigidBody()->GetBodyID()))
		{
			gimmick->Destroy();
			break;
		}
	}
}

bool Stage_::OverlapCallback(b2ShapeId shapeID, void* context)
{
	//当たった物体を発見
	OverlapContext* result = static_cast<OverlapContext*>(context);
	result->hit = true;
	result->gimmickOverlap = static_cast<Gimmick*>(b2Shape_GetUserData(shapeID));

	//発見したら終了
	return false;
}
