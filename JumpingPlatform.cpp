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
#include "main.h"
#include "sprite.h"
#include "color.h"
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
	const Gimmick* gimmickHit = HitCheck(worldId);
	if (gimmickHit != nullptr && gimmickHit->GetGimmickType() == GIMMICK_TYPE::BALL)
	{
		const b2BodyId ball = gimmickHit->GetRigidBody()->GetBodyID();
		const b2Vec2 ballVelocity = b2Body_GetLinearVelocity(ball);

		b2Body_SetLinearVelocity(ball, { ballVelocity.x,-500.0f });

		m_se.PlaySE();
	}
}

void JumpingPlatform::Draw() const
{
	const RigidBody* rigidBody = GameObject::GetRigidBody();

	DrawSpriteScroll(
		rigidBody->GetPosition(),
		GameObject::GetSize(),
		rigidBody->GetRotation(),
		GameObject::GetTextureID());
}
