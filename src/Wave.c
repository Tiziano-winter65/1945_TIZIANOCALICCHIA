#include "Wave.h"

typedef enum Formation
{
    FORM_SINGLE,
    FORM_COLUMN,
    FORM_ROW,
    FORM_V
} Formation;

typedef struct WaveEvent
{
    float time;          // secondi dall'inizio del ciclo
    Formation formation;
    MoveType move;
    int count;
    float x;             // x di partenza, -1 = a caso
} WaveEvent;

#define WAVE_LOOP_TIME 50.0f    // dopo quanti secondi il ciclo ricomincia

// Il "copione" del livello: per aggiungere un'ondata basta una riga.
static const WaveEvent script[] = {
    // tempo   formazione    movimento          n   x
    {  1.0f,  FORM_COLUMN,  MOVE_STRAIGHT,     5, -1.0f },
    {  6.0f,  FORM_ROW,     MOVE_STRAIGHT,     5, -1.0f },
    { 11.0f,  FORM_COLUMN,  MOVE_SINE,         6, -1.0f },
    { 17.0f,  FORM_COLUMN,  MOVE_DIAGONAL,     4, -1.0f },
    { 22.0f,  FORM_COLUMN,  MOVE_UTURN,        4, -1.0f },
    { 28.0f,  FORM_V,       MOVE_STOP_AND_GO,  5, -1.0f },
    { 36.0f,  FORM_ROW,     MOVE_UTURN,        4, -1.0f },
    { 42.0f,  FORM_COLUMN,  MOVE_DIAGONAL,     5, -1.0f },
};

#define SCRIPT_LENGTH ((int)(sizeof(script) / sizeof(script[0])))

void InitWaves(WaveManager *waves)
{
    waves->timer = 0.0f;
    waves->next = 0;
}

static void SpawnEvent(const WaveEvent *ev, EnemyManager *enemies)
{
    switch (ev->formation)
    {
        case FORM_SINGLE: SpawnSingle(enemies, ev->move, ev->x); break;
        case FORM_COLUMN: SpawnColumn(enemies, ev->count, 0.4f, ev->move, ev->x); break;
        case FORM_ROW:    SpawnRow(enemies, ev->count, ev->move); break;
        case FORM_V:      SpawnV(enemies, ev->count, ev->move, ev->x); break;
    }
}

void UpdateWaves(WaveManager *waves, EnemyManager *enemies)
{
    waves->timer += GetFrameTime();

    // lancia tutti gli eventi il cui momento è arrivato
    while (waves->next < SCRIPT_LENGTH && script[waves->next].time <= waves->timer)
    {
        SpawnEvent(&script[waves->next], enemies);
        waves->next++;
    }

    // finito il copione e passato il tempo, ricomincia
    if (waves->next >= SCRIPT_LENGTH && waves->timer >= WAVE_LOOP_TIME)
        InitWaves(waves);
}