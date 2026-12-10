#ifndef BULLET_H
#define BULLET_H

#include "raylib.h"

#define MAX_BULLETS 400

typedef struct Bullet
{
    Vector2 position;   
    float speed;
    bool active;
} Bullet;

typedef struct BulletManager
{
    Bullet bullets[MAX_BULLETS];
    float shootCooldown;
} BulletManager;

void InitBullets(BulletManager *manager);
void UpdateBullets(BulletManager *manager);
void TryShoot(BulletManager *manager, Vector2 origin);
void DrawBullets(BulletManager *manager, Texture2D atlas);
Rectangle GetBulletHitbox(const Bullet *b);
#endif