/*
* +-------------------------------------+
* File   : [Camera.h]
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
#pragma once
#include <DirectXMath.h>
enum class SCENE;

constexpr float OFFSET_OKU = 1.0f / 2.0f;

void InitializeCamera(SCENE scene);
void FinalizeCamera(void);
void UpdateCamera(void);

class Camera
{
public:
	Camera() = default;
	virtual ~Camera() = default;

	virtual void Initialize(void);
	virtual void Update(void);

	void SetOffset(DirectX::XMFLOAT3 offset)
	{
		m_offset = offset;
	}

	DirectX::XMFLOAT3 GetOffset(void) const
	{
		return m_offset;
	}

protected:
	static constexpr float SPEED_CAMERA = 10.0f;
	static constexpr float ZOOM_SPEED_CAMERA = 0.1f;
	static constexpr float ZOOM_MAX = 5.0f;
	static constexpr float ZOOM_MIN = 0.1f;

private:
	DirectX::XMFLOAT3 m_offset{ 0.0f,0.0f,1.0f, };
};

const Camera* GetCamera(void);