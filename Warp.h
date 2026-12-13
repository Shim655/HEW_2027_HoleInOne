/*
* +-------------------------------------+
* File   : [Warp.h]
* Author : 沈揆賢
* Date   : 2026/12/10
*
*
* 奥や手前にワープするギミック
* +-------------------------------------+
*/
#pragma once

#include "Gimmick.h"

class Warp : public Gimmick
{
public:
	Warp();
	Warp(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation);

	void Initialize() override;
	void Finalize() override;
	void Update(b2WorldId worldId) override;

private:
	static constexpr float RADIUS = 25.0f;

	Gimmick* m_warpPair{ nullptr };
};