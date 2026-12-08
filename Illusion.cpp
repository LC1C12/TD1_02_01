
#include <Novice.h>
#include <stdlib.h>
#include <math.h>
#include "Illusion.h"

// 円周率
const float kIllusionPi = 3.1415926535f;

// コンストラクタ代わりの初期化
void Illusion::Initialize()
{
    // 3体の座標を初期化
    for (int i = 0; i < kIllusionCount; i++)
    {
        illusionX[i] = 0.0f;
        illusionY[i] = 0.0f;
        targetY[i] = 0.0f;
    }

    // 本物のボスはBoss.cppで管理する

    // 配置パターン
    formationType = 0;

    // 幻影攻撃中ではない
    isActive = false;

    // 幻影の透明度
    illusionAlpha = 128;

    // ダメージ管理用
    damageTaken = 0;

    easingTimer = 0.0f;
    isEntering = false;
}

void Illusion::Start(float bossX, float bossY)
{
    isActive = true;

    // 配置パターンをランダムに決定
    formationType = rand() % 3;

    // 本物のボスはBoss.cppで別に描画する

    // ダメージをリセット
    damageTaken = 0;

    // 登場演出を開始
    easingTimer = 0.0f;
    isEntering = true;

    // 横一列
    if (formationType == 0)
    {
        for (int i = 0; i < kIllusionCount; i++)
        {
            illusionX[i] = bossX - 480.0f + i * 320.0f;
            targetY[i] = bossY;
        }
    }
    // 三角形
    else if (formationType == 1)
    {
        illusionX[0] = bossX - 420.0f;
        targetY[0] = bossY - 200.0f;

        illusionX[1] = bossX + 420.0f;
        targetY[1] = bossY - 200.0f;

        illusionX[2] = bossX;
        targetY[2] = bossY + 200.0f;
    }
    // 円形
    else
    {
        const float kRadius = 300.0f;

        for (int i = 0; i < kIllusionCount; i++)
        {
            float angle =
                (2.0f * kIllusionPi / kIllusionCount) * i;

            illusionX[i] =
                bossX + cosf(angle) * kRadius;

            targetY[i] =
                bossY + sinf(angle) * kRadius;
        }
    }

    // 3体を画面上部の外側に配置
    for (int i = 0; i < kIllusionCount; i++)
    {
        illusionY[i] = targetY[i] - 1000.0f;
    }
}

void Illusion::Update()
{
    if (!isActive)
    {
        return;
    }

    // 登場演出中
    if (isEntering)
    {
        easingTimer += 0.02f;

        if (easingTimer >= 1.0f)
        {
            easingTimer = 1.0f;
            isEntering = false;
        }

        // EaseOutCubic
        float t =
            1.0f - powf(1.0f - easingTimer, 3.0f);

        // 3体を目標位置まで移動
        for (int i = 0; i < kIllusionCount; i++)
        {
            float startY = targetY[i] - 1000.0f;

            illusionY[i] =
                startY + (targetY[i] - startY) * t;
        }
    }
}

// 幻影攻撃終了
void Illusion::End()
{
    isActive = false;
}

// 幻影攻撃中か取得
bool Illusion::IsActive() const
{
    return isActive;
}

// X座標取得
float Illusion::GetX(int index) const
{
    if (index < 0 || index >= kIllusionCount)
    {
        return 0.0f;
    }

    return illusionX[index];
}

// Y座標取得
float Illusion::GetY(int index) const
{
    if (index < 0 || index >= kIllusionCount)
    {
        return 0.0f;
    }

    return illusionY[index];
}

// 幻影にダメージを与える
bool Illusion::TakeDamage(int index, int damage)
{
    // 幻影攻撃中でなければ受け付けない
    if (!isActive)
    {
        return false;
    }

    // 範囲外の番号なら受け付けない
    if (index < 0 || index >= kIllusionCount)
    {
        return false;
    }

    // 幻影は本物ではないため、ボスのHPには影響しない
    damageTaken += damage;

    return true;
}

// 累計ダメージを取得
int Illusion::GetDamageTaken() const
{
    return damageTaken;
}

// 幻影の描画
void Illusion::Draw()
{
    // 幻影攻撃中でなければ描画しない
    if (!isActive)
    {
        return;
    }

    // 3体分の描画
    for (int i = 0; i < kIllusionCount; i++)
    {
        // 幻影はすべて同じ透明度で描画
        int alpha = illusionAlpha;

        // 描画色を作成
        unsigned int bodyColor =
            ((unsigned int)alpha << 24) | 0x002040FF;

        unsigned int eyeColor =
            ((unsigned int)alpha << 24) | WHITE;

        // ボスの座標
        int drawX = (int)illusionX[i];
        int drawY = (int)illusionY[i];

        // 外側の円
        Novice::DrawEllipse(
            drawX,
            drawY,
            190,
            190,
            0.0f,
            bodyColor,
            kFillModeWireFrame
        );

        // 白い眼球
        Novice::DrawEllipse(
            drawX,
            drawY,
            78,
            78,
            0.0f,
            eyeColor,
            kFillModeSolid
        );

        // 瞳
        Novice::DrawEllipse(
            drawX,
            drawY,
            50,
            50,
            0.0f,
            bodyColor,
            kFillModeSolid
        );

        // 目の上下の輪郭
        for (int j = -180; j < 180; j++)
        {
            float x1 = (float)j;
            float x2 = (float)(j + 1);

            float y1 =
                90.0f * (1.0f -
                    (x1 * x1) / (180.0f * 180.0f));

            float y2 =
                90.0f * (1.0f -
                    (x2 * x2) / (180.0f * 180.0f));

            // 上側
            Novice::DrawLine(
                (int)(drawX + x1),
                (int)(drawY - y1),
                (int)(drawX + x2),
                (int)(drawY - y2),
                bodyColor
            );

            // 下側
            Novice::DrawLine(
                (int)(drawX + x1),
                (int)(drawY + y1),
                (int)(drawX + x2),
                (int)(drawY + y2),
                bodyColor
            );
        }
    }
}
