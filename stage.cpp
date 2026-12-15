//Box2Dライブラリーライセンス
/*
MIT License

Copyright (c) 2022 Erin Catto

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/

/*
* +-------------------------------------+
* File   : [stage.cpp]
* Author : 小原崚介
* Date   : 2026/11/20
*
*
* ステージIDを受け取り、ステージの初期化、更新、描画、後始末を行う
*
* +-------------------------------------+
*/
#include <cassert>
#include <fstream>
#include <sstream>
#include <box2d.h>
#include "main.h"
#include "camera.h"
#include "keyboard.h"
#include "mouse.h"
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
#include "stage.h"
#include "StageData.h"
#include "text.h"
#include "gamePadControl.h"
using namespace DirectX;


static constexpr int MAX_GIMMICK = 100;


static Gimmick* g_pGimmicks[MAX_GIMMICK]{ nullptr };
static STAGE_STATE g_stageState{ STAGE_STATE::SETTING };

//Box2Dの物理エンジン用の変数
//Box2DはIDでオブジェクトを管理している
static b2WorldId g_worldId;
static b2WorldId g_worldOku;
static b2Vec2 g_gravity{ 0.0f,0.0f };


//-------------------------------------
//ここからプロトタイプ宣言
static void Setting(void);
static void Run(void);
static void LoadStageData(STAGE_ID id);
static bool OverlapCallback(b2ShapeId shapeID, void* context);

//ここまで
//-------------------------------------

void InitializeStage(STAGE_ID id)
{
	LoadStageData(id);

	SetGimmick(GIMMICK_TYPE::BLOCK_SPIKE, { 300.0f,500.0f }, 30.0f,false);
	
	//SetGimmick(GIMMICK_TYPE::BLOCK_BREAKABLE, { 300.0f,500.0f }, 0.0f);

	//SetGimmick(GIMMICK_TYPE::BALL_BOUNCE, { 600.0f,400.0f }, 0.0f);

	g_stageState = STAGE_STATE::SETTING;
}

void FinalizeStage(void)
{
	for (int i = 0;i < MAX_GIMMICK;i++)
	{
		if (g_pGimmicks[i])
		{
			delete g_pGimmicks[i];
			g_pGimmicks[i] = nullptr;
		}
	}

	//Box2dのWorldを破壊
	b2DestroyWorld(g_worldId);
	b2DestroyWorld(g_worldOku);
}

void UpdateStage(void)
{
	switch (g_stageState)
	{
	case STAGE_STATE::SETTING:
		Setting();
		break;

	case STAGE_STATE::RUN:
		Run();
		break;

	default:
		break;
	}

	//破壊状態になったギミックを実際に破壊する
	for (Gimmick*& gimmick : g_pGimmicks)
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


#if _DEBUG

	if (GetStateGamePad(BUTTONSTATE::MENU_TRIGGER))
	{
		SetScene(SCENE::STAGE_SELECT);

	}
	if (Keyboard_IsKeyTrigger(KK_ESCAPE))
	{
		SetScene(SCENE::STAGE_SELECT);
	}

#endif
}

void DrawStage(void)
{
	//奥
	for (const Gimmick* gimmick : g_pGimmicks)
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
	for (const Gimmick* gimmick : g_pGimmicks)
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
	for (const Gimmick* gimmick : g_pGimmicks)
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
	for (const Gimmick* gimmick : g_pGimmicks)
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

#if _DEBUG
	//DrawSpriteText(L"重力",{40.0f,600.0f},1.2f);

	//重力表示
	//DrawSpriteText(L"x = " + std::to_wstring(g_stageData[g_stageId].m_gravity.x) + L" y = " + std::to_wstring(g_stageData[g_stageId].m_gravity.y), {150.0f,600.0f}, 1.2f);

	//DrawSpriteText(L"ESC でステージセレクトに戻るよ!", { 400.0f,40.0f },1.5f);
#endif
}

