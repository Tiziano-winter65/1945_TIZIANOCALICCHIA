#include "Enemy.h"
#include <math.h>

#define ENEMY_SIZE 32
#define ENEMY_SPEED 350.0f

#define SINE_AMPLITUDE 80.0f
#define SINE_FREQUENCY 3.0f
#define DIAGONAL_X 1.0f         // velocità laterale (rispetto a ENEMY_SPEED)
#define DIAGONAL_Y 0.5f         // velocità verso il basso
#define UTURN_Y_MIN 190.0f      // altezza minima della curva
#define UTURN_RATE 2.5f
#define STOP_Y 150.0f
#define STOP_TIME 2.0f
#define V_SPACING 40.0f
#define MAX_LIFETIME 15.0f
#define ENEMY_ATLAS_X 4 
#define ENEMY_ATLAS_Y 70
#define ENEMY_ATLAS_STRIDE 33
#define ENEMY_SHOOT_MIN 0.5f     // secondi colpi
#define ENEMY_SHOOT_MAX 0.5f
#define ENEMY_SHOOT_SPREAD 15

static const Rectangle enemySource = {4, 70, 32, 32};

void InitEnemies(EnemyManager *manager)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
        manager->enemies[i].active = false;
}

static float RandomShootTime(void)
{
    return GetRandomValue((int)(ENEMY_SHOOT_MIN * 10), (int)(ENEMY_SHOOT_MAX * 10)) / 10.0f;
}

static void AddEnemy(EnemyManager *manager, float x, float y, MoveType move, int dir, float delay)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        Enemy *e = &manager->enemies[i];
        if (e->active) continue;

        *e = (Enemy){0};
        e->position = (Vector2){x, y};
        e->startX = x;
        e->delay = delay;
        e->dir = dir;
        e->move = move;
        e->angle = PI / 2.0f;
        e->stopY = STOP_Y + (y + ENEMY_SIZE);   // chi parte più in alto si ferma più in alto
        e->active = true;
        e->shootTimer = RandomShootTime();
        return;
    }
}

static int DirForX(float x)
{
    return (x < GetScreenWidth() / 2.0f) ? 1 : -1;
}

// Sceglie dove far partire un aereo e in che direzione, in base al movimento.
static void PlaceEnemy(MoveType move, float xHint, float *x, float *y, int *dir)
{
    int w = GetScreenWidth();
    *y = -ENEMY_SIZE;
    *dir = 1;

    switch (move)
    {
        case MOVE_DIAGONAL:     // entra da un lato, in alto
        {
            bool fromLeft = (GetRandomValue(0, 1) == 0);
            *x = fromLeft ? -ENEMY_SIZE : (float)(w + ENEMY_SIZE);
            *y = (float)GetRandomValue(40, 250);
            *dir = fromLeft ? 1 : -1;
            break;
        }

        case MOVE_UTURN:        // curva sempre verso il centro dello schermo
        {
            if (xHint >= 0.0f) *x = xHint;
            else if (GetRandomValue(0, 1) == 0) *x = (float)GetRandomValue(60, 300);
            else *x = (float)GetRandomValue(w - 300, w - 60);
            *dir = DirForX(*x);
            break;
        }

        case MOVE_SINE:
            *x = (xHint >= 0.0f) ? xHint : (float)GetRandomValue(120, w - 120);
            *dir = (GetRandomValue(0, 1) == 0) ? 1 : -1;
            break;

        case MOVE_STOP_AND_GO:  // verso il centro
            *x = (xHint >= 0.0f) ? xHint : w / 2.0f + GetRandomValue(-100, 100);
            break;

        default:                // MOVE_STRAIGHT
            *x = (xHint >= 0.0f) ? xHint : (float)GetRandomValue(40, w - 40);
            break;
    }
}

// ---------- FORMAZIONI ----------

void SpawnSingle(EnemyManager *manager, MoveType move, float x)
{
    float px, py;
    int dir;
    PlaceEnemy(move, x, &px, &py, &dir);
    AddEnemy(manager, px, py, move, dir, 0.0f);
}

// N aerei sullo stesso percorso, uno ogni "gap" secondi
void SpawnColumn(EnemyManager *manager, int count, float gap, MoveType move, float x)
{
    float px, py;
    int dir;
    PlaceEnemy(move, x, &px, &py, &dir);

    for (int i = 0; i < count; i++)
        AddEnemy(manager, px, py, move, dir, i * gap);
}

// N aerei affiancati su tutta la larghezza
void SpawnRow(EnemyManager *manager, int count, MoveType move)
{
    if (move == MOVE_DIAGONAL)      // una riga in diagonale non ha senso: colonna dal lato
    {
        SpawnColumn(manager, count, 0.4f, move, -1.0f);
        return;
    }

    float spacing = (float)GetScreenWidth() / (count + 1);

    for (int i = 0; i < count; i++)
    {
        float x = spacing * (i + 1);
        int dir = (move == MOVE_UTURN) ? DirForX(x) : 1;
        AddEnemy(manager, x, -ENEMY_SIZE, move, dir, 0.0f);
    }
}

