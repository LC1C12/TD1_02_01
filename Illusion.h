#pragma once

class Illusion
{
private:
    // 幻影の数
    static const int kIllusionCount = 3;

    // 4体の座標
    float illusionX[kIllusionCount];
    float illusionY[kIllusionCount];

    // 4体の登場目標Y座標
    float targetY[kIllusionCount];

    // 登場演出の時間
    float easingTimer;

    // 登場演出中か
    bool isEntering;

    // 配置パターン
    int formationType;

    // 幻影攻撃中か
    bool isActive;

    // 幻影の透明度
    int illusionAlpha;

    // 幻影攻撃中に受けたダメージ
    int damageTaken;

public:
    // 初期化
    void Initialize();

    // 幻影攻撃開始
    void Start(float bossX, float bossY);

    // 更新
    void Update();

    // 描画
    void Draw();

    // 幻影攻撃終了
    void End();

    // 幻影攻撃中か取得
    bool IsActive() const;

    // 座標取得
    float GetX(int index) const;
    float GetY(int index) const;

    // ダメージを与える
    bool TakeDamage(int index, int damage);

    // 累計ダメージを取得
    int GetDamageTaken() const;
};