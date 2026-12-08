#include "MinionManager.h"
#include "Player.h"

MinionManager::MinionManager()
{}

// 初期化
void MinionManager::Initialize()
{
    // タイマーをリセット
    shotTimer = 0;
    attackTimer = 0;

    // 攻撃していない状態にする
    isActive = false;

    // 雑魚敵を初期化
    for (int i = 0; i < kMinionCount; i++)
    {
        minions[i].Initialize(0.0f, -1000.0f);
    }

    // 弾丸を初期化
    for (int i = 0; i < kMinionBulletCount; i++)
    {
        bullets[i].Deactivate();
    }
}

// 雑魚召喚攻撃の開始
void MinionManager::Start()
{
    // タイマーをリセット
    shotTimer = 0;
    attackTimer = 0;

    // 雑魚敵3体を配置
    minions[0].Initialize(440.0f, 220.0f);
    minions[1].Initialize(640.0f, 160.0f);
    minions[2].Initialize(840.0f, 220.0f);

    // 攻撃開始
    isActive = true;
}

// 雑魚召喚攻撃の更新
void MinionManager::Update(Player player)
{
    // 攻撃中でなければ何もしない
    if (!isActive)
    {
        return;
    }

    // 攻撃時間を進める
    attackTimer++;

    // 射撃タイマーを進める
    shotTimer++;

    // 60フレームごとに射撃
    if (shotTimer >= 60)
    {
        shotTimer = 0;

        // 雑魚敵3体それぞれから1発ずつ発射
        for (int i = 0; i < kMinionCount; i++)
        {
            // 空いている弾丸を探す
            for (int j = 0; j < kMinionBulletCount; j++)
            {
                if (!bullets[j].IsAlive())
                {
                    // 雑魚敵の位置からプレイヤー方向へ発射
                    bullets[j].Initialize(
                        minions[i].GetX(),
                        minions[i].GetY(),
                        player.GetX(),
                        player.GetY()
                    );

                    // この雑魚敵の弾を発射したら次へ
                    break;
                }
            }
        }
    }

    // 雑魚敵の更新
    for (int i = 0; i < kMinionCount; i++)
    {
        minions[i].Update();
    }

    // 弾丸の更新
    for (int i = 0; i < kMinionBulletCount; i++)
    {
        bullets[i].Update();
    }

    // 10秒経過したら攻撃終了
    if (attackTimer >= 600)
    {
        End();
    }
}

// 雑魚敵と弾丸の描画
void MinionManager::Draw()
{
    // 攻撃中でなければ描画しない
    if (!isActive)
    {
        return;
    }

    // 雑魚敵3体を描画
    for (int i = 0; i < kMinionCount; i++)
    {
        minions[i].Draw();
    }

    // 弾丸を描画
    for (int i = 0; i < kMinionBulletCount; i++)
    {
        bullets[i].Draw();
    }
}

// 雑魚召喚攻撃の終了
void MinionManager::End()
{
    // 攻撃状態を解除
    isActive = false;

    // タイマーをリセット
    shotTimer = 0;
    attackTimer = 0;

    // すべての弾丸を消す
    for (int i = 0; i < kMinionBulletCount; i++)
    {
        bullets[i].Deactivate();
    }
}