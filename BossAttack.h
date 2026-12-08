#pragma once

#include "Rush.h"
#include "BulletManager.h"
#include "Wave.h"
#include "Lezer.h"

// ボスの攻撃種類
enum AttackType
{
    ATTACK_RUSH,
    ATTACK_NONE,
    ATTACK_BEAM,
    ATTACK_BULLET,
    ATTACK_WAVE,
    ATTACK_MINION,
    ATTACK_LASER
};

class BossAttack
{
public:

    // コンストラクタ
    BossAttack();

    // デストラクタ
    ~BossAttack();

    // 初期化
    void Initialize();

    // 攻撃開始
    void Start(AttackType type, float bossX, float bossY);

    // 更新
    void Update(
        float& bossX,
        float& bossY,
        float playerX,
        float playerY
    );

    // 描画
    void Draw();

    // 攻撃中かどうか
    bool IsAttacking() const;


private:

    // 現在の攻撃種類
    AttackType attackType;

    // 攻撃経過時間
    int attackTimer;

    // 攻撃中かどうか
    bool isAttacking;


    // 突進攻撃
    Rush rush;

    // 弾丸管理
    BulletManager bulletManager;


    // 回転弾幕の管理
    float rotateAngle;
    int rotateShotInterval;
    bool isRotating;
    int bulletPattern;

    int rotateBulletCount;
    static const int kRotateBulletMax = 20;

    int rotateSetCount;


    // 衝撃波の管理
    Wave waves[3];

    bool waveSpawned[3];

    float waveX[3];
    float waveY[3];


    // レーザー攻撃の管理
    LaserAttack laserAttack;
};
