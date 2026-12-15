/*
* +-------------------------------------+
* File   : [BlockSpeedBreakable.h]
* Author : 小原崚介
* Date   : 2026/12/14
*
*
* 衝突したボールを壊すブロック
* +-------------------------------------+
*/
#pragma once

#include "Gimmick.h"
#include <chrono> //deltaTime取得用

class BlockSpike : public Gimmick
{
public:
	BlockSpike();
	BlockSpike(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation);

	void Initialize() override;
	void Finalize() override;
	void Update(b2WorldId worldId) override;
	void Draw() const override;
	void Reset(void) override;

private:
	static constexpr DirectX::XMFLOAT2 BLOCK_SIZE = { 200.0f,50.0f };
	static constexpr float RETURN_TIME = 3.0f;

	bool m_collisioned = false;

	std::chrono::steady_clock::time_point m_prevTime;

	//衝突された時からの経過時間を表示するために保持
	float m_collisionTime = 0.0f;
};
