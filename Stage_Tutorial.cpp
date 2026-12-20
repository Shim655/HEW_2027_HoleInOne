/*
* +-------------------------------------+
* File   : [Stage_Tutorial.cpp]
* Author : 小原崚介
* Date   : 2026/12/15
*
*
* チュートリアル
*
* 複雑なコードになってしまったためコメントをなるべく多く残します
* 
* また、12/18日現在、まだ例外に弱い部分があるので期限前までに改善いたします
* +-------------------------------------+
*/

#include "Stage_Tutorial.h"
#include "Gimmick.h"
#include "gamePadControl.h"
#include "text.h"
#include "keyboard.h"


// プレイヤーが操作可能なステートか確認
bool Stage_Tutorial::IsPlayerControllable() const
{
    switch (m_state)
    {
        //コントローラー
    case TUTORIAL_STATE::CONTROLLER_DESCRIPTION:

        // ブロック
    case TUTORIAL_STATE::BLOCK_PUT_WAITING:
    case TUTORIAL_STATE::BLOCK_USE_WAITING:

        // ジャンプ台
    case TUTORIAL_STATE::JUMP_PUT_WAITING:
    case TUTORIAL_STATE::JUMP_USE_WAITING:

        // 分裂
    case TUTORIAL_STATE::SPLIT_PUT_WAITING:
    case TUTORIAL_STATE::SPLIT_USE_WAITING:

        // ダッシュ
    case TUTORIAL_STATE::DASH_PUT_WAITING:
    case TUTORIAL_STATE::DASH_USE_WAITING:
        return true;

        // その他は操作不可
    default:
        return false;
    }
}
// プレイヤー更新
void Stage_Tutorial::UpdatePlayer(void)
{
    if (!IsPlayerControllable())
        return;

    Stage_::UpdatePlayer();
}

void Stage_Tutorial::Setting()
{
    if (IsPlayerControllable())
    {
        Stage_::Setting();
    }
}

// ギミック存在確認
bool Stage_Tutorial::CheckAliveGimmick(GIMMICK_TYPE serachType)
{
    for (Gimmick* gimmick : m_pGimmicks)
    {
        if (gimmick == nullptr)
        {
            continue;
        }

        if (gimmick->GetGimmickType() == serachType)
        {
            return true;
        }
    }

    return false;
}



// ギミック使用確認
bool Stage_Tutorial::CheckUseGimmick(GIMMICK_TYPE serachType)
{
    // Box2Dの衝突イベント取得
    const b2ContactEvents event = b2World_GetContactEvents(m_worldId);

    for (int i = 0; i < event.beginCount; i++)
    {
        const b2ContactBeginTouchEvent touchEvent = event.beginEvents[i];

        Gimmick* objectA = static_cast<Gimmick*>(b2Shape_GetUserData(touchEvent.shapeIdA));

        Gimmick* objectB = static_cast<Gimmick*>(b2Shape_GetUserData(touchEvent.shapeIdB));

        if (objectA == nullptr || objectB == nullptr)
        {
            continue;
        }

        // ボールと指定ギミックの接触確認
        if ((objectA->GetGimmickType() == GIMMICK_TYPE::BALL ||
            objectB->GetGimmickType() == GIMMICK_TYPE::BALL) &&

            (objectA->GetGimmickType() == serachType ||
                objectB->GetGimmickType() == serachType))
        {
            return true;
        }
    }

    return false;
}

// ステージ更新
void Stage_Tutorial::UpdateStage()
{
    Stage_::UpdateStage();

    // テキスト設定
    UpdateTutorialText();

    // チュートリアル進行
    UpdateTutorialState();
}



// 次へ進むボタン入力確認
//あとでゲームパッドが接続されている場合、接続されていない場合に分けてもいいかも
bool Stage_Tutorial::IsNextButtonPressed() const
{
    return GetStateGamePad(BUTTONSTATE::A_TRIGGER) || Keyboard_IsKeyTrigger(KK_LEFTSHIFT);
}



