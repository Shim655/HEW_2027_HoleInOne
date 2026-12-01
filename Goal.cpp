/*
* +-------------------------------------+
* File   : [Goal.cpp]
* Author : 沈揆賢
* Date   : 2026/11/28
*
*
* ゴール
* +-------------------------------------+
*/
#include "Goal.h"
#include "main.h"
#include "sprite.h"
#include "color.h"
using namespace DirectX;


Goal::Goal(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation)
	:Gimmick(GIMMICK_TYPE::GOAL)

{
	GameObject::SetSize(SIZE);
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

	//箱の形に設定
	constexpr float thickness = 20.0f;
	b2Polygon bottom = b2MakeOffsetBox(SIZE.x * 0.5f, thickness, { 0.0f,SIZE.y * 0.5f }, b2Rot_identity);
	b2Polygon left = b2MakeOffsetBox(thickness, 50 * 0.5f, { -SIZE.x * 0.5f,0.0f }, b2Rot_identity);
	b2Polygon right = b2MakeOffsetBox(thickness, 50 * 0.5f, { SIZE.x * 0.5f,0.0f }, b2Rot_identity);

	const b2BodyId bodyId = GameObject::GetRigidBody()->GetBodyID();
	b2CreatePolygonShape(bodyId, &shape, &bottom);
	b2CreatePolygonShape(bodyId, &shape, &left);
	b2CreatePolygonShape(bodyId, &shape, &right);
}

void Goal::Initialize()
{
	GameObject::SetTextureId(L"Asset\\Goal_001.png");
}

void Goal::Finalize()
{
}

void Goal::Update(b2WorldId worldId)
{
	const Gimmick* gimmickHit = HitCheck(worldId);
	if (gimmickHit != nullptr && gimmickHit->GetGimmickType() == GIMMICK_TYPE::BALL)
	{
		
	}
}

void Goal::Draw() const
{
	const RigidBody* rigidBody = GameObject::GetRigidBody();

	DrawSpriteScroll(
		rigidBody->GetPosition(),
		GameObject::GetSize(),
		rigidBody->GetRotation(),
		GameObject::GetTextureID());
}
