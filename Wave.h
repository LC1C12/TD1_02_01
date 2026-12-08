#pragma once

// 衝撃波1個分を管理するクラス
class Wave
{
public:

	// 初期化
	void Initialize();

	// 衝撃波を発生させる
	void Start(float x, float y);

	// 衝撃波を広げる
	void Update();

	// 衝撃波を描画する
	void Draw();

	// 衝撃波が存在しているか確認する
	bool IsActive() const;

private:

	// 衝撃波の中心座標
	float x;
	float y;

	// 衝撃波の現在の半径
	float radius;

	// 波紋の速度と加速度
	float speed;
	float acceleration;

	// 衝撃波の外周の太さ
	float waveThickness;

	// 落下球の速度と加速度
	float fallSpeed;
	float fallAcceleration;

	// 着弾地点
	float targetY;

	// 落下中かどうか
	bool isFalling;

	// 衝撃波が存在しているかどうか
	bool isActive;
};
