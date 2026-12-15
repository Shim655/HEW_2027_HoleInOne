/*
* +-------------------------------------+
* File   : [BlockSpike.cpp]
* Author : 小原崚介
* Date   : 2026/12/14
*
*
* 衝突したボールの速度で壊れるブロック
* +-------------------------------------+
*/
#include "BlockSpike.h"
#include "sprite.h"
#include "text.h"

#include "stage.h"

BlockSpike::BlockSpike()
	:Gimmick(GIMMICK_TYPE::BLOCK_SPIKE)
{
	GameObject::SetSize(BLOCK_SIZE);
}

BlockSpike::BlockSpike(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation) : Gimmick(GIMMICK_TYPE::BLOCK_SPIKE)
{
	GameObject::SetPosition(position);
	GameObject::SetRotation(rotation);
	GameObject::SetRigidBody(worldId, b2_kinematicBody);//動かないオブジェクトに設定


	//物理属性の設定
	b2ShapeDef shape = b2DefaultShapeDef();
	shape.density = 2.0f;//重さ
	shape.material.friction = 0.5f;//摩擦
	shape.material.restitution = 0.0f;//弾力
	shape.enableContactEvents = true;//衝突判定をオンにする
	shape.userData = this;//衝突判定用のデータ

	//四角形に設定
	b2Polygon boxPolygon = b2MakeBox(BLOCK_SIZE.x * 0.5f, BLOCK_SIZE.y * 0.5f);
	GameObject::SetSize(BLOCK_SIZE);

	const RigidBody* rigidBody = GameObject::GetRigidBody();
	b2CreatePolygonShape(rigidBody->GetBodyID(), &shape, &boxPolygon);
	b2Body_SetGravityScale(rigidBody->GetBodyID(), 0.0f);
}


void BlockSpike::Initialize()
{
	GameObject::SetTextureId(L"Asset\\Block_002.png");

}

void BlockSpike::Finalize()
{

}

void BlockSpike::Update(b2WorldId worldId)
{
	if (!m_collisioned)
	{
		Gimmick* gimmickHit = HitCheck(worldId);

		if (gimmickHit != nullptr && gimmickHit->GetGimmickType() == GIMMICK_TYPE::BALL)
		{
			//将来はここで消滅アニメーション
			gimmickHit->SetEnable(false);
			///////////////////////////////

			m_collisionTime = 0.0f;

			m_collisioned = true;

			//ここからカウント
			m_prevTime = std::chrono::steady_clock::now();
		}
	}
	else
	{
		if (m_collisionTime >= RETURN_TIME)
		{
			//戻る処理
			STAGE_STATE state = GetStageState();

			if (state == STAGE_STATE::RUN)
			{
				//戻す
				RunToSettingState();

				//連続処理を防ぐために戻す
				m_collisioned = false;
			}
		}
		else
		{

			// deltaTime
			float deltaTime = 0.0f;
			// 現在の時間
			auto currentTime =
				std::chrono::steady_clock::now();

			// 前回からの経過時間を秒で取得
			deltaTime =
				std::chrono::duration<float>(
					currentTime - m_prevTime).count();

			// 時間を更新
			m_prevTime = currentTime;

			// 衝突からの時間を更新
			m_collisionTime += deltaTime;
		}
	}
}

void BlockSpike::Draw() const
{

	const RigidBody* rigidBody = GameObject::GetRigidBody();

	DrawSpriteScroll(
		rigidBody->GetPosition(),
		GameObject::GetSize(),
		rigidBody->GetRotation(),
		GameObject::GetTextureID(),
		GetColor(),
		GetIsOku());

	DrawSpriteText(L"count " + std::to_wstring(m_collisionTime), GameObject::GetPosition());
}

void BlockSpike::Reset(void)
{
	Gimmick::SetEnable(true);
	m_collisionTime = 0.0f;
	m_collisioned = false;
}