// Capofila al centro, gli altri a coppie dietro
void SpawnV(EnemyManager *manager, int count, MoveType move, float x)
{
    if (move == MOVE_DIAGONAL || move == MOVE_UTURN)    // non adatti a una V
    {
        SpawnColumn(manager, count, 0.4f, move, x);
        return;
    }

    float cx, cy;
    int dir;
    PlaceEnemy(move, x, &cx, &cy, &dir);

    AddEnemy(manager, cx, cy, move, dir, 0.0f);

    for (int i = 1; i < count; i++)
    {
        int rank = (i + 1) / 2;
        int side = (i % 2) ? -1 : 1;
        AddEnemy(manager, cx + side * rank * V_SPACING, cy - rank * V_SPACING, move, dir, 0.0f);
    }
}

// ---------- MOVIMENTO ----------

void UpdateEnemies(EnemyManager *manager,EnemyBulletManager *bullets)
{
    float dt = GetFrameTime();

    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        Enemy *e = &manager->enemies[i];
        if (!e->active) continue;

        if (e->delay > 0.0f)
        {
            e->delay -= dt;
            continue;
        }

        e->timer += dt;
        
        Vector2 prev = e->position;
        switch (e->move)
        {
            case MOVE_STRAIGHT:
                e->position.y += ENEMY_SPEED * dt;
                break;

            case MOVE_DIAGONAL:
                e->position.x += e->dir * ENEMY_SPEED * DIAGONAL_X * dt;
                e->position.y += ENEMY_SPEED * DIAGONAL_Y * dt;
                break;

            case MOVE_SINE:
                e->position.y += ENEMY_SPEED * dt;
                e->position.x = e->startX + e->dir * sinf(e->timer * SINE_FREQUENCY) * SINE_AMPLITUDE;
                break;

            case MOVE_UTURN:
            {
                // l'altezza della curva dipende dalla x di partenza
                float turnY = UTURN_Y_MIN + (float)((int)e->startX % 150);

                if (e->position.y >= turnY && e->turned < PI)
                {
                    float step = UTURN_RATE * dt;
                    e->turned += step;
                    e->angle -= e->dir * step;

                    if (e->turned >= PI)
                    {
                        e->turned = PI;
                        e->angle = PI / 2.0f - e->dir * PI;
                    }
                }
                e->position.x += cosf(e->angle) * ENEMY_SPEED * dt;
                e->position.y += sinf(e->angle) * ENEMY_SPEED * dt;
                break;
            }

            case MOVE_STOP_AND_GO:
                if (e->state == 0)
                {
                    e->position.y += ENEMY_SPEED * dt;
                    if (e->position.y >= e->stopY)
                    {
                        e->state = 1;
                        e->stateTimer = STOP_TIME;
                    }
                }
                else if (e->state == 1)
                {
                    e->stateTimer -= dt;
                    if (e->stateTimer <= 0.0f) e->state = 2;
                }
                else
                {
                    e->position.y += ENEMY_SPEED * 2.0f * dt;
                }
                break;
        }
         float dx = e->position.x - prev.x;
        float dy = e->position.y - prev.y;

        if (dx * dx + dy * dy > 0.0001f)
         {
            float deg = atan2f(dy, dx) * RAD2DEG;
            int f = (int)roundf((90.0f - deg) / 45.0f);
            e->frame = ((f % 8) + 8) % 8;
        }

         bool onScreen = e->position.x > 0 && e->position.x < GetScreenWidth() &&
                        e->position.y > 0 && e->position.y < GetScreenHeight();

        if (onScreen)
        {
            e->shootTimer -= dt;

            if (e->shootTimer <= 0.0f)
            {
                e->shootTimer = RandomShootTime();

                float facing = 90.0f - e->frame * 45.0f;   // direzione del muso in gradi

                if (sinf(facing * DEG2RAD) > 0.1f)         // spara solo se punta verso il basso
                {
                    float angle = facing + GetRandomValue(-ENEMY_SHOOT_SPREAD, ENEMY_SHOOT_SPREAD);

                    Vector2 nose = {
                        e->position.x + cosf(facing * DEG2RAD) * ENEMY_SIZE / 2.0f,
                        e->position.y + sinf(facing * DEG2RAD) * ENEMY_SIZE / 2.0f
                    };

                    FireEnemyBullet(bullets, nose, angle);
                }
            }
        }

        bool inside = e->position.x > -ENEMY_SIZE &&
                      e->position.x < GetScreenWidth() + ENEMY_SIZE &&
                      e->position.y > -ENEMY_SIZE &&
                      e->position.y < GetScreenHeight() + ENEMY_SIZE;

        if (inside) e->seen = true;
        else if (e->seen) e->active = false;

        if (e->timer > MAX_LIFETIME) e->active = false;
    }
}

void DrawEnemies(EnemyManager *manager, Texture2D atlas)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        Enemy *e = &manager->enemies[i];
        if (!e->active || e->delay > 0.0f) continue;

        Rectangle source = {
            ENEMY_ATLAS_X + e->frame * ENEMY_ATLAS_STRIDE,
            ENEMY_ATLAS_Y,
            ENEMY_SIZE,
            ENEMY_SIZE
        };
        Rectangle dest = {
            e->position.x - ENEMY_SIZE / 2.0f,
            e->position.y - ENEMY_SIZE / 2.0f,
            ENEMY_SIZE,
            ENEMY_SIZE
        };
        DrawTexturePro(atlas, source, dest, (Vector2){0, 0}, 0.0f, WHITE);
    }
}

Rectangle GetEnemyHitbox(const Enemy *e)
{
    // sprite 32x32, area di impatto 24x24 al centro
    return (Rectangle){ e->position.x - 12.0f, e->position.y - 12.0f, 24.0f, 24.0f };
}