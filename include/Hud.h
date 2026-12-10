    #ifndef HUD_H
#define HUD_H

#include "raylib.h"
#include "Player.h"

void DrawHud(int score, const Player *player, Texture2D atlas);
#endif