/*
* +-------------------------------------+
* File   : [Block.h]
* Author : íæùÑå´
* Date   : 2026/11/15
*
*
* ÉuÉçÉbÉN
* +-------------------------------------+
*/
#pragma once

#include "Gimmick.h"

class Block : public Gimmick
{
public:
	Block();
	Block(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation);

	void Initialize() override;
	void Finalize() override;
	void Update(b2WorldId worldId) override;
	void Draw() const override;

private:
	static constexpr DirectX::XMFLOAT2 BLOCK_SIZE = { 200.0f,50.0f };
};