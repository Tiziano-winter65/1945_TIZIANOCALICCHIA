#include "Collision.h"

void CheckBulletVsBullet(BulletManager *playerBullets, EnemyBulletManager *enemyBullets)
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        Bullet *pb = &playerBullets->bullets[i];
        if (!pb->active) continue;

        Rectangle pbBox = GetBulletHitbox(pb);

        for (int j = 0; j < MAX_ENEMY_BULLETS; j++)
        {
            EnemyBullet *eb = &enemyBullets->bullets[j];
            if (!eb->active) continue;

            if (CheckCollisionRecs(pbBox, GetEnemyBulletHitbox(eb)))
            {
                pb->active = false;     // si distruggono tutti e due
                eb->active = false;
                break;                  // questo proiettile è già finito, passa al prossimo
            }
        }
    }
}

int CheckBulletsVsEnemies(BulletManager *playerBullets, EnemyManager *enemies, ExplosionManager *explosions)
{
    int destroyed = 0;

    for (int i = 0; i < MAX_BULLETS; i++)
    {
        Bullet *pb = &playerBullets->bullets[i];
        if (!pb->active) continue;

        Rectangle bulletBox = GetBulletHitbox(pb);

        for (int j = 0; j < MAX_ENEMIES; j++)
        {
            Enemy *e = &enemies->enemies[j];
            if (!e->active || e->delay > 0.0f) continue;   // in attesa di comparire: non colpibile

            if (CheckCollisionRecs(bulletBox, GetEnemyHitbox(e)))
            {
                pb->active = false;
                e->active = false;
                SpawnExplosion(explosions, e->position);
                destroyed++;
                break;
            }
        }
    }

    return destroyed;
}

void CheckEnemyBulletsVsPlayer(EnemyBulletManager *enemyBullets, Player *player)
{
    if (IsPlayerInvincible(player)) return;     // mentre lampeggia i colpi lo attraversano

    Rectangle playerBox = GetPlayerHitbox(player);

    for (int i = 0; i < MAX_ENEMY_BULLETS; i++)
    {
        EnemyBullet *eb = &enemyBullets->bullets[i];
        if (!eb->active) continue;

        if (CheckCollisionRecs(playerBox, GetEnemyBulletHitbox(eb)))
        {
            eb->active = false;
            DamagePlayer(player);

            if (IsPlayerInvincible(player)) return;   // ha appena perso una vita
        }
    }
}

void CheckEnemiesVsPlayer(EnemyManager *enemies, Player *player, ExplosionManager *explosions)
{
    if (IsPlayerInvincible(player)) return;

    Rectangle playerBox = GetPlayerHitbox(player);

    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        Enemy *e = &enemies->enemies[i];
        if (!e->active || e->delay > 0.0f) continue;

        if (CheckCollisionRecs(playerBox, GetEnemyHitbox(e)))
        {
            e->active = false;
            SpawnExplosion(explosions, e->position);
            DamagePlayer(player);

            if (IsPlayerInvincible(player)) return;
        }
    }
}
bool CheckBulletsVsBoss(BulletManager *playerBullets, Boss *boss, ExplosionManager *explosions)
{
    if (!boss->active) return false;

    Rectangle bossBox = GetBossHitbox(boss);

    for (int i = 0; i < MAX_BULLETS; i++)
    {
        Bullet *pb = &playerBullets->bullets[i];
        if (!pb->active) continue;

        if (CheckCollisionRecs(GetBulletHitbox(pb), bossBox))
        {
            pb->active = false;

            if (DamageBoss(boss))
            {
                // Boss distrutto: una raffica di esplosioni sparse sul suo corpo
                for (int k = 0; k < 10; k++)
                {
                    Vector2 p = {
                        boss->position.x + GetRandomValue(-60, 60),
                        boss->position.y + GetRandomValue(-40, 40)
                    };
                    SpawnExplosion(explosions, p);
                }
                return true;
            }
        }
    }

    return false;
}
