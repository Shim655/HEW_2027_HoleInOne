/*
* +-------------------------------------+
* File   : [JumpingPlatform.h]
* Author : íæùÑå´
* Date   : 2026/11/28
*
*
* ÉWÉÉÉìÉvë‰
* +-------------------------------------+
*/
#pragma once

#include "Gimmick.h"
#include "Sound.h"

class JumpingPlatform : public Gimmick
{
public:
	JumpingPlatform();
	JumpingPlatform(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation);

	void Initialize() override;
	void Finalize() override;
	void Draw() const override;
	void Update(b2WorldId worldId) override;

private:
	static constexpr DirectX::XMFLOAT2 SIZE = { 100.0f,100.0f };
	static constexpr float SHAKE_LENGTH = 60.0f;
	static constexpr float SHAKE_TIME = 3.0f;

	float m_shakeCurrentTime = 0.0f;
	float m_shakePower = 0.0f;

	Sound m_se;
};