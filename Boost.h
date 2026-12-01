/*
* +-------------------------------------+
* File   : [Boost.h]
* Author : 沈揆賢
* Date   : 2026/12/02
*
*
* ボールを加速させるギミック
* +-------------------------------------+
*/
#pragma once

#include "Gimmick.h"

class Boost : public Gimmick
{
public:
	Boost();
	Boost(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation);

	void Initialize() override;
	void Finalize() override;
	void Update(b2WorldId worldId) override;
	void Draw() const override;

private:
	static constexpr DirectX::XMFLOAT2 SIZE = { 200.0f,50.0f };

	bool m_isTouchBall{ false };
};