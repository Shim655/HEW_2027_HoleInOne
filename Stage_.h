/*
* +-------------------------------------+
* File   : [Stage_.h]
* Author : 沈揆賢
* Date   : 2026/12/15
*
*
* 全てのステージの親クラス
* ステージの共通処理
* 
* +-------------------------------------+
*/
#pragma once

class Gimmick;

class Stage_
{
public:
	Stage_() = default;
	virtual ~Stage_() = default;

	virtual void Initialize(const wchar_t* fileName);
	virtual void Finalize(void);
	virtual void Update(void);
	virtual void Draw(void) const;

protected:
	static constexpr int MAX_GIMMICK = 100;

private:
	Gimmick* m_gimmicks[MAX_GIMMICK]{ nullptr };
};
