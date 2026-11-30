/*
* +-------------------------------------+
* File   : [Split.cpp]
* Author : 沈揆賢
* Date   : 2026/11/28
*
*
* ボールを分裂させるギミック
* +-------------------------------------+
*/
#include "Split.h"
#include "main.h"
#include "sprite.h"
#include "color.h"
#include "stage.h"
using namespace DirectX;

Split::Split()
	:Gimmick(GIMMICK_TYPE::SPLIT)
{
	GameObject::SetSize({ RADIUS * 2.0f,RADIUS * 2.0f });
}

Split::Split(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation)
	:Gimmick(GIMMICK_TYPE::SPLIT)
{
	GameObject::SetPosition(position);
	GameObject::SetRotation(rotation);
	GameObject::SetRigidBody(worldId, b2_kinematicBody);


	//物理属性の設定
	b2ShapeDef shape = b2DefaultShapeDef();
	shape.density = 1.0f;//重さ
	shape.material.friction = 0.5f;//摩擦
	shape.material.restitution = 0.1f;//弾力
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

void Split::Initialize()
{
	GameObject::SetTextureId(L"Asset\\UI_Arrow.png");
}

void Split::Finalize()
{
}

void Split::Update(b2WorldId worldId)
{
	Gimmick* gimmickHit = HitCheck(worldId);
	if (gimmickHit != nullptr && gimmickHit->GetGimmickType() == GIMMICK_TYPE::BALL)
	{
		const XMFLOAT2 position = gimmickHit->GetRigidBody()->GetPosition();



		Gimmick* originalBall = SetGimmick(GIMMICK_TYPE::BALL, { position.x,position.y - 15.0f }, 0.0f, { 70.0f,-250.0f });

		if (originalBall != nullptr)
		{
			originalBall->SetOriginal(true);

			gimmickHit->SetEnable(false);

		}

		Gimmick* newBall = SetGimmick(GIMMICK_TYPE::BALL, { position.x,position.y - 15.0f }, 0.0f, { -70.0f,-250.0f });
		if (newBall != nullptr)
		{
			newBall->SetOriginal(false);
		}
	}
}

void Split::Draw() const
{
	const RigidBody* rigidBody = GameObject::GetRigidBody();

	DrawSpriteScroll(
		rigidBody->GetPosition(),
		GameObject::GetSize(),
		rigidBody->GetRotation(),
		GameObject::GetTextureID());
}
