#include "Boss.h"
#include <math.h>

#define BOSS_SCALE 2.5f
#define BOSS_FRAMES 3
#define BOSS_FRAME_TIME 0.08f
#define BOSS_ATLAS_X 599        // x del primo frame
#define BOSS_ATLAS_Y 12
#define BOSS_ATLAS_STRIDE 99    // distanza tra un frame e il successivo
#define BOSS_SRC_W 96
#define BOSS_SRC_H 78

#define BOSS_ENTER_SPEED 70.0f  // velocità con cui sale dal basso
#define BOSS_HOVER_Y 180.0f     // altezza a cui si ferma
#define BOSS_SWAY 160.0f        // quanto oscilla a destra e a sinistra
#define BOSS_SWAY_SPEED 0.7f
#define BOSS_FLASH_TIME 0.02f 

#define BOSS_FIRE_TIME 2.5f         // secondi di getto
#define BOSS_REST_TIME 2.0f         // secondi di pausa
#define BOSS_SHOT_INTERVAL 0.12f    // secondi tra un colpo e l'altro
#define BOSS_SWEEP_ANGLE 55.0f      // quanto si apre il getto (gradi, +/- dal basso)
#define BOSS_SWEEP_SPEED 2.2f       // quanto in fretta ondeggia
#define BOSS_GUNS 3

static const Vector2 gunOffset[BOSS_GUNS] = {
    { -45.0f, 10.0f },    // ala sinistra
    {   0.0f, 30.0f },    // centro
    {  45.0f, 10.0f }     // ala destra
};
static const float gunSign[BOSS_GUNS] = { -1.0f, 1.0f, -1.0f };

void InitBoss(Boss *boss)
{
    boss->active = false;
    boss->entering = false;
    boss->hits = 0;
    boss->flashTimer = 0.0f;
    boss->time = 0.0f;

    // Copia dell'atlas con ogni pixel visibile reso bianco
    Image img = LoadImage("Assets/1945_atlas.png");
    ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);

    Color *pixels = (Color *)img.data;
    for (int i = 0; i < img.width * img.height; i++)
    {
        if (pixels[i].a > 0)
        {
            pixels[i].r = 255;
            pixels[i].g = 255;
            pixels[i].b = 255;
        }
    }

    boss->whiteTexture = LoadTextureFromImage(img);
    UnloadImage(img);
}

void SpawnBoss(Boss *boss)
{
    boss->position.x = GetScreenWidth() / 2.0f;
    boss->position.y = GetScreenHeight() + BOSS_SRC_H * BOSS_SCALE / 2.0f;
    boss->hits = 0;
    boss->flashTimer = 0.0f;
    boss->time = 0.0f;
    boss->shootTimer = 0.0f;
    boss->cycleTimer = BOSS_FIRE_TIME;      // quando arriva comincia con una pausa
    boss->active = true;
    boss->entering = true;
}


void UpdateBoss(Boss *boss, EnemyBulletManager *bullets)
{
    if (!boss->active) return;

    float dt = GetFrameTime();
    boss->time += dt;

    if (boss->flashTimer > 0.0f)
        boss->flashTimer -= dt;

    if (boss->entering)
    {
        boss->position.y -= BOSS_ENTER_SPEED * dt;

        if (boss->position.y <= BOSS_HOVER_Y)
        {
            boss->position.y = BOSS_HOVER_Y;
            boss->entering = false;
            boss->time = 0.0f;
        }
    }
    else
    {
        boss->position.x = GetScreenWidth() / 2.0f + sinf(boss->time * BOSS_SWAY_SPEED) * BOSS_SWAY;

        // Ciclo: BOSS_FIRE_TIME secondi di getto, poi BOSS_REST_TIME di pausa
        boss->cycleTimer += dt;
        if (boss->cycleTimer >= BOSS_FIRE_TIME + BOSS_REST_TIME)
            boss->cycleTimer -= BOSS_FIRE_TIME + BOSS_REST_TIME;

        if (boss->cycleTimer < BOSS_FIRE_TIME)
        {
            boss->shootTimer -= dt;

            if (boss->shootTimer <= 0.0f)
            {
                boss->shootTimer = BOSS_SHOT_INTERVAL;

                // 90 gradi = verso il basso; il seno lo sposta a destra e a sinistra
                float angle = 90.0f + sinf(boss->time * BOSS_SWEEP_SPEED) * BOSS_SWEEP_ANGLE;

                // un colpo da ogni cannone
                for (int g = 0; g < BOSS_GUNS; g++)
                {
                    Vector2 gun = {
                        boss->position.x + gunOffset[g].x,
                        boss->position.y + gunOffset[g].y
                    };
                    FireEnemyBullet(bullets, gun, angle);
                }
            }
        }
    }
}

void DrawBoss(Boss *boss, Texture2D atlas)
{
    if (!boss->active) return;

    int frame = (int)(boss->time / BOSS_FRAME_TIME) % BOSS_FRAMES;

    Rectangle source = {
        BOSS_ATLAS_X + frame * BOSS_ATLAS_STRIDE,
        BOSS_ATLAS_Y,
        BOSS_SRC_W,
        BOSS_SRC_H
    };

    float w = BOSS_SRC_W * BOSS_SCALE;
    float h = BOSS_SRC_H * BOSS_SCALE;
    Rectangle dest = { boss->position.x - w / 2.0f, boss->position.y - h / 2.0f, w, h };

    // Colpito da poco: lo disegna dalla copia bianca
    Texture2D tex = (boss->flashTimer > 0.0f) ? boss->whiteTexture : atlas;

    DrawTexturePro(tex, source, dest, (Vector2){0, 0}, 0.0f, WHITE);
}

bool DamageBoss(Boss *boss)
{
    boss->hits++;
    boss->flashTimer = BOSS_FLASH_TIME;

    if (boss->hits >= BOSS_MAX_HITS)
    {
        boss->active = false;
        return true;
    }
    return false;
}

Rectangle GetBossHitbox(const Boss *boss)
{
    // sprite circa 144x117, area di impatto 100x80 al centro
    return (Rectangle){ boss->position.x - 50.0f, boss->position.y - 40.0f, 100.0f, 80.0f };
}

void UnloadBoss(Boss *boss)
{
    UnloadTexture(boss->whiteTexture);
}