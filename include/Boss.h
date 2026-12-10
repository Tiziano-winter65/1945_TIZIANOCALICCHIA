#ifndef BOSS_H
#define BOSS_H

#include "raylib.h"
#include "EnemyBullet.h"

#define BOSS_MAX_HITS 150       // colpi per ucciderlo
#define BOSS_POINTS 1000        // punti quando muore

typedef struct Boss
{
    Vector2 position;       // centro
    int hits;               // colpi presi finora
    float flashTimer;       // se > 0 viene disegnato bianco
    float time;             // secondi di vita: oscillazione e animazione
    bool active;
    bool entering;          // sta ancora salendo dal basso
    Texture2D whiteTexture; // copia bianca dell'atlas per il lampeggio
    float shootTimer;       // tempo al prossimo colpo del getto
    float cycleTimer;  
} Boss;

void InitBoss(Boss *boss);
void SpawnBoss(Boss *boss);
void UpdateBoss(Boss *boss, EnemyBulletManager *bullets);
void DrawBoss(Boss *boss, Texture2D atlas);
void UnloadBoss(Boss *boss);
bool DamageBoss(Boss *boss);                // ritorna true se è morto
Rectangle GetBossHitbox(const Boss *boss);

#endif