
#include <Novice.h>
#include "Bullet.h"


// ----------------------------------------
// コンストラクタ
// ----------------------------------------

Bullet::Bullet()
{
	// オブジェクト生成時に初期化する
	Initialize();
}


// ----------------------------------------
// デストラクタ
// ----------------------------------------

Bullet::~Bullet()
{}


// ----------------------------------------
// 初期化処理
// ----------------------------------------

void Bullet::Initialize()
{
	// 弾丸の座標を初期化する
	x = 0.0f;
	y = 0.0f;

	// 弾丸の速度を初期化する
	velocityX = 0.0f;
	velocityY = 0.0f;

	// 弾丸の半径を設定する
	radius = 10.0f;

	// 最初は弾丸を使用していない状態にする
	isActive = false;
}


// ----------------------------------------
// 弾丸の設定・発射処理
// ----------------------------------------

void Bullet::SetBullet(float startX, float startY, float speedX, float speedY)
{
	// 発射位置を設定する
	x = startX;
	y = startY;

	// 弾丸が進む方向と速度を設定する
	velocityX = speedX;
	velocityY = speedY;

	// 弾丸を使用中の状態にする
	isActive = true;
}


// ----------------------------------------
// 更新処理
// ----------------------------------------

void Bullet::Update()
{
	// 使用されていない弾丸は更新しない
	if (!isActive)
	{
		return;
	}

	// 速度分だけ弾丸の座標を移動させる
	// velocityXが正なら右、負なら左へ移動する
	// velocityYが正なら下、負なら上へ移動する
	x += velocityX;
	y += velocityY;


	// ----------------------------------------
	// 画面外判定
	// ----------------------------------------

	// 画面サイズは1440×900
	// 弾丸が完全に画面外へ出たら使用終了にする

	if (x + radius < 0.0f ||
		x - radius > 1440.0f ||
		y + radius < 0.0f ||
		y - radius > 900.0f)
	{
		// 弾丸を使用していない状態にする
		isActive = false;
	}
}


// ----------------------------------------
// 描画処理
// ----------------------------------------

void Bullet::Draw()
{
	// 使用されていない弾丸は描画しない
	if (!isActive)
	{
		return;
	}

	// 円形の弾丸を描画する
	// x、y：円の中心座標
	// radius：横方向と縦方向の半径
	// 0.0f：回転角度
	// 0xFFFFFFFF：白色（RGBA）
	// kFillModeSolid：塗りつぶし
	Novice::DrawEllipse(
		static_cast<int>(x),
		static_cast<int>(y),
		static_cast<int>(radius),
		static_cast<int>(radius),
		0.0f,
		0xFFFFFFFF,
		kFillModeSolid
	);
}


// ----------------------------------------
// 状態取得
// ----------------------------------------

bool Bullet::IsActive() const
{
	// 弾丸が使用中かどうかを返す
	return isActive;
}
