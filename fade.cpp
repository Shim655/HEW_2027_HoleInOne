
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "fade.h"

#define FADE_SPEED (0.05f)
#define DOOR_SPEED (8.0f)

// フェード
static FADE fade;

// テクスチャ
static int FadeTextureId = TEXTURE_INVALID_ID;
static int DoorLeftTextureId = TEXTURE_INVALID_ID;
static int DoorRightTextureId = TEXTURE_INVALID_ID;

// 遷移先
static SCENE nextscene;

// 扉のサイズ
static const float DOOR_WIDTH = SCREEN_WIDTH * 0.5f;
static const float DOOR_HEIGHT = SCREEN_HEIGHT;

// 扉の位置（中心座標）
static float g_DoorLeftX;
static float g_DoorRightX;


//======================================
// 初期化
//======================================
void InitializeFade(void)
{
    fade.pos = DirectX::XMFLOAT2(
        SCREEN_WIDTH * 0.5f,
        SCREEN_HEIGHT * 0.5f
    );

    fade.size = DirectX::XMFLOAT2(
        SCREEN_WIDTH,
        SCREEN_HEIGHT
    );

    fade.color = DirectX::XMFLOAT4(
        1.0f, 1.0f, 1.0f, 0.0f
    );

    fade.state = FADE_NONE;

    // 白いフェード画像
    FadeTextureId = LoadTexture(L"asset\\Fade.png");

    // 左右の扉画像
    DoorLeftTextureId = LoadTexture(L"asset\\Door_L.png");
    DoorRightTextureId = LoadTexture(L"asset\\Door_R.png");

    // 扉の初期位置
    g_DoorLeftX = -DOOR_WIDTH * 0.5f;
    g_DoorRightX = SCREEN_WIDTH + DOOR_WIDTH * 0.5f;
}


//======================================
// 更新
//======================================
void UpdateFade(void)
{
    switch (fade.state)
    {
    case FADE_OUT:

        fade.color.w += FADE_SPEED;

        if (fade.color.w >= 1.0f)
        {
            fade.color.w = 1.0f;

            g_DoorLeftX = -DOOR_WIDTH * 0.5f;
            g_DoorRightX = SCREEN_WIDTH + DOOR_WIDTH * 0.5f;

            fade.state = FADE_CLOSEANIM;
        }

        break;

    case FADE_CLOSEANIM:

        g_DoorLeftX += DOOR_SPEED;
        g_DoorRightX -= DOOR_SPEED;

        if (g_DoorLeftX >= DOOR_WIDTH * 0.5f)
        {
            g_DoorLeftX = DOOR_WIDTH * 0.5f;
            g_DoorRightX = SCREEN_WIDTH - DOOR_WIDTH * 0.5f;

            SetScene(nextscene);

            fade.color.w = 0.0f;

            fade.state = FADE_OPENANIM;
        }

        break;


    case FADE_OPENANIM:

        g_DoorLeftX -= DOOR_SPEED;
        g_DoorRightX += DOOR_SPEED;

        if (g_DoorLeftX <= -DOOR_WIDTH * 0.5f)
        {
            g_DoorLeftX = -DOOR_WIDTH * 0.5f;
            g_DoorRightX = SCREEN_WIDTH + DOOR_WIDTH * 0.5f;

            fade.state = FADE_NONE;
        }

        break;


    default:
        break;
    }
}


//======================================
// 描画
//======================================
void DrawFade(void)
{
    if (fade.state == FADE_NONE)
        return;

    if (fade.color.w > 0.0f)
    {
        DrawSprite(
            fade.pos,
            fade.size,
            0.0f,
            FadeTextureId,
            DirectX::XMFLOAT4(
                1.0f, 1.0f, 1.0f,
                fade.color.w
            )
        );
    }

    if (fade.state == FADE_CLOSEANIM ||fade.state == FADE_OPENANIM)
    {
        // 左の扉
        DrawSprite(
            DirectX::XMFLOAT2(
                g_DoorLeftX,
                SCREEN_HEIGHT * 0.5f
            ),
            DirectX::XMFLOAT2(
                DOOR_WIDTH,
                DOOR_HEIGHT
            ),
            0.0f,
            DoorLeftTextureId
        );

        // 右の扉
        DrawSprite(
            DirectX::XMFLOAT2(
                g_DoorRightX,
                SCREEN_HEIGHT * 0.5f
            ),
            DirectX::XMFLOAT2(
                DOOR_WIDTH,
                DOOR_HEIGHT
            ),
            0.0f,
            DoorRightTextureId
        );
    }
}


//======================================
// 終了
//======================================
void FinalizeFade(void)
{
    if (FadeTextureId != TEXTURE_INVALID_ID)
    {
        ReleaseTexture(FadeTextureId);
        FadeTextureId = TEXTURE_INVALID_ID;
    }

    if (DoorLeftTextureId != TEXTURE_INVALID_ID)
    {
        ReleaseTexture(DoorLeftTextureId);
        DoorLeftTextureId = TEXTURE_INVALID_ID;
    }

    if (DoorRightTextureId != TEXTURE_INVALID_ID)
    {
        ReleaseTexture(DoorRightTextureId);
        DoorRightTextureId = TEXTURE_INVALID_ID;
    }
}


//======================================
// フェード開始
//======================================
void StartFade(SCENE next)
{
    if (fade.state != FADE_NONE)
        return;

    fade.color.w = 0.0f;

    nextscene = next;

    fade.state = FADE_OUT;
}


//======================================
// 状態取得
//======================================
FADE_STATE GetFade(void)
{
    return fade.state;
}
