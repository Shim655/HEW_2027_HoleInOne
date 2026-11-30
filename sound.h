/*
* +-------------------------------------+
* File   : [Sound.h]
* Author : ’¾„Œ«
* Date   : 2026/11/30
*
*
* ‰¹‚ğÄ¶‚·‚é‚½‚ß‚ÌƒNƒ‰ƒX
* +-------------------------------------+
*/
#pragma once

#include <windows.h>

class Sound
{
public:
	Sound() = default;
	~Sound() = default;

	void SetSound(const char* fileName);
	void PlaySE(float volume = 1.0f) const;
	void PlayBGM(float volume = 1.0f) const;
	void StopBGM(void) const;

private:
	static constexpr int INVALID_SOUND_ID = -1;

	int m_soundId{ INVALID_SOUND_ID };
};


bool InitSound(HWND hWnd);
void UninitSound(void);
void StopSoundAll(void);
