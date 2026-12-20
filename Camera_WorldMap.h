/*
* +-------------------------------------+
* File   : [Camera_WorldMap.h]
* Author : 沈揆賢
* Date   : 2026/12/20
*
*
* ワールドマップのカメラ
*
* +-------------------------------------+
*/
#pragma once
#include "Camera.h"

class Camera_WorldMap : public Camera
{
public:
	void Initialize(void) override;
	void Update(void) override;
};
