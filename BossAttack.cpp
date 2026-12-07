#include <Novice.h>
#include <cstdlib> // rand()を使用するため
#include "BossAttack.h"


// -------------------------
// コンストラクタ・デストラクタ
// -------------------------

// BossAttackクラスのオブジェクトが作られたときに呼ばれる
BossAttack::BossAttack()
{
    // 攻撃に必要な変数を初期化する
    Initialize();
}

// BossAttackクラスのオブジェクトが破棄されるときに呼ばれる
BossAttack::~BossAttack(){}


// -------------------------
// 初期化処理
// -------------------------

void BossAttack::Initialize()
{
    // 現在の攻撃種類を「攻撃なし」にする
    attackType = ATTACK_NONE;

    // 攻撃経過時間を0にする
    attackTimer = 0;

    // 攻撃中ではない状態にする
    isAttacking = false;

    // 突進攻撃クラスを初期化する
    rush.Initialize();

    // 弾丸管理クラスを初期化する
    bulletManager.Initialize();

    // 回転弾幕の初期角度を0度にする
    rotateAngle = 0.0f;

    // 回転弾幕を使用していない状態にする
    isRotating = false;

    // 弾丸の発射間隔を6フレームに設定する
    rotateShotInterval = 6;

    // 回転弾幕で発射した弾の数を初期化する
    rotateBulletCount = 0;

    // 回転弾幕のセット数を初期化
    rotateSetCount = 0;

    // 3個の衝撃波を初期化する
    for (int i = 0; i < 3; i++)
    {
        waves[i].Initialize();

        // まだ衝撃波を発生させていない状態にする
        waveSpawned[i] = false;
    }
}


// -------------------------
// 攻撃開始処理
// -------------------------

