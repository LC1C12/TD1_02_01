
#include "Lezer.h"
#include "Novice.h"
#include <cmath>

const float kPi = 3.14159265358979323846f;

// 初期化
void LaserAttack::Initialize()
{
    state = LASER_ENTER;
    stateTimer = 0;
    isActive = false;

    startX = 640.0f;
    startY = -250.0f;

    centerX = 640.0f;
    centerY = 360.0f;

    shakeAmplitude = 4.0f;

    laserLength = 0.0f;
    maxLaserLength = 1500.0f;
    laserWidth = 30.0f;

    laserAngle = 0.0f;
    rotationSpeed = 0.015f;
}

// 攻撃開始
void LaserAttack::Start(float bossX, float bossY)
{
    startX = bossX;
    startY = bossY;

    centerX = 640.0f;
    centerY = 360.0f;

    stateTimer = 0;
    laserLength = 0.0f;
    laserAngle = 0.0f;

    state = LASER_ENTER;
    isActive = true;
}

// 更新
void LaserAttack::Update(float& bossX, float& bossY)
{
    if (!isActive)
    {
        return;
    }

    stateTimer++;

    switch (state)
    {
    case LASER_ENTER:
    {
        const int duration = 120;

        float t = static_cast<float>(stateTimer) / duration;

        if (t > 1.0f)
        {
            t = 1.0f;
        }

        float easedT = 1.0f - (1.0f - t) * (1.0f - t);

        bossX = startX + (centerX - startX) * easedT;
        bossY = startY + (centerY - startY) * easedT;

        if (stateTimer >= duration)
        {
            bossX = centerX;
            bossY = centerY;

            state = LASER_SHAKE;
            stateTimer = 0;
        }
        break;
    }

    case LASER_SHAKE:
    {
        const int duration = 60;

        bossX = centerX + std::sin(stateTimer * 0.8f) * shakeAmplitude;
        bossY = centerY + std::cos(stateTimer * 0.8f) * shakeAmplitude;

        if (stateTimer >= duration)
        {
            bossX = centerX;
            bossY = centerY;

            state = LASER_FIRE;
            stateTimer = 0;
        }
        break;
    }

    case LASER_FIRE:
    {
        const int duration = 60;

        float t = static_cast<float>(stateTimer) / duration;

        if (t > 1.0f)
        {
            t = 1.0f;
        }

        laserLength = maxLaserLength * t;

        bossX = centerX;
        bossY = centerY;

        if (stateTimer >= duration)
        {
            laserLength = maxLaserLength;

            state = LASER_ROTATE;
            stateTimer = 0;
        }
        break;
    }

    case LASER_ROTATE:
    {
        const int duration = 60 * 8;

        bossX = centerX;
        bossY = centerY;

        laserAngle += rotationSpeed;

        if (laserAngle >= 2.0f * kPi)
        {
            laserAngle -= 2.0f * kPi;
        }

        if (stateTimer >= duration)
        {
            state = LASER_RETURN;
            stateTimer = 0;
        }
        break;
    }

    case LASER_RETURN:
    {
        const int duration = 60;

        float t = static_cast<float>(stateTimer) / duration;

        if (t > 1.0f)
        {
            t = 1.0f;
        }

        laserLength = maxLaserLength * (1.0f - t);

        bossX = centerX;
        bossY = centerY;

        if (stateTimer >= duration)
        {
            laserLength = 0.0f;

            state = LASER_EXIT;
            stateTimer = 0;
        }
        break;
    }

    case LASER_EXIT:
    {
        const int duration = 120;

        float t = static_cast<float>(stateTimer) / duration;

        if (t > 1.0f)
        {
            t = 1.0f;
        }

        float easedT = t * t;

        bossX = centerX;
        bossY = centerY + (-250.0f - centerY) * easedT;

        if (stateTimer >= duration)
        {
            bossY = -250.0f;
            isActive = false;
        }
        break;
    }
    }
}

// 描画
void LaserAttack::Draw()
{
    if (!isActive)
    {
        return;
    }

    if (state != LASER_FIRE &&
        state != LASER_ROTATE &&
        state != LASER_RETURN)
    {
        return;
    }

    for (int i = 0; i < kLaserCount; i++)
    {
        float angle =
            laserAngle + (2.0f * kPi / kLaserCount) * i;

        float endX = centerX + std::cos(angle) * laserLength;
        float endY = centerY + std::sin(angle) * laserLength;

        Novice::DrawLine(
            static_cast<int>(centerX),
            static_cast<int>(centerY),
            static_cast<int>(endX),
            static_cast<int>(endY),
            0xff2024ff
        );
    }
}

// 攻撃中かどうか
bool LaserAttack::IsActive() const
{
    return isActive;
}

// 当たり判定
bool LaserAttack::CheckCollision(
    float playerX,
    float playerY,
    float playerRadius)
{
    if (!isActive)
    {
        return false;
    }

    if (state != LASER_FIRE &&
        state != LASER_ROTATE &&
        state != LASER_RETURN)
    {
        return false;
    }

    float halfWidth = laserWidth / 2.0f;

    float dx = playerX - centerX;
    float dy = playerY - centerY;

    for (int i = 0; i < kLaserCount; i++)
    {
        float angle =
            laserAngle + (2.0f * kPi / kLaserCount) * i;

        float dirX = std::cos(angle);
        float dirY = std::sin(angle);

        float dot = dx * dirX + dy * dirY;

        if (dot < 0.0f || dot > laserLength)
        {
            continue;
        }

        float cross = dx * dirY - dy * dirX;

        if (std::fabs(cross) <= halfWidth + playerRadius)
        {
            return true;
        }
    }

    return false;
}
