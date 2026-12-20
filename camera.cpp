/*
* +-------------------------------------+
* File   : [Camera.cpp]
* Author : 沈揆賢
* Date   : 2026/12/20
*
*
* カメラ制御
* カメラに特別な挙動をさせる場合、Cameraクラスを継承して、
* Update関数などをoverrideする。
*
* +-------------------------------------+
*/
#include <DirectXMath.h>
#include <memory>
#include "renderer.h"
#include "keyboard.h"
#include "mouse.h"
#include "gamePadControl.h"
#include "itemSlider.h"
#include "main.h"
#include "Camera.h"
#include "Camera_WorldMap.h"
using namespace DirectX;

std::unique_ptr<Camera> g_camera{ nullptr };

const Camera* GetCamera(void)
{
	return g_camera.get();
}

void InitializeCamera(SCENE scene)
{
	if (g_camera)
	{
		g_camera.reset(nullptr);
	}

	switch (scene)
	{
	case SCENE::NONE:
		break;
	case SCENE::TITLE:
		break;
	case SCENE::STAGE_SELECT:
		g_camera = std::make_unique<Camera_WorldMap>();
		break;
	case SCENE::SCENE_ANIM:
		break;
	case SCENE::GAME:
		g_camera = std::make_unique<Camera>();
		break;
	case SCENE::RESULT:
		break;
	default:
		break;
	}

	g_camera->Initialize();
}

void FinalizeCamera(void)
{
	g_camera.reset(nullptr);
}

void UpdateCamera(void)
{
	g_camera->Update();
}

void Camera::Initialize(void)
{
	m_offset = { 0.0f,0.0f,1.0f };
}

void Camera::Update(void)
{
	if (GetItemSliderState() == ITEMSLIDER_STATE::SELECT) return;

	if (GetGamePadConnected())
	{

		if (GetStateGamePad(BUTTONSTATE::DPAD_UP_PRESS))
		{
			m_offset.y += SPEED_CAMERA;
		}

		if (GetStateGamePad(BUTTONSTATE::DPAD_DOWN_PRESS))
		{
			m_offset.y -= SPEED_CAMERA;
		}

		if (GetStateGamePad(BUTTONSTATE::DPAD_LEFT_PRESS))
		{
			m_offset.x += SPEED_CAMERA;
		}

		if (GetStateGamePad(BUTTONSTATE::DPAD_RIGHT_PRESS))
		{
			m_offset.x -= SPEED_CAMERA;
		}



		if (GetRightStickPos().y >= 0.5f)
		{
			m_offset.z += ZOOM_SPEED_CAMERA;
			if (m_offset.z > ZOOM_MAX)
			{
				m_offset.z = ZOOM_MAX;
			}
		}

		if (GetRightStickPos().y <= -0.5f)
		{
			m_offset.z -= ZOOM_SPEED_CAMERA;
			if (m_offset.z < ZOOM_MIN)
			{
				m_offset.z = ZOOM_MIN;
			}
		}

	}
	else
	{
		if (Keyboard_IsKeyDown(KK_W))
		{
			m_offset.y += SPEED_CAMERA;
		}
		if (Keyboard_IsKeyDown(KK_S))
		{
			m_offset.y -= SPEED_CAMERA;
		}
		if (Keyboard_IsKeyDown(KK_A))
		{
			m_offset.x += SPEED_CAMERA;
		}
		if (Keyboard_IsKeyDown(KK_D))
		{
			m_offset.x -= SPEED_CAMERA;
		}


		if (GetMouseState(MOUSE::WHEEL_UP))
		{
			m_offset.z += ZOOM_SPEED_CAMERA;
			if (m_offset.z > ZOOM_MAX)
			{
				m_offset.z = ZOOM_MAX;
			}
		}
		if (GetMouseState(MOUSE::WHEEL_DOWN) || GetStateGamePad(BUTTONSTATE::R1_PRESS))
		{
			m_offset.z -= ZOOM_SPEED_CAMERA;
			if (m_offset.z < ZOOM_MIN)
			{
				m_offset.z = ZOOM_MIN;
			}
		}


	}
}
