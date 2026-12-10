#include "EnemyBullet.h"
#include <math.h>

#define ENEMY_BULLET_SPEED 500.0f

static const Rectangle bulletSource = {48, 213, 11, 11};

void InitEnemyBullets(EnemyBulletManager *manager)
{
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
        manager->bullets[i].active = false;
}

// angleDeg: 90 = verso il basso, 0 = destra, 180 = sinistra
void FireEnemyBullet(EnemyBulletManager *manager, Vector2 origin, float angleDeg)
{
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        EnemyBullet *b = &manager->bullets[i];
        if (b->active) continue;

        b->position = origin;
        b->velocity.x = cosf(angleDeg * DEG2RAD) * ENEMY_BULLET_SPEED;
        b->velocity.y = sinf(angleDeg * DEG2RAD) * ENEMY_BULLET_SPEED;
        b->active = true;
       
        return;
    }
}

void UpdateEnemyBullets(EnemyBulletManager *manager)
{
    float dt = GetFrameTime();

    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        EnemyBullet *b = &manager->bullets[i];
        if (!b->active) continue;

        b->position.x += b->velocity.x * dt;
        b->position.y += b->velocity.y * dt;

        if (b->position.x < -20 || b->position.x > GetScreenWidth() + 20 ||
            b->position.y < -20 || b->position.y > GetScreenHeight() + 20)
            b->active = false;
    }
}

void DrawEnemyBullets(EnemyBulletManager *manager, Texture2D atlas)
{
    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        EnemyBullet *b = &manager->bullets[i];
        if (!b->active) continue;

        Rectangle dest = {
            b->position.x - bulletSource.width / 2.0f,
            b->position.y - bulletSource.height / 2.0f,
            bulletSource.width,
            bulletSource.height
        };
        DrawTexturePro(atlas, bulletSource, dest, (Vector2){0, 0}, 0.0f, WHITE);
    }
}

Rectangle GetEnemyBulletHitbox(const EnemyBullet *b)
{
    // sprite 11x11, area di impatto 8x8
    return (Rectangle){ b->position.x - 4.0f, b->position.y - 4.0f, 8.0f, 8.0f };
}