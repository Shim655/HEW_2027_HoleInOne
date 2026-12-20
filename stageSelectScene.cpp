/*
* +-------------------------------------+
* File   : ステージセレクトシーン[stageSelectScene.cpp]
* Author : 小原崚介
* Date   : 2026/11/20
*
*ステージセレクトシーン
*
* +-------------------------------------+
*/
#include "main.h"
#include "Camera.h"
#include "worldMap.h"

void InitializeStageSelectScene(void)
{
	InitializeCamera(SCENE::STAGE_SELECT);

	InitializeWorldMap();
}

void FinalizeStageSelectScene(void)
{
	FinalizeWorldMap();
	FinalizeCamera();
}

void UpdateStageSelectScene(void)
{
	UpdateCamera();
	UpdateWorldMap();

}

void DrawStageSelectScene(void)
{
	DrawWorldMap();
}
