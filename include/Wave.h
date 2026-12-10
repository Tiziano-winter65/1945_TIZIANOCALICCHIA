#ifndef WAVE_H
#define WAVE_H

#include "Enemy.h"

typedef struct WaveManager
{
    float timer;    // secondi dall'inizio del ciclo
    int next;       // prossimo evento da lanciare
} WaveManager;

void InitWaves(WaveManager *waves);
void UpdateWaves(WaveManager *waves, EnemyManager *enemies);

#endif