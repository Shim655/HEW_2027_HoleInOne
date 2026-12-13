/*
* +-------------------------------------+
* File   : É|ÉäÉSÉìï`âÊ[sprite.h]
* Author : íæùÑå´
* Date   : 2026/10/10
*
*
*
* +-------------------------------------+
*/
#pragma once

#include <DirectXMath.h>
#include "Animation.h"

void InitSprite(void);
void UninitSprite(void);

void DrawSprite(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size, float rotation, int textureID, DirectX::XMFLOAT4 color = { 1.0f,1.0f,1.0f,1.0f });
void DrawSpriteScroll(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size, float rotation, int textureID, DirectX::XMFLOAT4 color = { 1.0f,1.0f,1.0f,1.0f }, bool isOku = false);
void DrawSpriteZoom(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size, float rotation, int textureID, DirectX::XMFLOAT4 color);
void DrawSpriteCirclePercentScroll(DirectX::XMFLOAT2 position, float radius, int percent, int textureID);
void DrawSpriteAnimeScroll(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size, float rotation, const Animation& animation, bool flip, DirectX::XMFLOAT4 color = { 1.0f,1.0f,1.0f,1.0f });
