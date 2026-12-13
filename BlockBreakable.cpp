/*
* +-------------------------------------+
* File   : [BlockBreakable.cpp]
* Author : 小原崚介
* Date   : 2026/12/07
*
*
* 重さで壊れるブロック
* +-------------------------------------+
*/
#include "BlockBreakable.h"
#include "sprite.h"
#include "text.h"
#include "stage.h"


BlockBreakable::BlockBreakable()
	:Gimmick(GIMMICK_TYPE::BLOCK_BREAKABLE)
{
	GameObject::SetSize(BLOCK_SIZE);
}

BlockBreakable::BlockBreakable(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation,int breakCount)  : Gimmick(GIMMICK_TYPE::BLOCK_BREAKABLE), m_breakCount(breakCount)
{
	GameObject::SetPosition(position);
	GameObject::SetRotation(rotation);
	GameObject::SetRigidBody(worldId, b2_dynamicBody);//動かないオブジェクトに設定

	m_originPosition = GameObject::GetPosition();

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

	
	m_originRotation = rigidBody->GetRotation();
}


void BlockBreakable::Initialize()
{
	GameObject::SetTextureId(L"Asset\\Block_002.png");
}

void BlockBreakable::Finalize()
{

}

void BlockBreakable::Update(b2WorldId worldId)
{
	const RigidBody* rigitBody = GameObject::GetRigidBody();

	const DirectX::XMFLOAT2 position = rigitBody->GetPosition();

	if (m_originPosition.x != position.x)
	{
		b2Body_SetTransform(rigitBody->GetBodyID(), { m_originPosition.x,rigitBody->GetPosition().y}, b2MakeRot(0.0f));
	}

	if (m_originPosition.y + BREAK_LIMIT < position.y)
	{
		Gimmick::SetEnable(false);
	}
	


	b2Body_SetTransform(rigitBody->GetBodyID(), {rigitBody->GetPosition().x,rigitBody->GetPosition().y}, b2MakeRot(GameObject::GetRigidBody()->GetRotation()));

	b2Body_SetAngularVelocity(rigitBody->GetBodyID(), 0.0f);


	if (m_originPosition.y < position.y)
	{
		b2Body_SetLinearVelocity(rigitBody->GetBodyID(), { 0.0f,-1.0f });

	}


	if (m_originPosition.y > position.y)
	{
		b2Body_SetLinearVelocity(rigitBody->GetBodyID(), { 0.0f,0.0f });

	}
}


void BlockBreakable::Draw() const
{
	const RigidBody* rigidBody = GameObject::GetRigidBody();

	DrawSpriteScroll(
		rigidBody->GetPosition(),
		GameObject::GetSize(),
		rigidBody->GetRotation(),
		GameObject::GetTextureID(),
		GetColor(),
		GetIsOku());
	DrawSpriteText(L"count " + std::to_wstring(GameObject::GetRigidBody()->GetPosition().y - m_originPosition.y), m_originPosition);
}


void BlockBreakable::Reset(void)
{
	Gimmick::SetEnable(true);

	const b2BodyId bodyId = GameObject::GetRigidBody()->GetBodyID();
	b2Body_SetTransform(bodyId, { m_originPosition.x,m_originPosition.y },b2MakeRot(0.0f));
	b2Body_SetLinearVelocity(bodyId, { 0.0f,0.0f });
	b2Body_SetAngularVelocity(bodyId, 0.0f);
}