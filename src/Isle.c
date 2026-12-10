#include "Isle.h"

#define ISLE_TYPES 3

static const Rectangle isleSources[ISLE_TYPES] = {
    {105, 502, 50, 52},   // isola verde piccola
    {168, 500, 64, 64},   // isola grande
    {246, 516, 42, 38}    // cratere marrone
};

void InitIsles(IsleManager *manager)
{
    for (int i = 0; i < MAX_ISLES; i++)
        manager->isles[i].active = false;

    manager->spawnTimer = 1.0f;
}

static void SpawnIsle(IsleManager *manager)
{
    for (int i = 0; i < MAX_ISLES; i++)
    {
        Isle *isle = &manager->isles[i];
        if (isle->active) continue;

        isle->source = isleSources[GetRandomValue(0, ISLE_TYPES - 1)];
        isle->position.x = GetRandomValue(0, GetScreenWidth() - (int)isle->source.width);
        isle->position.y = -isle->source.height;   
        isle->active = true;
        return;
    }
}
void UpdateIsles(IsleManager *manager, float scrollSpeed)
{
    float dt = GetFrameTime();

    manager->spawnTimer -= dt;
    if (manager->spawnTimer <= 0.0f)
    {
        SpawnIsle(manager);
        manager->spawnTimer = GetRandomValue(2, 5); 
    }

     for (int i = 0; i < MAX_ISLES; i++)
    {
        Isle *isle = &manager->isles[i];
        if (!isle->active) continue;

        isle->position.y += scrollSpeed * dt;

        if (isle->position.y > GetScreenHeight())
            isle->active = false;   // uscita dallo schermo: lo slot si libera
    }
}
void DrawIsles(IsleManager *manager, Texture2D atlas)
{
    for (int i = 0; i < MAX_ISLES; i++)
    {
        Isle *isle = &manager->isles[i];
        if (!isle->active) continue;

        Rectangle dest = { isle->position.x, isle->position.y, isle->source.width, isle->source.height };
        DrawTexturePro(atlas, isle->source, dest, (Vector2){0, 0}, 0.0f, WHITE);
    }
}

