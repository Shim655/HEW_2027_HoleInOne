/*
* +-------------------------------------+
* File   : fade[fade.cpp]
* Author : 山田行人
* Date   : 2026/11/30
*
* フェード処理
*
* +-------------------------------------+
*/
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "fade.h"

#define FADE_SPEED (0.05f)	// フェードの速さ

static FADE  fade;									// フェードの実体
static int   FadeTextureId = TEXTURE_INVALID_ID;	// テクスチャID
static SCENE nextscene;								// 次のシーン

void InitializeFade(void)
{
	fade.pos = DirectX::XMFLOAT2(960.0f, 540.0f);
	fade.size = DirectX::XMFLOAT2(1920.0f, 1080.0f);
	fade.color = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 0.0f);	// 黒 0,0,0 白なら 1,1,1）
	fade.state = FADE_NONE;

	FadeTextureId = LoadTexture(L"asset\\Fade.png");
}

void UpdateFade(void)
{
	switch (fade.state)
	{
	case FADE_OUT:
		fade.color.w += FADE_SPEED;
		if (fade.color.w >= 1.0f)
		{
			fade.color.w = 1.0f;
			fade.state = FADE_IN;	// 先に状態を変えておく
			SetScene(nextscene);	// 真っ暗なうちにシーンを切り替える
		}
		break;

	case FADE_IN:
		fade.color.w -= FADE_SPEED;
		if (fade.color.w <= 0.0f)
		{
			fade.color.w = 0.0f;
			fade.state = FADE_NONE;
		}
		break;

	default:
		break;
	}
}

void DrawFade(void)
{
	if (fade.state == FADE_NONE) return;	// フェード中でなければ描かない

	DrawSprite(
		DirectX::XMFLOAT2(fade.pos.x, fade.pos.y),		// 座標
		DirectX::XMFLOAT2(fade.size.x, fade.size.y),	// サイズ
		0.0f,											// 回転なし
		FadeTextureId,									// テクスチャID
		DirectX::XMFLOAT4(fade.color.x, fade.color.y, fade.color.z, fade.color.w)	// 色
	);
}

void FinalizeFade(void)
{
	if (FadeTextureId != TEXTURE_INVALID_ID)
	{
		ReleaseTexture(FadeTextureId);
		FadeTextureId = TEXTURE_INVALID_ID;
	}
}

void StartFade(SCENE next)
{
	if (fade.state != FADE_NONE) return;	// フェード中は受け付けない

	fade.color.w = 0.0f;
	fade.state = FADE_OUT;
	nextscene = next;
}

FADE_STATE GetFade(void)
{
	return fade.state;
}