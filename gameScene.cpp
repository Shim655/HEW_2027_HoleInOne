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
#include "main.h"
#include "Camera.h"
#include "worldMap.h"
//#include "stage.h"
//#include "stagePlayer.h"
#include "itemSlider.h"
#include "Stage_Tutorial.h"
#include "Stage_Split.h"
#include "Stage_Mirror.h"
#include "Stage_Warp.h"
#include "Stage_Final.h"

static Stage_* g_stage{ nullptr };

void InitializeGameScene(void)
{
	InitializeCamera(SCENE::GAME);

	//選択したステージのIDを取得
	const STAGE_ID stageId = GetSelectStageId();

	//選択したステージIDに応じたステージを初期化
	switch (stageId)
	{
	case STAGE_ID::TUTORIAL:
		g_stage = new Stage_Tutorial;
		g_stage->InitializeStage(L"StageData\\stage_001.txt");
		break;

	case STAGE_ID::STAGE_1:
		g_stage = new Stage_Split;
		g_stage->InitializeStage(L"StageData\\stage_001.txt");
		break;

	case STAGE_ID::STAGE_2:
		g_stage = new Stage_Mirror;
		g_stage->InitializeStage(L"StageData\\stage_001.txt");
		break;

	case STAGE_ID::STAGE_3:
		g_stage = new Stage_Warp;
		g_stage->InitializeStage(L"StageData\\stage_001.txt");
		break;

	case STAGE_ID::STAGE_4:
		g_stage = new Stage_Final;
		g_stage->InitializeStage(L"StageData\\stage_001.txt");
		break;

	default:
		break;
	}

	g_stage->InitializePlayer();
	InitializeItemSlider();
}

void FinalizeGameScene(void)
{
	g_stage->FinalizeStage();
	g_stage->FinalizePlayer();
	delete g_stage;
	g_stage = nullptr;

	FinalizeItemSlider();
	FinalizeCamera();
}

void UpdateGameScene(void)
{
	UpdateCamera();
	
	if (g_stage->GetStageState() == Stage_::STATE::SETTING)
	{
		g_stage->UpdatePlayer();
		UpdateItemSlider();
	}
	g_stage->UpdateStage();
}

void DrawGameScene(void)
{
	g_stage->DrawStage();

	if (g_stage->GetStageState() == Stage_::STATE::SETTING)
	{
		if (GetItemSliderState() == ITEMSLIDER_STATE::NONE)
		{
			g_stage->DrawPlayer();
		}

		DrawItemSlider();
	}
}

Stage_* GetStage(void)
{
	return g_stage;
}