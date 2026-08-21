#include "Bullet.h"

#include "Controller.h"

Bullet::Bullet(Controller* controller, QObject* parent): ySpeed(10)
{
    // creates timer signal and slot connection
    connect(&bulletTime, &QTimer::timeout, this, &Bullet::updateBullet);
    bulletTime.start(16); // sets the timer, creates 60fps

    //connect bulletLost signal to controller port for deleting bullets
    connect(this, &Bullet::bulletLost, controller, &Controller::deleteBullet);
}

void Bullet::updateBullet()
{
    setY(m_y - ySpeed); // increment y pos by ySpeed val up

    // signal if bullet misses and end up out of bounds to trigger deletion
    if(m_y < 0)
    {
        emit bulletLost(this);
    }
}
