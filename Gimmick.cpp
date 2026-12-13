/*
* +-------------------------------------+
* File   : [Gimmick.cpp]
* Author : 沈揆賢
* Date   : 2026/11/15
*
*
* 全てのギミックの親クラス
* +-------------------------------------+
*/
#include "Gimmick.h"
#include "sprite.h"

void Gimmick::Draw() const
{
	const RigidBody* rigidBody = GameObject::GetRigidBody();

	DrawSpriteScroll(
		rigidBody->GetPosition(),
		GameObject::GetSize(),
		rigidBody->GetRotation(),
		GameObject::GetTextureID(),
		GameObject::GetColor(),
		m_isOku);
}

Gimmick* Gimmick::HitCheck(b2WorldId worldId)
{
	const b2BodyId myBodyId = GameObject::GetRigidBody()->GetBodyID();

	//Box2Dの衝突判定の結果を取得
	const b2ContactEvents event = b2World_GetContactEvents(worldId);

	//衝突が起きた回数だけ繰り返す
	for (int i = 0;i < event.beginCount; i++)
	{
		const b2ContactBeginTouchEvent touchEvent = event.beginEvents[i];

		Gimmick* objectA = static_cast<Gimmick*>(b2Shape_GetUserData(touchEvent.shapeIdA));
		Gimmick* objectB = static_cast<Gimmick*>(b2Shape_GetUserData(touchEvent.shapeIdB));
		if (objectA == nullptr || objectB == nullptr)
		{
			continue;
		}

		//自分ではないギミックを返す
		if (B2_ID_EQUALS(objectA->GetRigidBody()->GetBodyID(), myBodyId))
		{
			return objectB;
		}
		if (B2_ID_EQUALS(objectB->GetRigidBody()->GetBodyID(), myBodyId))
		{
			return objectA;
		}

	}

	return nullptr;
}

void Gimmick::SetEnable(bool enable)
{
	m_enable = enable;
	const b2BodyId bodyId = GameObject::GetRigidBody()->GetBodyID();
	if (enable)
	{
		b2Body_Enable(bodyId);
	}
	else
	{
		b2Body_Disable(bodyId);
	}
}
