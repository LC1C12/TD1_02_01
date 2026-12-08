#include "MinionBullet.h"
#include <Novice.h>
#include <math.h>

// コンストラクタ
MinionBullet::MinionBullet()
{
    x = 0.0f;
    y = 0.0f;

    velocityX = 0.0f;
    velocityY = 0.0f;

    radius = 0.0f;

    isAlive = false;
}

// 弾丸の初期化
void MinionBullet::Initialize(float startX, float startY, float targetX, float targetY)
{
    // 発射位置を設定
    x = startX;
    y = startY;

    // プレイヤーの方向を計算
    float directionX = targetX - startX;
    float directionY = targetY - startY;

    // 方向ベクトルの長さを計算
    float length = sqrtf(directionX * directionX + directionY * directionY);

    // 速度を設定
    float speed = 5.0f;

    // 0除算を防止
    if (length > 0.0f)
    {
        velocityX = directionX / length * speed;
        velocityY = directionY / length * speed;
    } 
    else
    {
        velocityX = 0.0f;
        velocityY = speed;
    }

    // 弾丸の大きさ
    radius = 10.0f;

    // 生存状態にする
    isAlive = true;
}

// 弾丸の更新
void MinionBullet::Update()
{
    if (!isAlive)
    {
        return;
    }

    // 速度に応じて移動
    x += velocityX;
    y += velocityY;

    // 画面外に出たら消す
    if (x < -radius || x > 1440.0f + radius ||
        y < -radius || y > 900.0f + radius)
    {
        isAlive = false;
    }
}

// 弾丸の描画
void MinionBullet::Draw()
{
    if (!isAlive)
    {
        return;
    }

    // ボスと同じ色で描画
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
bool MinionBullet::IsAlive() const
{
    return isAlive;
}

// 弾丸を消す
void MinionBullet::Deactivate()
{
    // 生存状態を解除する
    isAlive = false;
}