#pragma once
#include "Vector2.h"

struct BulletData
{
    Vector2 position;
    Vector2 velocity;
    float radius;
    int damage;
    bool isActive;
};

class Bullet
{
public:
    Bullet();
    bool Fire(Vector2 position, Vector2 direction);
    void Update();
    void Draw();
    float GetEnergyCost() const;
private:
    static const int kMaxBullet_ = 100;
    BulletData bullets_[kMaxBullet_];
    float speed_;
    float energyCost_;
    int cooldown_;
    const int kCooldownMax_ = 10;
};