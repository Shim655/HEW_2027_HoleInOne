/*
* +-------------------------------------+
* File   : [Boost.cpp]
* Author : 沈揆賢
* Date   : 2026/12/02
*
*
* ボールを加速させるギミック
* +-------------------------------------+
*/
#include "Boost.h"
#include "main.h"
#include "sprite.h"
#include "math.h"
using namespace DirectX;

Boost::Boost()
	:Gimmick(GIMMICK_TYPE::BOOST)
{
	GameObject::SetSize(SIZE);
}

Boost::Boost(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation)
	:Gimmick(GIMMICK_TYPE::BOOST)
{
	GameObject::SetSize(SIZE);
	GameObject::SetPosition(position);
	GameObject::SetRotation(rotation);
	GameObject::SetRigidBody(worldId, b2_kinematicBody);//動かないオブジェクトに設定


	//物理属性の設定
	b2ShapeDef shape = b2DefaultShapeDef();
	shape.density = 1.0f;//重さ
	shape.material.friction = 0.5f;//摩擦
	shape.material.restitution = 0.0f;//弾力
	shape.enableContactEvents = true;//衝突判定をオンにする
	shape.userData = this;//衝突判定用のデータ

	//四角形に設定
	b2Polygon boxPolygon = b2MakeBox(SIZE.x * 0.5f, SIZE.y * 0.5f);

	const RigidBody* rigidBody = GameObject::GetRigidBody();
	b2CreatePolygonShape(rigidBody->GetBodyID(), &shape, &boxPolygon);
}

void Boost::Initialize()
{
	GameObject::SetTextureId(L"Asset\\Fade.png");
	m_isTouchBall = false;
}

void Boost::Finalize()
{
}

void Boost::Update(b2WorldId worldId)
{
	const Gimmick* gimmickHit = HitCheck(worldId);
	if (gimmickHit != nullptr && gimmickHit->GetGimmickType() == GIMMICK_TYPE::BALL && m_isTouchBall == false)
	{
		m_isTouchBall = true;

		const b2BodyId ball = gimmickHit->GetRigidBody()->GetBodyID();
		
		const float blockRotation = GameObject::GetRotation();
		
		//ゲームオブジェクトクラスの回転をもとに計算 y は今のところ、無いも同然のものとしています
		b2Vec2 velocity = { 1000.0f * cos(blockRotation), 1000.0f * sin(blockRotation)};


		if (velocity.x == 0.0f)
		{
			velocity.x = 10.0f;
		}

		b2Body_SetLinearVelocity(ball, { velocity.x,velocity.y });
	}
	else
	{
		m_isTouchBall = false;
	}
}

void Boost::Draw() const
{
	const RigidBody* rigidBody = GameObject::GetRigidBody();

	DrawSpriteScroll(
		rigidBody->GetPosition(),
		GameObject::GetSize(),
		rigidBody->GetRotation(),
		GameObject::GetTextureID(),
		GameObject::GetColor());
}
