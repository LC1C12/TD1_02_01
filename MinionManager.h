#pragma once
#include "Minion.h"
#include "MinionBullet.h"
#include "Player.h"

// 管理する雑魚敵の数
const int kMinionCount = 3;

// 管理する弾丸の最大数
const int kMinionBulletCount = 30;

class MinionManager
{
private:
    // 雑魚敵の配列
    Minion minions[kMinionCount];

    // 弾丸の配列
    MinionBullet bullets[kMinionBulletCount];

    // 射撃間隔を管理するタイマー
    int shotTimer;

    // 攻撃時間を管理するタイマー
    int attackTimer;

    // 攻撃中かどうか
    bool isActive;

public:

    // コンストラクタ
    MinionManager();

    // 初期化
    void Initialize();

    // 雑魚召喚攻撃の開始
    void Start();

    // 更新
    void Update(Player player);
    
    // 描画
    void Draw();

    // 攻撃終了
    void End();

    // 攻撃中かどうかを取得
    bool IsActive() const;
};

