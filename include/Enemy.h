#ifndef ENEMY_H
#define ENEMY_H

#include "raylib.h"
#include "EnemyBullet.h"

#define MAX_ENEMIES 64

typedef enum MoveType
{
    MOVE_STRAIGHT,
    MOVE_DIAGONAL,
    MOVE_SINE,
    MOVE_UTURN,
    MOVE_STOP_AND_GO
} MoveType;

typedef struct Enemy
{
    Vector2 position;
    float startX;
    float timer;
    float delay;
    float angle;        // solo U-turn
    float turned;       // solo U-turn
    float stopY;        // solo stop and go: altezza a cui si ferma
    float stateTimer;   // solo stop and go
    int state;          // solo stop and go: 0 scende, 1 fermo, 2 riparte
    int dir;            // -1 sinistra, +1 destra
    MoveType move;
    bool active;
    bool seen;
    int frame;
    float shootTimer;
} Enemy;

typedef struct EnemyManager
{
    Enemy enemies[MAX_ENEMIES];
} EnemyManager;

void InitEnemies(EnemyManager *manager);
void UpdateEnemies(EnemyManager *manager,EnemyBulletManager *bullets);
void DrawEnemies(EnemyManager *manager, Texture2D atlas);

// x < 0 significa "scegli a caso"
void SpawnSingle(EnemyManager *manager, MoveType move, float x);
void SpawnColumn(EnemyManager *manager, int count, float gap, MoveType move, float x);
void SpawnRow(EnemyManager *manager, int count, MoveType move);
void SpawnV(EnemyManager *manager, int count, MoveType move, float x);
Rectangle GetEnemyBulletHitbox(const EnemyBullet *b);
Rectangle GetEnemyHitbox(const Enemy *e);

#endif