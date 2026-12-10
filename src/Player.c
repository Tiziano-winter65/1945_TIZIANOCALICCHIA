#include "Player.h"
#define PLAYER_SPEED 350.0f
#define PLAYER_FRAMES 3
#define PLAYER_FRAME_TIME 0.08f   
#define FRAME_START_X 5         
#define FRAME_STRIDE 66 

void InitPlayer(Player *player)
{
    player->position.x= GetScreenWidth() / 2.0f;
    player->position.y = GetScreenHeight() - 100.0f;

    player->speed=PLAYER_SPEED;

      Image atlasImage = LoadImage("Assets/1945_atlas.png");

      ImageColorReplace(&atlasImage, BLACK, BLANK);
    ImageColorReplace(&atlasImage, (Color){0, 2, 3, 255}, BLANK);

    player->texture=LoadTextureFromImage(atlasImage);
      UnloadImage(atlasImage);

    player->frame = 0;
    player->frameTimer = 0.0f;
    player->source = (Rectangle){FRAME_START_X, 412, 60, 52};
    ResetPlayer(player);

}
    void UpdatePlayer(Player *player)
    {
        float deltaTime = GetFrameTime();
        
        if (player->invincibleTimer > 0.0f)
            player->invincibleTimer -= deltaTime;

        float moveX = 0.0f;
        float moveY = 0.0f;

        if(IsKeyDown(KEY_RIGHT)|| IsKeyDown(KEY_D))
            moveX+=1.0f;

        if(IsKeyDown(KEY_LEFT)|| IsKeyDown(KEY_A))
            moveX-=1.0f;

        if(IsKeyDown(KEY_DOWN)|| IsKeyDown(KEY_S))
            moveY+=1.0f;

        if(IsKeyDown(KEY_UP)|| IsKeyDown(KEY_W))
            moveY-=1.0f;
    
            if (moveX != 0.0f && moveY != 0.0f)
            {
            moveX *= 0.7071f;
            moveY *= 0.7071f;
            }
            player->position.x += moveX * player->speed * deltaTime;
            player->position.y += moveY * player->speed * deltaTime;

            float halfWidth = player->source.width / 2.0f;
            float halfHeight = player->source.height / 2.0f;

            if (player->position.x < halfWidth)
                player->position.x = halfWidth;

            if (player->position.x > GetScreenWidth() - halfWidth)
                player->position.x = GetScreenWidth() - halfWidth;

            if (player->position.y < halfHeight)
                player->position.y = halfHeight;

            if (player->position.y > GetScreenHeight() - halfHeight)
                player->position.y = GetScreenHeight() - halfHeight;

                player->frameTimer += deltaTime;

            if (player->frameTimer >= PLAYER_FRAME_TIME)
            {
                player->frameTimer -= PLAYER_FRAME_TIME;
                player->frame = (player->frame + 1) % PLAYER_FRAMES;
                player->source.x = FRAME_START_X + player->frame * FRAME_STRIDE;
            }
    
    }

        void DrawPlayer(Player *player)
        {
             if (player->invincibleTimer > 0.0f && ((int)(player->invincibleTimer * 10.0f) % 2 == 0))
                return;
            
                Rectangle destination = {player->position.x - player->source.width / 2.0f, player->position.y - player->source.height / 2.0f, player->source.width, player->source.height};
            DrawTexturePro(player->texture, player->source, destination, (Vector2){0, 0}, 0.0f, WHITE);
        }
            
        void UnloadPlayer(Player *player)
            {
                UnloadTexture(player->texture);
            }

          void ResetPlayer(Player *player)
          {
            player->position.x= GetScreenWidth()/2.0f;
            player->position.y=GetScreenHeight()-100.0f;
            player->hits = 0;
            player->lives = PLAYER_START_LIVES;
            player->invincibleTimer = 0.0f;

          }
          bool IsPlayerInvincible(const Player *player)
            {
                return player->invincibleTimer > 0.0f;
            }
            
            bool DamagePlayer(Player *player)
            {
                if (IsPlayerInvincible(player)) return false;

                player->hits++;

                 if (player->hits >= PLAYER_MAX_HITS)   
                 {
                    player->lives--;
                    player->hits = 0;                
                    player->invincibleTimer = PLAYER_INVINCIBLE_TIME;
                }
               return true;
            }
            Rectangle GetPlayerHitbox(const Player *player)
            {
             return (Rectangle){ player->position.x - 18.0f, player->position.y - 15.0f, 36.0f, 30.0f };
            }