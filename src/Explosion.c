#include "Explosion.h"

#define EXPLOSION_FRAMES 6
#define EXPLOSION_FRAME_TIME 0.07f   // secondi per frame (6 frame = circa 0.4 s)
#define EXPLOSION_ATLAS_X 70
#define EXPLOSION_ATLAS_Y 169
#define EXPLOSION_STRIDE 33
#define EXPLOSION_SIZE 32

void InitExplosions(ExplosionManager *manager)
{
    for (int i = 0; i < MAX_EXPLOSIONS; i++)
        manager->explosions[i].active = false;
}

void SpawnExplosion(ExplosionManager *manager, Vector2 position)
{
    for (int i = 0; i < MAX_EXPLOSIONS; i++)
    {
        Explosion *ex = &manager->explosions[i];
        if (ex->active) continue;

        ex->position = position;
        ex->frame = 0;
        ex->timer = 0.0f;
        ex->active = true;
        return;
    }
}

void UpdateExplosions(ExplosionManager *manager)
{
    float dt = GetFrameTime();

    for (int i = 0; i < MAX_EXPLOSIONS; i++)
    {
        Explosion *ex = &manager->explosions[i];
        if (!ex->active) continue;

        ex->timer += dt;

        if (ex->timer >= EXPLOSION_FRAME_TIME)
        {
            ex->timer -= EXPLOSION_FRAME_TIME;
            ex->frame++;

            if (ex->frame >= EXPLOSION_FRAMES)
                ex->active = false;     // animazione finita: lo slot si libera
        }
    }
}

void DrawExplosions(ExplosionManager *manager, Texture2D atlas)
{
    for (int i = 0; i < MAX_EXPLOSIONS; i++)
    {
        Explosion *ex = &manager->explosions[i];
        if (!ex->active) continue;

        Rectangle source = {
            EXPLOSION_ATLAS_X + ex->frame * EXPLOSION_STRIDE,
            EXPLOSION_ATLAS_Y,
            EXPLOSION_SIZE,
            EXPLOSION_SIZE
        };
        Rectangle dest = {
            ex->position.x - EXPLOSION_SIZE / 2.0f,
            ex->position.y - EXPLOSION_SIZE / 2.0f,
            EXPLOSION_SIZE,
            EXPLOSION_SIZE
        };
        DrawTexturePro(atlas, source, dest, (Vector2){0, 0}, 0.0f, WHITE);
    }
}