#ifndef EXPLOSION_H
#define EXPLOSION_H

#include "raylib.h"

#define MAX_EXPLOSIONS 32

typedef struct Explosion
{
    Vector2 position;   // centro
    int frame;          // frame corrente: 0-5
    float timer;        // tempo accumulato dall'ultimo cambio di frame
    bool active;
} Explosion;

typedef struct ExplosionManager
{
    Explosion explosions[MAX_EXPLOSIONS];
} ExplosionManager;

void InitExplosions(ExplosionManager *manager);
void SpawnExplosion(ExplosionManager *manager, Vector2 position);
void UpdateExplosions(ExplosionManager *manager);
void DrawExplosions(ExplosionManager *manager, Texture2D atlas);

#endif