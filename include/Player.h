#ifndef PLAYER_H
#define PLAYER_H
#define PLAYER_MAX_HITS 4              
#define PLAYER_START_LIVES 3
#define PLAYER_INVINCIBLE_TIME 3.0f

#include "raylib.h"

typedef struct Player
{
    Vector2 position;
    float speed;

    Texture2D texture;
    Rectangle source;
    int frame;
    float frameTimer;
    int hits;             
    int lives;             
    float invincibleTimer;

} Player;

void InitPlayer(Player *player);
void UpdatePlayer(Player *player);
void DrawPlayer(Player *player);
void UnloadPlayer(Player *player);
void ResetPlayer(Player *player);
bool DamagePlayer(Player *player);
bool IsPlayerInvincible(const Player *player);
Rectangle GetPlayerHitbox(const Player *player);

#endif