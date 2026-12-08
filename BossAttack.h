#pragma once
// 突進攻撃クラスを使用するために読み込む
#include "Rush.h"
#include "BulletManager.h"
#include "Wave.h"

// ボスの攻撃種類
enum AttackType
{
	ATTACK_RUSH,  // 突進攻撃
	ATTACK_NONE,  // 攻撃なし
	ATTACK_BEAM,  // ビーム攻撃
	ATTACK_BULLET,  // 球攻撃
	ATTACK_WAVE,   // 衝撃波攻撃
	ATTACK_MINION  // 雑魚召喚攻撃
};

class BossAttack
{
public:

	// コンストラクタ
	BossAttack();

	// デストラクタ
	~BossAttack();


	// -------------------------
	// 初期化・開始処理
	// -------------------------

	// 攻撃に必要な変数を初期化する
	void Initialize();

	// 指定された種類の攻撃を開始する
	void Start(AttackType type);


	// -------------------------
	// 更新・描画処理
	// -------------------------

	// 攻撃の状態や動きを更新する
	// bossX、bossYは参照渡しにする
	// これによってRushクラスが変更したボスの座標を
	// Bossクラス側にも反映できる
	void Update(
		float& bossX,
		float& bossY,
		float playerX,
		float playerY
	);

	// 攻撃の描画処理
	void Draw();


	// -------------------------
	// 状態取得
	// -------------------------

	// 現在攻撃中かどうかを取得する
	bool IsAttacking() const;


private:

	// 現在実行している攻撃の種類
	AttackType attackType;

	// 攻撃全体の経過時間
	int attackTimer;

	// 攻撃中かどうかを管理するフラグ
	bool isAttacking;


	// -------------------------
	// 各攻撃クラス
	// -------------------------

	// 突進攻撃を管理するオブジェクト
	Rush rush;

	// 今後、攻撃を増やすときはここに追加する
	// Beam beam;
	// Ball ball;
	// Wave wave;

	BulletManager bulletManager;

	// ----------------------------------------
	// 回転弾幕の管理
	// ----------------------------------------
	
	// 現在の弾丸の発射角度
	// ラジアンで管理する
	float rotateAngle;

	// 弾丸の発射間隔
	// 6フレームごとに1発発射する
	int rotateShotInterval;

	// 現在の弾幕が回転弾幕かどうか
	bool isRotating;

	// 今回の弾丸攻撃で使用するパターン
	int bulletPattern;


	// ----------------------------------------
	// 回転弾幕の弾数管理
	// ----------------------------------------

	// 回転弾幕で発射した弾の数
	int rotateBulletCount;

	// 回転弾幕で発射する弾の最大数
	static const int kRotateBulletMax = 20;

	// 回転弾幕を何セット実行したか
	int rotateSetCount;

	// ----------------------------------------
	// 衝撃波の管理
	// ----------------------------------------
	
	// 衝撃波を3個管理する
	Wave waves[3];

	// それぞれの衝撃波を発生させたかどうか
	bool waveSpawned[3];

	// 衝撃波3個の発生位置を保存する
	float waveX[3];
	float waveY[3];
};
