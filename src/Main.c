#include "raylib.h"
#include "Player.h"
#include "Isle.h"
#include "Bullet.h"
#include "Enemy.h"
#include "Wave.h"
#include "EnemyBullet.h"
#include "Collision.h"
#include "Explosion.h"
#include "Hud.h"
#include "Boss.h"

#define POINTS_PER_ENEMY 50
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define TILE_SIZE 32
#define BOSS_FIRST_SCORE 1000
#define BOSS_SCORE_INTERVAL 3000  


int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "1945");
       SetTargetFPS(60);
    Texture2D atlas = LoadTexture("Assets/1945_atlas.png"); // metti il percorso reale
    if (atlas.id == 0) TraceLog(LOG_ERROR, "Atlas non caricato!");

    Rectangle waterSource = {268, 368, 30, 30};

    Player player;
    IsleManager isle;
    BulletManager bullets;
    EnemyManager enemies;
    WaveManager waves;
    EnemyBulletManager enemyBullets;
    ExplosionManager explosions;
    Boss boss;

    InitPlayer(&player);
    InitEnemies(&enemies);
    InitExplosions(&explosions);  
    InitEnemyBullets(&enemyBullets);   
    InitWaves(&waves);
    InitBullets(&bullets);
    InitIsles(&isle);
    InitBoss(&boss);

    float scrollOffset = 0.0f;
    float scrollSpeed = 250.0f;
    int score = 0;  
    int nextBossScore = BOSS_FIRST_SCORE;
    bool gameOver = false;       

       while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        if (!gameOver)
        {
            // --- Aggiornamento ---
            scrollOffset += scrollSpeed * dt;
            if (scrollOffset >= TILE_SIZE) scrollOffset -= TILE_SIZE;

            UpdatePlayer(&player);
            UpdateIsles(&isle, scrollSpeed);

            UpdateBullets(&bullets);
            TryShoot(&bullets, (Vector2){ player.position.x, player.position.y - player.source.height / 2.0f });

            UpdateWaves(&waves, &enemies);
            UpdateEnemies(&enemies, &enemyBullets);
            UpdateEnemyBullets(&enemyBullets);
            UpdateExplosions(&explosions);
            
            if (!boss.active && score >= nextBossScore)
            {
                SpawnBoss(&boss);
                nextBossScore += BOSS_SCORE_INTERVAL;
            }
             UpdateBoss(&boss, &enemyBullets);

            // --- Collisioni ---
            CheckBulletVsBullet(&bullets, &enemyBullets);
            score += CheckBulletsVsEnemies(&bullets, &enemies, &explosions) * POINTS_PER_ENEMY;
             if (CheckBulletsVsBoss(&bullets, &boss, &explosions)) score += BOSS_POINTS;
            CheckEnemyBulletsVsPlayer(&enemyBullets, &player);
            CheckEnemiesVsPlayer(&enemies, &player, &explosions);

            if (player.lives <= 0) gameOver = true;
        }
        else if (IsKeyPressed(KEY_R))
        {
            // Ricomincia la partita
            ResetPlayer(&player);
            InitIsles(&isle);
            InitBullets(&bullets);
            InitEnemies(&enemies);
            InitEnemyBullets(&enemyBullets);
            InitExplosions(&explosions);
            InitWaves(&waves);
            boss.active = false;
            nextBossScore = BOSS_FIRST_SCORE;   
            score = 0;
            gameOver = false;
        }

        // --- Disegno ---
        BeginDrawing();

        ClearBackground(BLUE);

        // Acqua che scorre
        for (int y = -1; y < SCREEN_HEIGHT / TILE_SIZE + 2; y++)
        {
            for (int x = 0; x < SCREEN_WIDTH / TILE_SIZE + 1; x++)
            {
                Rectangle dest = {
                    x * TILE_SIZE,
                    y * TILE_SIZE + scrollOffset,
                    TILE_SIZE,
                    TILE_SIZE
                };
                DrawTexturePro(atlas, waterSource, dest, (Vector2){0, 0}, 0.0f, WHITE);
            }
        }

        DrawIsles(&isle, atlas);
         DrawBoss(&boss, atlas);   
        DrawEnemies(&enemies, atlas);
        DrawExplosions(&explosions, atlas);
        DrawEnemyBullets(&enemyBullets, atlas);
        DrawBullets(&bullets, atlas);

        if (!gameOver) DrawPlayer(&player);

        DrawHud(score, &player, atlas);     // sempre per ultimo, sopra a tutto

        if (gameOver)
        {
            Rectangle src = {303, 503, 96, 13};     // scritta GAME OVER nell'atlas
            float w = src.width * 3.0f;
            Rectangle dest = {
                (GetScreenWidth() - w) / 2.0f,
                GetScreenHeight() / 2.0f - 30.0f,
                w,
                src.height * 3.0f
            };

            BeginBlendMode(BLEND_ADDITIVE);         // il nero dello sfondo sparisce
            DrawTexturePro(atlas, src, dest, (Vector2){0, 0}, 0.0f, WHITE);
            EndBlendMode();

            const char *msg = "Premi R per ricominciare";
            DrawText(msg, (GetScreenWidth() - MeasureText(msg, 20)) / 2, GetScreenHeight() / 2 + 20, 20, WHITE);
        }

        EndDrawing();
    }
    UnloadBoss(&boss);
    UnloadPlayer(&player);
    UnloadTexture(atlas);
    CloseWindow();
    return 0;
}