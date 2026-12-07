/*
* +-------------------------------------+
* File   : [BlockBreakable.h]
* Author : 小原崚介
* Date   : 2026/12/07
*
*
* 重さで壊れるブロック
* +-------------------------------------+
*/
#pragma once

#include "Block.h"


class BlockBreakable : public Gimmick
{
public:
	BlockBreakable();
	BlockBreakable(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation,int breakCount);

	void Initialize() override;
	void Finalize() override;
	void Update(b2WorldId worldId) override;
	void Draw() const override;
	void Reset(void) override;

private:
	static constexpr DirectX::XMFLOAT2 BLOCK_SIZE = { 200.0f,50.0f };
	static constexpr float BREAK_LIMIT = 2.0f;

	DirectX::XMFLOAT2 m_originPosition = { 0.0f,0.0f };
	float m_originRotation = 0.0f;
	int m_breakCount = 0;

};
