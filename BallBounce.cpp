/*
* +-------------------------------------+
* File   : [BallBounce.cpp]
* Author : 小原崚介
* Date   : 2026/12/07
*
*
* 触れると弾くボール
* +-------------------------------------+
*/
#include "BallBounce.h"
#include "main.h"
#include "sprite.h"
#include "color.h"
using namespace DirectX;


BallBounce::BallBounce(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation)
	: Gimmick(GIMMICK_TYPE::BALL_BOUNCE)
{
	GameObject::SetPosition(position);
	GameObject::SetRotation(rotation);
	GameObject::SetRigidBody(worldId, b2_kinematicBody);//動かないオブジェクトに設定


	//物理属性の設定
	b2ShapeDef shape = b2DefaultShapeDef();
	shape.density = 1.0f;//重さ
	shape.material.friction = 0.5f;//摩擦
	shape.material.restitution = ELASTICITY;//弾力
	shape.enableContactEvents = true;//衝突判定をオンにする
	shape.userData = this;//衝突判定用のデータ

	//円の形に設定
	b2Circle circle;
	circle.center = { 0.0f,0.0f };//中心
	circle.radius = RADIUS;//半径
	GameObject::SetSize({ circle.radius * 2.0f,circle.radius * 2.0f });

	const RigidBody* rigidBody = GameObject::GetRigidBody();
	b2CreateCircleShape(rigidBody->GetBodyID(), &shape, &circle);
}

void BallBounce::Initialize()
{
	GameObject::SetTextureId(L"Asset\\Ball_001.png");
}

void BallBounce::Finalize()
{
}

void BallBounce::Update(b2WorldId worldId)
{

}

void BallBounce::Draw() const
{
	const RigidBody* rigidBody = GameObject::GetRigidBody();

	DrawSpriteScroll(
		rigidBody->GetPosition(),
		GameObject::GetSize(),
		rigidBody->GetRotation(),
		GameObject::GetTextureID(),
		GameObject::GetColor());
}