// チュートリアルテキスト更新
// テキスト設定以外は行わないこと
void Stage_Tutorial::UpdateTutorialText()
{
    switch (m_state)
    {

    case TUTORIAL_STATE::START:
        m_tutorialWindowText = L"";
        break;
        // コントローラー
        
    case TUTORIAL_STATE::CONTROLLER_DESCRIPTION:
        m_tutorialWindowText = L"コントローラー説明";
        break;
    
    case TUTORIAL_STATE::CONTROLLER_OK:
        m_tutorialWindowText = L"ギミックについて";
        break;


        
        // ブロック
    case TUTORIAL_STATE::BLOCK_DESCRIPTION:
        m_tutorialWindowText = L"ブロックについての説明";
        break;

    case TUTORIAL_STATE::BLOCK_PUT_WAITING:
        m_tutorialWindowText = L"設置してみよう";
        break;

    case TUTORIAL_STATE::BLOCK_USE_WAITING:
        m_tutorialWindowText = L"使ってみよう";
        break;

    case TUTORIAL_STATE::BLOCK_OK:
        m_tutorialWindowText = L"OK";
        break;


        
        // ジャンプ台
        
    case TUTORIAL_STATE::JUMP_DESCRIPTION:
        m_tutorialWindowText = L"ジャンパについての説明";
        break;

    case TUTORIAL_STATE::JUMP_PUT_WAITING:
        m_tutorialWindowText = L"設置してみよう";
        break;

    case TUTORIAL_STATE::JUMP_USE_WAITING:
        m_tutorialWindowText = L"使ってみよう";
        break;

    case TUTORIAL_STATE::JUMP_OK:
        m_tutorialWindowText = L"OK";
        break;


        
        // 分裂
        
    case TUTORIAL_STATE::SPLIT_DESCRIPTION:
        m_tutorialWindowText = L"分裂についての説明";
        break;

    case TUTORIAL_STATE::SPLIT_PUT_WAITING:
        m_tutorialWindowText = L"設置してみよう";
        break;

    case TUTORIAL_STATE::SPLIT_USE_WAITING:
        m_tutorialWindowText = L"使ってみよう";
        break;

    case TUTORIAL_STATE::SPLIT_OK:
        m_tutorialWindowText = L"OK";
        break;


        
        // ダッシュ
        
    case TUTORIAL_STATE::DASH_DESCRIPTION:
        m_tutorialWindowText = L"ダッシュについての説明";
        break;

    case TUTORIAL_STATE::DASH_PUT_WAITING:
        m_tutorialWindowText = L"設置してみよう";
        break;

    case TUTORIAL_STATE::DASH_USE_WAITING:
        m_tutorialWindowText = L"使ってみよう";
        break;

    case TUTORIAL_STATE::DASH_OK:
        m_tutorialWindowText = L"OK";
        break;




    //END
    case TUTORIAL_STATE::END:
        m_tutorialWindowText = L"以上でチュートリアルは終了!";
        break;
    default:
        break;
    }
}



// ギミック設置待機
void Stage_Tutorial::UpdatePutWaiting(
    GIMMICK_TYPE type,
    TUTORIAL_STATE nextState)
{
    // 指定ギミックが存在するか確認
    if (CheckAliveGimmick(type))
    {
        // 存在したら次のステートへ
        m_state = nextState;
    }
}



// ギミック使用待機

void Stage_Tutorial::UpdateUseWaiting(
    GIMMICK_TYPE type,
    TUTORIAL_STATE okState,
    TUTORIAL_STATE putState)
{
    // ギミックが使用されたらOKへ
    if (CheckUseGimmick(type))
    {
        m_state = okState;
    }

    // ギミックが存在しなければ設置待機へ戻す
    if (!CheckAliveGimmick(type))
    {
        m_state = putState;
    }
}



// チュートリアル完了処理
void Stage_Tutorial::UpdateOkState(
    TUTORIAL_STATE nextState)
{
    // 決定ボタンが押されていなければ何もしない
    if (!IsNextButtonPressed())
    {
        return;
    }

    // 次のチュートリアルへ
    m_state = nextState;

    // RUN状態ならSETTINGに移行
    if (GetStageState() == STATE::RUN)
    {
        RunToSettingState();
    }
}



