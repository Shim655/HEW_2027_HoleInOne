/*
* +-------------------------------------+
* File   : [Stage_.h]
* Author : 沈揆賢
* Date   : 2026/12/15
*
*
* 全てのステージの親クラス
* ステージの共通処理をまとめる
*
* +-------------------------------------+
*/
#pragma once
#include <DirectXMath.h>
#include <box2d.h>
#include "GameObject.h"
class Gimmick;
enum class GIMMICK_TYPE;

class Stage_
{
public:
	enum class STATE
	{
		SETTING,
		RUN
	};

	Stage_() = default;
	virtual ~Stage_() = default;

	//ステージの処理
	virtual void InitializeStage(const wchar_t* fileName);
	virtual void FinalizeStage(void);
	virtual void UpdateStage(void);
	virtual void DrawStage(void) const;

	//プレイヤーの処理
	virtual void InitializePlayer(void);
	virtual void FinalizePlayer(void);
	virtual void UpdatePlayer(void);
	virtual void DrawPlayer(void) const;

	Gimmick* SetGimmick(GIMMICK_TYPE type, DirectX::XMFLOAT2 position, float rotation, bool isOku, DirectX::XMFLOAT2 linearVelocity = { 0.0f,0.0f });
	void PlayerGetGimmick(GIMMICK_TYPE type);

	STATE GetStageState(void) const
	{
		return m_stageState;
	}

protected:
	static constexpr int MAX_GIMMICK = 100;
	static constexpr float PLAYER_MOVE_SPEED = 3.0f;
	static constexpr float PLAYER_ROTATION_SPEED = 0.03f;


	//Box2DのWorldの外でWorld内の物体との当たり判定の結果を保存する構造体
	struct OverlapContext
	{
		bool hit{ false };
		Gimmick* gimmickOverlap{ nullptr };
	};

	virtual void Setting(void);
	virtual void Run(void);
	virtual void RunToSettingState(void);


	virtual void ControllerPlayer(void);
	virtual void KeyboardPlayer(void);
	DirectX::XMFLOAT2 GetMousePositionByCamera(bool isOku = false);

	//ステージ内のギミックと被っているか判定する。当たったギミックのポインターを取得できる。
	OverlapContext CheckOverlap(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size, float rotation, bool isOku);

	void DeleteGimmick(b2BodyId bodyId);

	Gimmick* m_pGimmicks[MAX_GIMMICK]{ nullptr };
	Gimmick* m_pPlayer{ nullptr };

	b2WorldId m_worldId;
private:
	static bool OverlapCallback(b2ShapeId shapeID, void* context);


	//ステージ
	
	b2WorldId m_worldOku;
	STATE m_stageState{ STATE::SETTING };

	//プレイヤー
	GameObject m_playerIcon;
};
