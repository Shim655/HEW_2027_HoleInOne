/*
* +-------------------------------------+
* File   : ゲームシーン[gameScene.h]
* Author : 沈揆賢
* Date   : 2026/11/15
*
*
*
* +-------------------------------------+
*/
#include "camera.h"
#include "worldMap.h"
#include "stage.h"
#include "stagePlayer.h"
#include "itemSlider.h"
void InitializeGameScene(void)
{
	InitializeCamera();

	//選択したステージのIDを取得
	const STAGE_ID stageId = GetSelectStageId();

	//選択したステージIDに応じたステージを初期化
	InitializeStage(stageId);


	InitializeStagePlayer();

	InitializeItemSlider();
}

void FinalizeGameScene(void)
{
	FinalizeStage();
	FinalizeStagePlayer();
	FinalizeItemSlider();
}

void UpdateGameScene(void)
{
	UpdateCamera();
	if (GetStageState() == STAGE_STATE::SETTING)
	{
		UpdateStagePlayer();

		UpdateItemSlider();
	}
	UpdateStage();
}

void DrawGameScene(void)
{
	DrawStage();
	if (GetStageState() == STAGE_STATE::SETTING)
	{
		if (GetItemSliderState() == ITEMSLIDER_STATE::NONE)
		{
			DrawStagePlayer();
		}

		DrawItemSlider();
	}
}
