/*
* +-------------------------------------+
* File   : [Stage_Tutorial.h]
* Author : 小原崚介
* Date   : 2026/12/15
*
*
* チュートリアル
*
* +-------------------------------------+
*/
#pragma once
#include "Stage_.h"
#include <string>

class Stage_Tutorial : public Stage_
{
public:
    enum class TUTORIAL_STATE
    {
        START,

        // コントローラー説明
        CONTROLLER_DESCRIPTION,
        CONTROLLER_OK,

        // ブロック
        BLOCK_DESCRIPTION,
        BLOCK_PUT_WAITING,
        BLOCK_USE_WAITING,
        BLOCK_OK,

        // ジャンプ台
        JUMP_DESCRIPTION,
        JUMP_PUT_WAITING,
        JUMP_USE_WAITING,
        JUMP_OK,

        // 分裂
        SPLIT_DESCRIPTION,
        SPLIT_PUT_WAITING,
        SPLIT_USE_WAITING,
        SPLIT_OK,

        // ダッシュ
        DASH_DESCRIPTION,
        DASH_PUT_WAITING,
        DASH_USE_WAITING,
        DASH_OK,

        END
    };

    //もしチュートリアルステートを追加する場合は以下の2つの関数に処理を追加すること
    //void UpdateTutorialState()
    //void UpdateTutorialText();
	
    void UpdateStage() override;
	void DrawStage() const override;
	void UpdatePlayer() override;

    void Setting() override;

private:

	bool CheckAliveGimmick(GIMMICK_TYPE serachType);

	bool CheckUseGimmick(GIMMICK_TYPE serachType);

    bool IsPlayerControllable() const;

   
    void UpdateTutorialState();

    void UpdateTutorialText();

    void UpdatePutWaiting(
        GIMMICK_TYPE type,
        TUTORIAL_STATE nextState
    );

    void UpdateUseWaiting(
        GIMMICK_TYPE type,
        TUTORIAL_STATE okState,
        TUTORIAL_STATE putState
    );

    void UpdateOkState(TUTORIAL_STATE nextState);

    bool IsNextButtonPressed() const;
	
	TUTORIAL_STATE m_state = TUTORIAL_STATE::START;

	std::wstring m_tutorialWindowText = L"";
};
