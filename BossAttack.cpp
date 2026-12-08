#include <Novice.h>
#include <cstdlib>
#include "BossAttack.h"
#include "Boss.h"


// -------------------------
// コンストラクタ・デストラクタ
// -------------------------

BossAttack::BossAttack()
{
    Initialize();
}

BossAttack::~BossAttack() {}


// -------------------------
// 初期化処理
// -------------------------

void BossAttack::Initialize()
{
    attackType = ATTACK_NONE;
    attackTimer = 0;
    isAttacking = false;

    rush.Initialize();

    bulletManager.Initialize();

    rotateAngle = 0.0f;
    isRotating = false;
    rotateShotInterval = 6;

    rotateBulletCount = 0;
    rotateSetCount = 0;

    for (int i = 0; i < 3; i++)
    {
        waves[i].Initialize();
        waveSpawned[i] = false;
    }

    // レーザー攻撃の初期化
    laserAttack.Initialize();
}


// -------------------------
// 攻撃開始処理
// -------------------------

void BossAttack::Start(
    AttackType type,
    float bossX,
    float bossY)
{
    attackType = type;

    attackTimer = 0;

    isAttacking = true;

    switch (attackType)
    {
    case ATTACK_RUSH:

        rush.Start();

        break;


    case ATTACK_LASER:

        // レーザー攻撃開始
        // 現在のボス座標を渡す
        laserAttack.Start(bossX, bossY);

        break;


    case ATTACK_BULLET:

        bulletPattern = rand() % 3;

        rotateAngle = 0.0f;
        isRotating = false;

        rotateBulletCount = 0;
        rotateSetCount = 0;

        break;


    case ATTACK_WAVE:

        for (int i = 0; i < 3; i++)
        {
            waveX[i] = 200.0f + (rand() % 1040);
            waveY[i] = 150.0f + (rand() % 600);

            waveSpawned[i] = false;
        }

        break;


    default:

        isAttacking = false;

        break;
    }
}


// -------------------------
// 攻撃更新処理
// -------------------------

void BossAttack::Update(
    float& bossX,
    float& bossY,
    float playerX,
    float playerY)
{
    // 弾丸は毎フレーム更新
    bulletManager.Update();

    if (!isAttacking)
    {
        return;
    }

    attackTimer++;

    switch (attackType)
    {
        // -------------------------
        // 突進攻撃
        // -------------------------

    case ATTACK_RUSH:

        rush.Update(bossX, bossY, playerX, playerY);

        if (rush.IsFinished())
        {
            isAttacking = false;
            attackType = ATTACK_NONE;
        }

        break;


        // -------------------------
        // レーザー攻撃
        // -------------------------

    case ATTACK_LASER:

        // ボスの座標を渡して更新
        laserAttack.Update(bossX, bossY);

        // レーザー攻撃が終了したか確認
        if (!laserAttack.IsActive())
        {
            isAttacking = false;
            attackType = ATTACK_NONE;
        }

        break;


        // -------------------------
        // 弾丸攻撃
        // -------------------------

    case ATTACK_BULLET:

        if (bulletPattern != 2)
        {
            if (attackTimer == 1 ||
                attackTimer == 61 ||
                attackTimer == 121)
            {
                switch (bulletPattern)
                {
                case 0:

                    bulletManager.ShootRadial(bossX, bossY);

                    break;

                case 1:

                    bulletManager.ShootFan(
                        bossX,
                        bossY,
                        playerX,
                        playerY
                    );

                    break;
                }
            }
        }

        // 回転弾幕開始
        if (bulletPattern == 2 && attackTimer == 1)
        {
            isRotating = true;

            rotateAngle = 0.0f;

            rotateBulletCount = 0;
            rotateSetCount = 0;
        }

        // 回転弾幕発射
        if (isRotating && attackTimer % rotateShotInterval == 0)
        {
            bulletManager.ShootRotate(
                bossX,
                bossY,
                rotateAngle
            );

            rotateBulletCount++;

            rotateAngle +=
                2.0f * 3.14159265f / kRotateBulletMax;

            if (rotateBulletCount >= kRotateBulletMax)
            {
                rotateSetCount++;

                rotateBulletCount = 0;
                rotateAngle = 0.0f;

                if (rotateSetCount >= 3)
                {
                    isRotating = false;
                }
            }
        }

        // 攻撃終了
        if ((bulletPattern == 2 && attackTimer >= 360) ||
            (bulletPattern != 2 && attackTimer >= 180))
        {
            isAttacking = false;
            attackType = ATTACK_NONE;
            isRotating = false;
        }

        break;


        // -------------------------
        // 衝撃波攻撃
        // -------------------------

    case ATTACK_WAVE:
    {
        for (int i = 0; i < 3; i++)
        {
            if (attackTimer == 1 + i * 60)
            {
                waves[i].Start(waveX[i], waveY[i]);

                waveSpawned[i] = true;
            }

            if (waveSpawned[i])
            {
                waves[i].Update();
            }
        }

        bool allFinished = true;

        for (int i = 0; i < 3; i++)
        {
            if (!waveSpawned[i] || waves[i].IsActive())
            {
                allFinished = false;
            }
        }

        if (allFinished)
        {
            isAttacking = false;
            attackType = ATTACK_NONE;
        }

        break;
    }


    default:

        break;
    }
}


// -------------------------
// 攻撃描画処理
// -------------------------

void BossAttack::Draw()
{
    // 弾丸描画
    bulletManager.Draw();

    if (!isAttacking)
    {
        return;
    }

    switch (attackType)
    {
    case ATTACK_RUSH:

        rush.Draw();

        break;


    case ATTACK_LASER:

        laserAttack.Draw();

        break;


    case ATTACK_BULLET:

        break;


    case ATTACK_WAVE:

        for (int i = 0; i < 3; i++)
        {
            if (waveSpawned[i])
            {
                waves[i].Draw();
            }
        }

        break;


    default:

        break;
    }
}


// -------------------------
// 攻撃状態取得
// -------------------------

bool BossAttack::IsAttacking() const
{
    return isAttacking;
}
