/*
* +-------------------------------------+
* File   : [JumpingPlatform.cpp]
* Author : 沈揆賢
* Date   : 2026/11/28
*
*
* ジャンプ台
* +-------------------------------------+
*/
#include "JumpingPlatform.h"
#include "sprite.h"
using namespace DirectX;


JumpingPlatform::JumpingPlatform()
	:Gimmick(GIMMICK_TYPE::JUMP)
{
	GameObject::SetSize(SIZE);
}

JumpingPlatform::JumpingPlatform(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation)
	:Gimmick(GIMMICK_TYPE::JUMP)
{
	GameObject::SetPosition(position);
	GameObject::SetRotation(rotation);
	GameObject::SetRigidBody(worldId, b2_kinematicBody);//動かないオブジェクトに設定

	//物理属性の設定
	b2ShapeDef shape = b2DefaultShapeDef();
	shape.density = 1.0f;//重さ
	shape.material.friction = 0.0f;//摩擦
	shape.material.restitution = 0.0f;//弾力
	shape.enableContactEvents = true;//衝突判定をオンにする
	shape.userData = this;//衝突判定用のデータ

	//四角形に設定
	b2Polygon boxPolygon = b2MakeBox(SIZE.x * 0.5f, 80 * 0.5f);
	GameObject::SetSize(SIZE);

	const RigidBody* rigidBody = GameObject::GetRigidBody();
	b2CreatePolygonShape(rigidBody->GetBodyID(), &shape, &boxPolygon);

}

void JumpingPlatform::Initialize()
{
	GameObject::SetTextureId(L"Asset\\JumpingPlatform_001.png");
	m_se.SetSound("Asset\\Audio\\SE\\Hitmushroom.wav");
}

void JumpingPlatform::Finalize()
{
}

void JumpingPlatform::Update(b2WorldId worldId)
{
	if (m_sheikCurrentTime > 0.0f)
	{
		m_sheikCurrentTime -= 0.05f;

		if (m_sheikCurrentTime < 0.0f)
		{
			m_sheikCurrentTime = 0.0f;
		}
	}

	m_sheikPower *= 0.9f;

	const Gimmick* gimmickHit = HitCheck(worldId);
	if (gimmickHit != nullptr && gimmickHit->GetGimmickType() == GIMMICK_TYPE::BALL)
	{
		const b2BodyId ball = gimmickHit->GetRigidBody()->GetBodyID();

		const b2Vec2 ballVelocity = b2Body_GetLinearVelocity(ball);

		const float blockRotation = GameObject::GetRotation();

		//ゲームオブジェクトクラスの回転をもとに計算 y は今のところ、無いも同然のものとしています
		b2Vec2 velocity = { 1000.0f * sin(blockRotation), -1000.0f * cos(blockRotation) };

		//b2Body_SetLinearVelocity(ball, { velocity.x,velocity.y });
		b2Body_SetLinearVelocity(ball, {ballVelocity.x + velocity.x,ballVelocity.y + velocity.y});

		m_sheikCurrentTime = SHEIK_TIME;

		m_sheikPower = SHEIK_LENGTH;

		m_se.PlaySE();
	}
}



void JumpingPlatform::Draw() const
{
	const RigidBody* rigidBody = GameObject::GetRigidBody();

	XMFLOAT2 position = {rigidBody->GetPosition().x,rigidBody->GetPosition().y};

	if (m_sheikCurrentTime > 0.0f)
	{
		position.y +=  (sinf(m_sheikCurrentTime) * m_sheikPower);
	}


	DrawSpriteScroll(
		position,
		GameObject::GetSize(),
		rigidBody->GetRotation(),
		GameObject::GetTextureID(),
		GetColor(),
		GetIsOku());
}