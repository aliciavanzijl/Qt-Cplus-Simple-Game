#include "Enemy.h"

Enemy::Enemy(QObject* parent): ySpeed(1.5), minPos(0), maxX(400 - 50), maxY(720 - 50)
{
    // creates timer signal and slot connection
    connect(&enemyTime, &QTimer::timeout, this, &Enemy::updateEnemy);
    enemyTime.start(16); // 60 fps
}

void Enemy::updateEnemy()
{
    setY(m_y + ySpeed); // increment y pos by ySpeed val going down
}