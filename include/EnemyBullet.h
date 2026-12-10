#ifndef ENEMY_BULLET_H
#define ENEMY_BULLET_H

#include "raylib.h"

#define MAX_ENEMY_BULLETS 200

typedef struct EnemyBullet
{
    Vector2 position;   // centro
    Vector2 velocity;   // pixel al secondo
    bool active;
} EnemyBullet;

typedef struct EnemyBulletManager
{
    EnemyBullet bullets[MAX_ENEMY_BULLETS];
} EnemyBulletManager;

void InitEnemyBullets(EnemyBulletManager *manager);
void FireEnemyBullet(EnemyBulletManager *manager, Vector2 origin, float angleDeg);
void UpdateEnemyBullets(EnemyBulletManager *manager);
void DrawEnemyBullets(EnemyBulletManager *manager, Texture2D atlas);
Rectangle GetEnemyBulletHitbox(const EnemyBullet *b);
#endif