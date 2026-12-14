/*
* +-------------------------------------+
* File   : fade[fade.h]
* Author : 山田行人
* Date   : 2026/11/30
*
* フェードイン処理
*
* +-------------------------------------+
*/
#ifndef _FADE_H_
#define _FADE_H_

//列挙体
enum FADE_STATE {
	FADE_NONE = 0,	//動いてない
	FADE_OUT,		//フェードアウト
	FADE_IN,		//フェードイン
	FADE_CLOSEANIM,	//閉まるアニメーション
	FADE_OPENANIM,	//開くアニメーション
	FADE_MAX		//
};

// 構造体宣言
struct FADE {
	DirectX::XMFLOAT2 pos;		// 座標
	DirectX::XMFLOAT2 size;		// サイズ
	DirectX::XMFLOAT4 color;	// 色
	FADE_STATE state;
};

//プロトタイプ宣言
void InitializeFade(void);
void UpdateFade(void);
void DrawFade(void);
void FinalizeFade(void);

void DrawSpriteUVScroll(
	float x, float y, float w, float h,
	unsigned int texNo);

void StartFade(SCENE next);

void NextFadeAnimation(void);

FADE_STATE GetFade(void);

#endif