// チュートリアルステート更新
//切り替えや切り替え条件の設定
void Stage_Tutorial::UpdateTutorialState()
{
    switch (m_state)
    {
        
        // 開始
        
    case TUTORIAL_STATE::START:
        m_state = TUTORIAL_STATE::CONTROLLER_DESCRIPTION;
        break;


        
        // コントローラー説明
        
    case TUTORIAL_STATE::CONTROLLER_DESCRIPTION:

        if (IsNextButtonPressed())
        {
            m_state = TUTORIAL_STATE::CONTROLLER_OK;
        }
        break;

    case TUTORIAL_STATE::CONTROLLER_OK:

        UpdateOkState(
            TUTORIAL_STATE::BLOCK_DESCRIPTION
        );
        break;


        
        // ブロック
        
    case TUTORIAL_STATE::BLOCK_DESCRIPTION:

        if (IsNextButtonPressed())
        {
            m_state = TUTORIAL_STATE::BLOCK_PUT_WAITING;
        }
        break;

    case TUTORIAL_STATE::BLOCK_PUT_WAITING:

        UpdatePutWaiting(
            GIMMICK_TYPE::BLOCK,
            TUTORIAL_STATE::BLOCK_USE_WAITING
        );
        break;

    case TUTORIAL_STATE::BLOCK_USE_WAITING:

        UpdateUseWaiting(
            GIMMICK_TYPE::BLOCK,
            TUTORIAL_STATE::BLOCK_OK,
            TUTORIAL_STATE::BLOCK_PUT_WAITING
        );
        break;

    case TUTORIAL_STATE::BLOCK_OK:

        UpdateOkState(
            TUTORIAL_STATE::JUMP_DESCRIPTION
        );
        break;


        
        // ジャンプ台
        
    case TUTORIAL_STATE::JUMP_DESCRIPTION:

        if (IsNextButtonPressed())
        {
            m_state = TUTORIAL_STATE::JUMP_PUT_WAITING;
        }
        break;

    case TUTORIAL_STATE::JUMP_PUT_WAITING:

        UpdatePutWaiting(
            GIMMICK_TYPE::JUMP,
            TUTORIAL_STATE::JUMP_USE_WAITING
        );
        break;

    case TUTORIAL_STATE::JUMP_USE_WAITING:

        UpdateUseWaiting(
            GIMMICK_TYPE::JUMP,
            TUTORIAL_STATE::JUMP_OK,
            TUTORIAL_STATE::JUMP_PUT_WAITING
        );
        break;

    case TUTORIAL_STATE::JUMP_OK:

        UpdateOkState(
            TUTORIAL_STATE::SPLIT_DESCRIPTION
        );
        break;


        
        // 分裂
        
    case TUTORIAL_STATE::SPLIT_DESCRIPTION:

        if (IsNextButtonPressed())
        {
            m_state = TUTORIAL_STATE::SPLIT_PUT_WAITING;
        }
        break;

    case TUTORIAL_STATE::SPLIT_PUT_WAITING:

        UpdatePutWaiting(
            GIMMICK_TYPE::SPLIT,
            TUTORIAL_STATE::SPLIT_USE_WAITING
        );
        break;

    case TUTORIAL_STATE::SPLIT_USE_WAITING:

        UpdateUseWaiting(
            GIMMICK_TYPE::SPLIT,
            TUTORIAL_STATE::SPLIT_OK,
            TUTORIAL_STATE::SPLIT_PUT_WAITING
        );
        break;

    case TUTORIAL_STATE::SPLIT_OK:

        UpdateOkState(
            TUTORIAL_STATE::DASH_DESCRIPTION
        );
        break;


        
        // ダッシュ
        
    case TUTORIAL_STATE::DASH_DESCRIPTION:

        if (IsNextButtonPressed())
        {
            m_state = TUTORIAL_STATE::DASH_PUT_WAITING;
        }
        break;

    case TUTORIAL_STATE::DASH_PUT_WAITING:

        UpdatePutWaiting(
            GIMMICK_TYPE::BOOST,
            TUTORIAL_STATE::DASH_USE_WAITING
        );
        break;

    case TUTORIAL_STATE::DASH_USE_WAITING:

        UpdateUseWaiting(
            GIMMICK_TYPE::BOOST,
            TUTORIAL_STATE::DASH_OK,
            TUTORIAL_STATE::DASH_PUT_WAITING
        );
        break;

    case TUTORIAL_STATE::DASH_OK:

        UpdateOkState(
            TUTORIAL_STATE::END
        );
        break;


        
        // 終了
        
    case TUTORIAL_STATE::END:

        // 最後の決定入力でステージ選択へ
        if (IsNextButtonPressed())
        {
            SetScene(SCENE::STAGE_SELECT);
        }
        break;

    default:
        break;
    }
}



// ステージ描画

void Stage_Tutorial::DrawStage() const
{
    Stage_::DrawStage();

    DrawSpriteText(L"ステート" + std::to_wstring((int)m_state),{ 200.0f, 200.0f });

    DrawSpriteText(
        m_tutorialWindowText,{ SCREEN_WIDTH * 0.25f, SCREEN_HEIGHT * 0.75f},2.0f);
}