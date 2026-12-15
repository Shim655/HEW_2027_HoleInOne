/*
* +-------------------------------------+
* File   : [Gimmick.h]
* Author : 沈揆賢
* Date   : 2026/11/15
*
*
* 全てのギミックの親クラス
* +-------------------------------------+
*/
#pragma once

#include "GameObject.h"

enum class GIMMICK_TYPE
{
	NONE,
	BALL,
	GOAL,
	BLOCK,
	JUMP,
	SPLIT,
	BALL_MIRROR,
	WARP,
	BOOST,
	BLOCK_BREAKABLE,
	BALL_BOUNCE,
	BLOCK_SPEED_BREAKABLE,
	BLOCK_SPIKE,
	NUM_GIMMICKS
};

class Gimmick : public GameObject
{
public:
	Gimmick(GIMMICK_TYPE type)
		: m_gimmickType{ type }
	{

	}
	virtual ~Gimmick() {};

	virtual void Initialize() = 0;
	virtual void Finalize() = 0;
	virtual void Update(b2WorldId worldId) = 0;
	virtual void Draw() const;
	virtual void Reset(void) {};

	//衝突したギミックのポインターを返す。衝突してない場合はnullptrを返す。
	Gimmick* HitCheck(b2WorldId worldId);

	void Destroy(void)
	{
		m_isDestroy = true;
	}
	void SetOriginal(bool isOriginal)
	{
		m_isOriginal = isOriginal;
	}
	void SetEnable(bool enable);
	void SetOku(bool isOku)
	{
		m_isOku = isOku;
	}

	GIMMICK_TYPE GetGimmickType(void) const
	{
		return m_gimmickType;
	}
	bool GetIsDestroy(void) const
	{
		return m_isDestroy;
	}
	bool GetIsOriginal(void) const
	{
		return m_isOriginal;
	}
	bool GetEnable(void) const
	{
		return m_enable;
	}
	bool GetIsOku(void) const
	{
		return m_isOku;
	}

private:
	GIMMICK_TYPE m_gimmickType;
	bool m_isDestroy{ false };
	bool m_isOriginal{ true };
	bool m_enable{ true };
	bool m_isOku{ false };
};
