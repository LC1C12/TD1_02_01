#pragma once

class MinionBullet
{
private:
    // 弾丸の座標
    float x;
    float y;

    // 弾丸の移動速度
    float velocityX;
    float velocityY;

    // 弾丸の大きさ
    float radius;

    // 生存状態
    bool isAlive;

public:
    // コンストラクタ
    MinionBullet();



    // 初期化
    void Initialize(float startX, float startY, float targetX, float targetY);

    // 更新
    void Update();

    // 描画
    void Draw();

    // 生存状態を取得
    bool IsAlive() const;

    // 弾丸を消す
    void Deactivate();
};
