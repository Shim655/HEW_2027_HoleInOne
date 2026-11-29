/*
* +-------------------------------------+
* File   : [Goal.h]
* Author : íæùÑå´
* Date   : 2026/11/28
*
*
* ÉSÅ[Éã
* +-------------------------------------+
*/
#pragma once

#include "Gimmick.h"

class Goal : public Gimmick
{
public:
	Goal(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation);

	void Initialize() override;
	void Finalize() override;
	void Update(b2WorldId worldId) override;
	void Draw() const override;

private:
	static constexpr DirectX::XMFLOAT2 SIZE = { 100.0f,100.0f };
};