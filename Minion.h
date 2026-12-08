#pragma once

class Minion
{
private:
    // 雑魚敵の座標
    float x;
    float y;

    // 雑魚敵の大きさ
    float radius;

    // 雑魚敵が生存しているか
    bool isAlive;

public:
    // 初期化
    void Initialize(float startX, float startY);

    // 更新
    void Update();

    // 描画
    void Draw();

    // 雑魚敵の状態を取得
    bool IsAlive() const;

    // X座標を取得
    float GetX() const;

    // Y座標を取得
    float GetY() const;
};