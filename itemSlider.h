#pragma once
/*
* +-------------------------------------+
* File   : [itemSlider.h]
* Author : 小原崚介
* Date   : 2026/11/30
*
*
* ステージで使うアイテムスライダー playerにgimmickTypeを渡したりする
* +-------------------------------------+
*/
enum class ITEMSLIDER_STATE
{
	NONE,
	SELECT
};
void InitializeItemSlider(void);
void UpdateItemSlider(void);
void FinalizeItemSlider(void);
void DrawItemSlider(void);
void GetGimmickTypeToStick();
void GetGimmickTypeToKeyborad();

ITEMSLIDER_STATE GetItemSliderState();