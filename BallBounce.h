/*
* +-------------------------------------+
* File   : [BallBounce.h]
* Author : è¨å¥õ√âÓ
* Date   : 2026/12/07
*
*
* êGÇÍÇÈÇ∆íeÇ≠É{Å[Éã
* +-------------------------------------+
*/
#pragma once

#include "Gimmick.h"

class BallBounce : public Gimmick
{
public:
	BallBounce(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation);

	void Initialize() override;
	void Finalize() override;
	void Update(b2WorldId worldId) override;
	void Draw() const override;
	

private:
	static constexpr float RADIUS = 25.0f;
	
	static constexpr float ELASTICITY = 25.0f;
};