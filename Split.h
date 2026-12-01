/*
* +-------------------------------------+
* File   : [Split.h]
* Author : 沈揆賢
* Date   : 2026/11/28
*
*
* ボールを分裂させるギミック
* +-------------------------------------+
*/
#pragma once

#include "Gimmick.h"
#include "Sound.h"

class Split : public Gimmick
{
public:
	Split();
	Split(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation);

	void Initialize() override;
	void Finalize() override;
	void Update(b2WorldId worldId) override;
	void Draw() const override;

private:
	static constexpr float RADIUS = 25.0f;
	static constexpr DirectX::XMFLOAT2 IMAGE_SIZE = { 100.0f,100.0f };

	Sound m_se;
};