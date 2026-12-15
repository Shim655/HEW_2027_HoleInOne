/*
* +-------------------------------------+
* File   : [BlockSpeedBreakable.h]
* Author : 小原崚介
* Date   : 2026/12/14
*
*
* 衝突したボールの速度で壊れるブロック
* +-------------------------------------+
*/
#pragma once

#include "Gimmick.h"

class BlockSpeedBreakable : public Gimmick
{
public:
	BlockSpeedBreakable();
	BlockSpeedBreakable(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation);

	void Initialize() override;
	void Finalize() override;
	void Update(b2WorldId worldId) override;
	void Draw() const override;
	void Reset(void) override;

private:
	static constexpr DirectX::XMFLOAT2 BLOCK_SIZE = { 200.0f,50.0f };
	static constexpr float BREAK_SPEED = 50.0f;

	//衝突された時の速度を表示するために保持
	float m_collisionSpeed = 0.0f;
};
