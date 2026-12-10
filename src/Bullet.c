#include "Bullet.h"

#define BULLET_SPEED 600.0f
#define SHOOT_DELAY 0.15f

static const Rectangle bulletSource = {10, 176, 19, 17};    

void InitBullets(BulletManager *manager)
{
    for (int i = 0; i < MAX_BULLETS; i++)
        manager->bullets[i].active = false;

    manager->shootCooldown = 0.0f;
}
void TryShoot(BulletManager *manager, Vector2 origin)
{
    if (manager->shootCooldown > 0.0f) return;
    if (!IsKeyDown(KEY_SPACE) & !IsKeyDown(KEY_LEFT_SHIFT)) return;

    for (int i = 0; i < MAX_BULLETS; i++)
    {
        Bullet *b = &manager->bullets[i];
        if (b->active) continue;

        b->position = origin;
        b->speed = BULLET_SPEED;
        b->active = true;
        manager->shootCooldown = SHOOT_DELAY;
        return;
    }
}

void UpdateBullets(BulletManager *manager)
{
    float dt = GetFrameTime();

    if (manager->shootCooldown > 0.0f)
        manager->shootCooldown -= dt;

    for (int i = 0; i < MAX_BULLETS; i++)
    {
        Bullet *b = &manager->bullets[i];
        if (!b->active) continue;

        b->position.y -= b->speed * dt;

        if (b->position.y < -bulletSource.height)
            b->active = false;  
    }
}

void DrawBullets(BulletManager *manager, Texture2D atlas)
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        Bullet *b = &manager->bullets[i];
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

Rectangle GetBulletHitbox(const Bullet *b)
{
    // un po' più piccola dello sprite (19x17, contorno compreso)
    return (Rectangle){ b->position.x - 8.0f, b->position.y - 8.0f, 16.0f, 16.0f };
}