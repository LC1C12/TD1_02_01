#include <Novice.h>
#include "PlayerBullet.h"

// コンストラクタ
Bullet::Bullet()
{
    speed_ = 15.0f;
    energyCost_ = 5.0f;
    cooldown_ = 0;
    // 弾の初期化
    for (int i = 0; i < kMaxBullet_; i++)
    {
        bullets_[i] = {};
    }
}

bool Bullet::Fire(Vector2 position, Vector2 direction)
{
    // クールタイム中は発射しない
    if (cooldown_ > 0)
    {
        return false;
    }

    for (int i = 0; i < kMaxBullet_; i++)
    {
        if (!bullets_[i].isActive)
        {
            bullets_[i].isActive = true;
            bullets_[i].position = position;
            bullets_[i].velocity.x = direction.x * speed_;
            bullets_[i].velocity.y = direction.y * speed_;
            bullets_[i].radius = 5.0f;
            bullets_[i].damage = 1;

            // クールタイムを設定
            cooldown_ = kCooldownMax_;

            return true;
        }
    }

    return false;
}

// エネルギー消費量を取得
float Bullet::GetEnergyCost() const
{
    return energyCost_;
}

// 弾の更新処理
void Bullet::Update()
{
    // クールタイムの減少
    if (cooldown_ > 0)
    {
        cooldown_--;
    }

    for (int i = 0; i < kMaxBullet_; i++)
    {
        if (bullets_[i].isActive)
        {
            // 弾の移動
            bullets_[i].position.x += bullets_[i].velocity.x;
            bullets_[i].position.y += bullets_[i].velocity.y;

            // 画面外判定
            if (bullets_[i].position.x < 0.0f || bullets_[i].position.x > 1920.0f || bullets_[i].position.y < 0.0f || bullets_[i].position.y > 1080.0f)
            {
                bullets_[i].isActive = false;
            }
        }
    }
}

// 弾の描画処理
void Bullet::Draw()
{
    for (int i = 0; i < kMaxBullet_; i++)
    {
        if (bullets_[i].isActive)
        {
            Novice::DrawEllipse
            (
                static_cast<int>(bullets_[i].position.x),
                static_cast<int>(bullets_[i].position.y),
                static_cast<int>(bullets_[i].radius),
                static_cast<int>(bullets_[i].radius),
                0.0f,
                0x00FFFFFF,
                kFillModeSolid
            );
        }
    }
}