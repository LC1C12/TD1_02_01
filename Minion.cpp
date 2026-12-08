
#include "Minion.h"
#include <Novice.h>

// 雑魚敵の初期化
void Minion::Initialize(float startX, float startY)
{
    // 出現位置を設定
    x = startX;
    y = startY;

    // 大きさを設定
    radius = 60.0f;

    // 生存状態にする
    isAlive = true;
}

// 雑魚敵の更新
void Minion::Update()
{
    // 今回はその場に留まるため、移動処理はなし
}

// 雑魚敵の描画
void Minion::Draw()
{
    // 生存していない場合は描画しない
    if (!isAlive)
    {
        return;
    }

    Novice::DrawEllipse(
        (int)x,
        (int)y,
        (int)radius,
        (int)radius,
        0.0f,
        0xFF2040FF,
        kFillModeSolid
    );
}

// 生存状態を取得
bool Minion::IsAlive() const
{
    return isAlive;
}

// X座標を取得
float Minion::GetX() const
{
    return x;
}

// Y座標を取得
float Minion::GetY() const
{
    return y;
}