void BossAttack::Start(AttackType type)
{
    // 引数で受け取った攻撃種類を保存する
    attackType = type;

    // 攻撃経過時間をリセットする
    attackTimer = 0;

    // 攻撃中の状態にする
    isAttacking = true;


    // 攻撃種類に応じて、それぞれの攻撃を開始する
    switch (attackType)
    {
    case ATTACK_RUSH:

        // 突進攻撃を開始する
        rush.Start();

        break;


    case ATTACK_BEAM:

        // ビーム攻撃の開始処理
        // 今後、Beamクラスを作成したら追加する
        break;

    case ATTACK_BULLET:

        // 攻撃開始時にランダムでパターンを決定
        bulletPattern = rand() % 3;

        // 回転弾幕の初期化
        rotateAngle = 0.0f;
        isRotating = false;
        rotateBulletCount = 0;
        rotateSetCount = 0;

        break;

    case ATTACK_WAVE:

        // ----------------------------------------
        // 衝撃波攻撃の開始処理
        // ----------------------------------------

        // 衝撃波を3個分準備する
        for (int i = 0; i < 3; i++)
        {
            // ランダムな発生位置を決める
            // X座標：200～1239
            waveX[i] = 200.0f + (rand() % 1040);

            // Y座標：150～749
            waveY[i] = 150.0f + (rand() % 600);

            // まだ発生していない状態にする
            waveSpawned[i] = false;
        }

        break;

    default:

        // 対応していない攻撃種類の場合は攻撃を終了する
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
    float playerY
)
{
    // 弾丸は攻撃中かどうかに関係なく毎フレーム更新する
    // これにより、攻撃本体が終了した後も弾丸が動き続ける
    bulletManager.Update();


    // 攻撃中ではない場合、攻撃本体の更新処理を終了する
    // ※弾丸の更新は上で実行済み
    if (!isAttacking)
    {
        return;
    }


    // 攻撃経過時間を1フレーム分進める
    attackTimer++;


    // 現在の攻撃種類に応じて処理を切り替える
    switch (attackType)
    {
    case ATTACK_RUSH:

        // 突進攻撃の更新処理を呼び出す
        // ボスの座標とプレイヤーの座標を渡す
        rush.Update(bossX, bossY, playerX, playerY);


        // 突進攻撃が終了したか確認する
        if (rush.IsFinished())
        {
            // 突進攻撃が終了したため、攻撃中フラグをfalseにする
            isAttacking = false;
        }

        break;


    case ATTACK_BEAM:

        // ビーム攻撃の更新処理
        // 今後、Beamクラスを作成したら追加する
        break;

    case ATTACK_BULLET:

        // ----------------------------------------
        // 全方位・扇状弾幕
        // ----------------------------------------

        // 60フレームごとに3セット発射する
        if (bulletPattern != 2)
        {
            if (attackTimer == 1 ||
                attackTimer == 61 ||
                attackTimer == 121)
            {
                switch (bulletPattern)
                {
                case 0:
                    // 全方位弾幕
                    bulletManager.ShootRadial(bossX, bossY);
                    break;

                case 1:
                    // 扇状弾幕
                    bulletManager.ShootFan(
                        bossX, bossY, playerX, playerY
                    );
                    break;
                }
            }
        }


        // ----------------------------------------
        // 回転弾幕
        // ----------------------------------------

        // 回転弾幕を開始する
        if (bulletPattern == 2 && attackTimer == 1)
        {
            isRotating = true;
            rotateAngle = 0.0f;
            rotateBulletCount = 0;
            rotateSetCount = 0;
        }

        // 回転中の場合、6フレームごとに発射
        if (isRotating && attackTimer % rotateShotInterval == 0)
        {
            // 弾丸を発射する
            bulletManager.ShootRotate(
                bossX, bossY, rotateAngle
            );

            // 発射した弾の数を増やす
            rotateBulletCount++;

            // 20発で360度回転する
            rotateAngle += 2.0f * 3.14159265f / kRotateBulletMax;

            // 20発発射したら1セット終了
            if (rotateBulletCount >= kRotateBulletMax)
            {
                // 終了したセット数を増やす
                rotateSetCount++;

                // 次のセットに備えて初期化
                rotateBulletCount = 0;
                rotateAngle = 0.0f;

                // 3セット終了したら回転を止める
                if (rotateSetCount >= 3)
                {
                    isRotating = false;
                }
            }
        }


        // ----------------------------------------
        // 攻撃終了処理
        // ----------------------------------------

        // 回転弾幕は360フレーム、その他は180フレーム
        if ((bulletPattern == 2 && attackTimer >= 360) ||
            (bulletPattern != 2 && attackTimer >= 180))
        {
            isAttacking = false;
            attackType = ATTACK_NONE;
            isRotating = false;
        }

        break;


    case ATTACK_WAVE:
    {
        // ----------------------------------------
        // 衝撃波の発生処理
        // ----------------------------------------

        // 3個の衝撃波を時間差で発生させる
        for (int i = 0; i < 3; i++)
        {
            // 60フレームごとに次の衝撃波を発生させる
            // 1個目：1フレーム目
            // 2個目：61フレーム目
            // 3個目：121フレーム目
            if (attackTimer == 1 + i * 60)
            {
                // 衝撃波を発生させる
                waves[i].Start(waveX[i], waveY[i]);

                // 発生済みの状態にする
                waveSpawned[i] = true;
            }

            // 発生済みの衝撃波だけを更新する
            if (waveSpawned[i])
            {
                waves[i].Update();
            }
        }

        // ----------------------------------------
        // 攻撃終了判定
        // ----------------------------------------

        // 3個すべての衝撃波が消えたか確認する
        bool allFinished = true;

        for (int i = 0; i < 3; i++)
        {
            // まだ発生していない、または活動中なら終了していない
            if (!waveSpawned[i] || waves[i].IsActive())
            {
                allFinished = false;
            }
        }

        // 3個すべてが終了したら攻撃を終了する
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
    // 弾丸は攻撃中かどうかに関係なく描画する
    // 攻撃が終了した後も画面に残っている弾丸を表示するため
    bulletManager.Draw();


    // 攻撃中ではない場合、攻撃本体の描画処理を終了する
    // ※弾丸の描画は上で実行済み
    if (!isAttacking)
    {
        return;
    }


    // 現在の攻撃種類に応じて描画処理を切り替える
    switch (attackType)
    {
    case ATTACK_RUSH:

        // 突進攻撃の描画処理を呼び出す
        rush.Draw();

        break;


    case ATTACK_BEAM:

        // ビーム攻撃の描画処理
        // 今後、Beamクラスを作成したら追加する
        break;


    case ATTACK_BULLET:

        // 弾丸自体は関数の最初で描画済み
        break;

    case ATTACK_WAVE:

        // ----------------------------------------
        // 衝撃波の描画処理
        // ----------------------------------------

        // 発生済みの衝撃波を描画する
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
    // 現在攻撃中かどうかを返す
    return isAttacking;
}
