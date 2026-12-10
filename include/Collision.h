#ifndef COLLISION_H
#define COLLISION_H

#include "Bullet.h"
#include "EnemyBullet.h"
#include "Enemy.h"
#include "Player.h"
#include "Explosion.h"
#include "Boss.h"


// I proiettili del giocatore e quelli nemici si distruggono a vicenda
void CheckBulletVsBullet(BulletManager *playerBullets, EnemyBulletManager *enemyBullets);
int CheckBulletsVsEnemies(BulletManager *playerBullets, EnemyManager *enemies, ExplosionManager *explosions);
void CheckEnemyBulletsVsPlayer(EnemyBulletManager *enemyBullets, Player *player);
void CheckEnemiesVsPlayer(EnemyManager *enemies, Player *player, ExplosionManager *explosions);
bool CheckBulletsVsBoss(BulletManager *playerBullets, Boss *boss, ExplosionManager *explosions);

#endif