#pragma once

// レーザー攻撃の状態
enum LaserState
{
    LASER_ENTER,
    LASER_SHAKE,
    LASER_FIRE,
    LASER_ROTATE,
    LASER_RETURN,
    LASER_EXIT
};

class LaserAttack
{
private:

    // 状態管理
    LaserState state;
    int stateTimer;
    bool isActive;

    // ボスの移動
    float startX;
    float startY;

    float centerX;
    float centerY;

    float shakeAmplitude;

    // レーザー設定
    static const int kLaserCount = 6;

    float laserLength;
    float maxLaserLength;
    float laserWidth;

    float laserAngle;
    float rotationSpeed;

public:

    // 初期化
    void Initialize();

    // 攻撃開始
    void Start(float bossX, float bossY);

    // 更新
    void Update(float& bossX, float& bossY);

    // 描画
    void Draw();

    // 攻撃中かどうか
    bool IsActive() const;

    // 当たり判定
    bool CheckCollision(
        float playerX,
        float playerY,
        float playerRadius
    );
};
