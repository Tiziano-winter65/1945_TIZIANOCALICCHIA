#ifndef ISLE_H
#define ISLE_H

#include "raylib.h"

#define MAX_ISLES 5

typedef struct Isle
{
    Vector2 position;   // angolo in alto a sinistra
    Rectangle source;   // porzione dell'atlas
    bool active;
} Isle;

typedef struct IsleManager
{
    Isle isles[MAX_ISLES];
    float spawnTimer;
} IsleManager;

void InitIsles(IsleManager *manager);
void UpdateIsles(IsleManager *manager, float scrollSpeed);
void DrawIsles(IsleManager *manager, Texture2D atlas);

#endif