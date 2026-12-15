/*
* +-------------------------------------+
* File   : [BlockSpeedBreakable.cpp]
* Author : 小原崚介
* Date   : 2026/12/14
*
*
* 衝突したボールの速度で壊れるブロック
* +-------------------------------------+
*/
#include "BlockSpeedBreakable.h"
#include "sprite.h"
#include "text.h"
#include "stage.h"

BlockSpeedBreakable::BlockSpeedBreakable()
	:Gimmick(GIMMICK_TYPE::BLOCK_SPEED_BREAKABLE)
{
	GameObject::SetSize(BLOCK_SIZE);
}

BlockSpeedBreakable::BlockSpeedBreakable(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation) : Gimmick(GIMMICK_TYPE::BLOCK_SPEED_BREAKABLE)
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


void BlockSpeedBreakable::Initialize()
{
	GameObject::SetTextureId(L"Asset\\Block_002.png");
}

void BlockSpeedBreakable::Finalize()
{

}

void BlockSpeedBreakable::Update(b2WorldId worldId)
{

	const Gimmick* gimmickHit = HitCheck(worldId);

	if (gimmickHit != nullptr && gimmickHit->GetGimmickType() == GIMMICK_TYPE::BALL)
	{
		const b2BodyId ball = gimmickHit->GetRigidBody()->GetBodyID();

		const b2Vec2 ballVelocity = b2Body_GetLinearVelocity(ball);

		//二次元ベクトルの速さを求める
		float ballSpeed = sqrtf(ballVelocity.x * ballVelocity.x + ballVelocity.y * ballVelocity.y);

		m_collisionSpeed = ballSpeed;
		//速さが基準値を超えていたら壊す
		if (ballSpeed >= BREAK_SPEED)
		{
			Gimmick::SetEnable(false);
		}
	}

}

void BlockSpeedBreakable::Draw() const
{

	const RigidBody* rigidBody = GameObject::GetRigidBody();

	DrawSpriteScroll(
		rigidBody->GetPosition(),
		GameObject::GetSize(),
		rigidBody->GetRotation(),
		GameObject::GetTextureID(),
		GetColor(),
		GetIsOku());

	DrawSpriteText(L"count " + std::to_wstring(m_collisionSpeed), GameObject::GetPosition());
}

void BlockSpeedBreakable::Reset(void)
{
	Gimmick::SetEnable(true);
}