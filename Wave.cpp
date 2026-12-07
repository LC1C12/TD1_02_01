
#include "Wave.h"
#include <Novice.h>

// 衝撃波の初期化
void Wave::Initialize()
{
	// 座標を初期化
	x = 0.0f;
	y = 0.0f;

	// 半径は最初は0
	radius = 0.0f;
	speed = 2.0f;
	acceleration = 0.08f;

	// 落下球の初期設定
	fallSpeed = 1.0f;
	fallAcceleration = 0.15f;

	// 着弾地点
	targetY = 0.0f;

	// 1フレームごとに広がる速さ
	speed = 5.0f;

	// 衝撃波の外周の太さ
	waveThickness = 15.0f;

	// 最初は衝撃波を発生させない
	isActive = false;
	isFalling = false;
}

// 衝撃波を発生させる
void Wave::Start(float startX, float landingY)
{
	// 落下球のX座標を決定
	x = startX;

	// 画面上端から落下開始
	y = 0.0f;

	// 着弾地点を設定
	targetY = landingY;

	// 落下速度をリセット
	fallSpeed = 1.0f;

	// 波紋の大きさと速度をリセット
	radius = 0.0f;
	speed = 2.0f;

	// 落下中にする
	isFalling = true;
	isActive = true;
}

void Wave::Update()
{
	// 攻撃中でなければ何もしない
	if (!isActive) return;

	// 球体の落下処理
	if (isFalling)
	{
		// 速度に加速度を加える
		fallSpeed += fallAcceleration;

		// 速度分だけ下に移動
		y += fallSpeed;

		// 着弾地点に到達したか確認
		if (y >= targetY)
		{
			// 着弾地点に位置を合わせる
			y = targetY;

			// 落下終了
			isFalling = false;

			// 波紋の大きさと速度を初期化
			radius = 0.0f;
			speed = 2.0f;
		}
	}	// 波紋の拡大処理
	else
	{
		// 波紋の速度に加速度を加える
		speed += acceleration;

		// 速度分だけ波紋を広げる
		radius += speed;

		// 一定以上広がったら終了
		if (radius > 1200.0f)
		{
			isActive = false;
		}
	}
}

void Wave::Draw()
{
	// 攻撃中でなければ描画しない
	if (!isActive) return;

	// 球体の落下中
	if (isFalling)
	{
		// 塗りつぶした青い球体を描画
		Novice::DrawEllipse(
			static_cast<int>(x),
			static_cast<int>(y),
			10,
			10,
			0.0f,
			0xFF2040FF,
			kFillModeSolid
		);
	}
	//  着弾後の波紋
	else
	{
		// 輪郭だけの円を描画
		Novice::DrawEllipse(
			static_cast<int>(x),
			static_cast<int>(y),
			static_cast<int>(radius * 2),
			static_cast<int>(radius * 2),
			0.0f,
			0xFF2040FF,
			kFillModeWireFrame
		);
	}
}

// 衝撃波が存在しているか確認する
bool Wave::IsActive() const
{
	return isActive;
}
