/*
* +-------------------------------------+
* File   : [Warp.cpp]
* Author : 沈揆賢
* Date   : 2026/12/10
*
*
* 奥や手前にワープするギミック
* +-------------------------------------+
*/
#include "Warp.h"
//#include "stage.h"
#include "gameScene.h"
using namespace DirectX;

Warp::Warp()
	:Gimmick(GIMMICK_TYPE::WARP)
{
	GameObject::SetSize({ RADIUS * 4.0f,RADIUS * 4.0f });
}

Warp::Warp(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation)
	:Gimmick(GIMMICK_TYPE::WARP)
{
	GameObject::SetSize({ RADIUS * 4.0f,RADIUS * 4.0f });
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

	//円の形に設定
	b2Circle circle;
	circle.center = { 0.0f,0.0f };//中心
	circle.radius = RADIUS;//半径

	const RigidBody* rigidBody = GameObject::GetRigidBody();
	b2CreateCircleShape(rigidBody->GetBodyID(), &shape, &circle);
}

void Warp::Initialize()
{
	GameObject::SetTextureId(L"Asset\\UI_Heart_Full.png");

	/*if (GetIsOku())
	{
		m_warpPair = SetGimmick(GIMMICK_TYPE::BALL, GetPosition(), 0.0f, !GetIsOku());
	}
	else
	{
		m_warpPair = SetGimmick(GIMMICK_TYPE::BALL, GetPosition(), 0.0f, !GetIsOku());
	}*/
}

void Warp::Finalize()
{
}

void Warp::Update(b2WorldId worldId)
{
	Gimmick* gimmickHit = HitCheck(worldId);
	if (gimmickHit != nullptr && gimmickHit->GetGimmickType() == GIMMICK_TYPE::BALL)
	{
		Gimmick* newBall = GetStage()->SetGimmick(GIMMICK_TYPE::BALL, GetPosition(), 0.0f, !GetIsOku());
		newBall->SetOriginal(false);


		if (gimmickHit->GetIsOriginal())
		{
			gimmickHit->SetEnable(false);
		}
		else
		{
			gimmickHit->Destroy();
		}
	}
}