void DeleteGimmick(b2BodyId bodyId)
{
	for (Gimmick*& gimmick : g_pGimmicks)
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

void DeleteAllStageGimmicks(void)
{
	for (Gimmick*& gimmick : g_pGimmicks)
	{
		if (gimmick == nullptr)
		{
			continue;
		}

		gimmick->Destroy();
	}
}

STAGE_STATE GetStageState(void)
{
	return g_stageState;
}

Gimmick* SetGimmick(GIMMICK_TYPE type, DirectX::XMFLOAT2 position, float rotation, bool isOku, DirectX::XMFLOAT2 linearVelocity)
{
	b2WorldId worldId;
	if (isOku)
	{
		worldId = g_worldOku;

	}
	else
	{
		worldId = g_worldId;
	}

	for (int i = 0;i < MAX_GIMMICK;i++)
	{
		if (g_pGimmicks[i])
		{
			continue;
		}

		switch (type)
		{
		case GIMMICK_TYPE::BALL:
			g_pGimmicks[i] = new Ball(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::GOAL:
			g_pGimmicks[i] = new Goal(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::BLOCK:
			g_pGimmicks[i] = new Block(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::JUMP:
			g_pGimmicks[i] = new JumpingPlatform(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::SPLIT:
			g_pGimmicks[i] = new Split(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::WARP:
			g_pGimmicks[i] = new Warp(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::BOOST:
			g_pGimmicks[i] = new Boost(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::BLOCK_BREAKABLE:
			g_pGimmicks[i] = new BlockBreakable(worldId, position, rotation, 1);
			break;
		case GIMMICK_TYPE::BALL_BOUNCE:
			g_pGimmicks[i] = new BallBounce(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::BLOCK_SPEED_BREAKABLE:
			g_pGimmicks[i] = new BlockSpeedBreakable(worldId, position, rotation);
		case GIMMICK_TYPE::BLOCK_SPIKE:
			g_pGimmicks[i] = new BlockSpike(worldId, position, rotation);
			break;
		default:
			break;
		}

		if (g_pGimmicks[i])
		{
			g_pGimmicks[i]->Initialize();
			g_pGimmicks[i]->SetOku(isOku);
			b2Body_SetLinearVelocity(g_pGimmicks[i]->GetRigidBody()->GetBodyID(), { linearVelocity.x,linearVelocity.y });
			return g_pGimmicks[i];
		}
	}

	return nullptr;
}

OverlapContext CheckOverlap(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size, float rotation, bool isOku)
{
	b2WorldId worldId;
	if (isOku)
	{
		worldId = g_worldOku;

	}
	else
	{
		worldId = g_worldId;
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

void Setting(void)
{
	if (GetGamePadState().IsConnected())
	{
		if (GetStateGamePad(BUTTONSTATE::Y_TRIGGER))
		{
			g_stageState = STAGE_STATE::RUN;
		}
	}
	else
	{
		if (Keyboard_IsKeyTrigger(KK_ENTER))
		{
			g_stageState = STAGE_STATE::RUN;
		}
	}
}

void RunToSettingState()
{
	//ギミックの状態をリセット
	for (Gimmick* gimmick : g_pGimmicks)
	{
		if (gimmick == nullptr)
		{
			continue;
		}
		gimmick->Reset();
	}

	g_stageState = STAGE_STATE::SETTING;
}
void Run(void)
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
		//一時メモ コントローラーの処理と重複するのでリセット処理はstatic関数化しました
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

	b2World_Step(g_worldId, timeStep, subStepCount);
	b2World_Step(g_worldOku, timeStep, subStepCount);

	//ここまで
	//-------------------------------------

	for (Gimmick* gimmick : g_pGimmicks)
	{
		if (gimmick == nullptr || gimmick->GetEnable() == false || gimmick->GetIsDestroy())
		{
			continue;
		}

		if (gimmick->GetIsOku())
		{
			gimmick->Update(g_worldOku);
		}
		else
		{
			gimmick->Update(g_worldId);
		}
	}
}

void LoadStageData(STAGE_ID id)
{
	std::ifstream stageData;
	switch (id)
	{
	case STAGE_ID::TUTORIAL:
		stageData.open(L"StageData\\stage_001.txt");
		break;
	case STAGE_ID::STAGE_1:
		stageData.open(L"StageData\\stage_000.txt");
		break;
	case STAGE_ID::STAGE_2:
		stageData.open(L"StageData\\stage_000.txt");
		break;
	case STAGE_ID::STAGE_3:
		stageData.open(L"StageData\\stage_000.txt");
		break;
	case STAGE_ID::STAGE_4:
		stageData.open(L"StageData\\stage_000.txt");
		break;
	case STAGE_ID::STAGE_5:
		stageData.open(L"StageData\\stage_000.txt");
		break;
	default:
		break;
	}
	assert(stageData.is_open());

	std::string line;
	char comma;
	char enter;

	//重力データ
	std::getline(stageData, line);
	std::stringstream ss(line);
	ss >> g_gravity.x;
	ss >> comma;
	ss >> g_gravity.y;
	ss >> enter;

	//-------------------------------------
	//ここからBox2Dを使った物理エンジンの設定
	//Worldを作成
	b2WorldDef world = b2DefaultWorldDef();

	//重力設定
	world.gravity = g_gravity;
	g_worldId = b2CreateWorld(&world);
	g_worldOku = b2CreateWorld(&world);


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
}

bool OverlapCallback(b2ShapeId shapeID, void* context)
{
	//当たった物体を発見
	OverlapContext* result = static_cast<OverlapContext*>(context);
	result->hit = true;
	result->gimmickOverlap = static_cast<Gimmick*>(b2Shape_GetUserData(shapeID));

	//発見したら終了
	return false;
}
