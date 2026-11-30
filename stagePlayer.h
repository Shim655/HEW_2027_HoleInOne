/*
* +-------------------------------------+
* File   : [stagePlayer.h]
* Author : 沈揆賢
* Date   : 2026/11/29
*
*
* ステージ上のプレイヤー
* +-------------------------------------+
*/
#pragma once

#include "Gimmick.h"

void InitializeStagePlayer(void);
void FinalizeStagePlayer(void);
void UpdateStagePlayer(void);
void DrawStagePlayer(void);
void PlayerGetGimmick(GIMMICK_TYPE type);