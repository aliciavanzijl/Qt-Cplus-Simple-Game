#include "Controller.h"

Controller::Controller(QObject* parent): m_x(400/2 - 25), m_y(720 - 50), xSpeed(15), ySpeed(0), maxThrust(10), gravity(0.2), minPos(0), maxX(400 - 50), maxY(720 - 50)
{
    // creates timer signal and slot connection
    connect(&time, &QTimer::timeout, this, &Controller::updateState);
    time.start(16); // sets the timer, creates 60fps

    // creates enemy spawn timer and signal and slot connection
    connect(&spawnEnemy, &QTimer::timeout, this, &Controller::createEnemy);
    spawnEnemy.start(1000 + arc4random() % 2000); // sets the timer as randomly between 1-3 seconds
}

// Function Definitions
void Controller::moveLeft()
{
    setX(m_x - xSpeed);
    if(m_x < minPos)
    {
        setX(minPos);
    }
}

void Controller::moveRight()
{
    setX(m_x + xSpeed);
    if(m_x > maxX)
    {
        setX(maxX);
    }
}

void Controller::moveUp()
{
    setY(m_y - ySpeed);
    if(m_y < minPos)
    {
        setY(minPos);
    }
}

void Controller::moveDown()
{
    setY(m_y + ySpeed);
    if(m_y > maxY)
    {
        setY(maxY);
    }
}

void Controller::applyThrust()
{
    // This limits thrust so player can't easily leave bottom half of window
    if (m_y < (maxY/2 + 50)) // if the y value is lower than half way i.e. above the halfway mark
    {
        ySpeed = 0; // no thrust
    } else
    {
        ySpeed = maxThrust; //change ySpeed to maxThrust value
    }
    // note - button mashing may still cause thrust to apply a little too high, investigate
}

void Controller::fireBullet()
{
    Bullet* newBullet = new Bullet(this, this);
    newBullet->setX(m_x+20); // sets the bullet starting x to current x value of player
    newBullet->setY(m_y); // sets the bullet starting y to current y value of player
    bulletList.append(newBullet);
    emit bulletsChanged();
    qInfo()<<"Fired bullet"; //debug comment to terminal
}

// slot
void Controller::deleteBullet(Bullet* bullet)
{
    int index = bulletList.indexOf(bullet);
    if (index != -1)
    {
        delete bulletList[index]; // deletes contents
        bulletList.removeAt(index); // deletes the place in the list
        // NOTE this doesn't really free up memory! more research needed
        emit bulletsChanged();
        qInfo()<<"Deleted bullet"; //debug comment to terminal
    }
}

void Controller::createEnemy()
{
    Enemy* newEnemy = new Enemy();
    newEnemy->setX(arc4random() % 350); // sets enemy starting x to random place in window
    newEnemy->setY(-50); // sets enemy starting y to just outside top of window
    enemyList.append(newEnemy);
    emit enemiesChanged();
    //qInfo()<<"Created enemy"; //debug comment to terminal
}


// slot
void Controller::deleteEnemy(Enemy* enemy)
{
    int index = enemyList.indexOf(enemy);
    if (index != -1)
    {
        delete enemyList[index]; // deletes contents
        enemyList.removeAt(index); // deletes the place in the list
        // NOTE this doesn't really free up memory! more research needed
        emit enemiesChanged();
        qInfo()<<"Deleted enemy"; //debug comment to terminal
    }
}

QString Controller::showScore()
{
    return QString::number(score());
}

// slot
void Controller::updateState()
{
    m_y -= ySpeed; // increment y pos by ySpeed val up
    ySpeed -= gravity; // increment speed down by grav value

    // limit so doesn't leave bottom of screen
    if(m_y > maxY)
    {
        m_y = maxY;
    }

    checkCollision();

    emit yChanged();

}

//slot
void Controller::checkCollision()
{
    for(int i = bulletList.size() - 1; i >= 0; i--) {

        Bullet* bullet = bulletList[i];

        for(int j = enemyList.size() -1; j >= 0; j--)
        {
            Enemy* enemy = enemyList[j];

            double bulletLeft = bullet->x();
            double bulletRight = bullet->x() + 10;
            double bulletTop = bullet->y();
            double bulletBottom = bullet->y() + 10;

            double enemyLeft = enemy->x();
            double enemyRight = enemy->x() + 50;
            double enemyTop = enemy->y();
            double enemyBottom = enemy->y() + 50;

            if(bulletRight > enemyLeft && bulletLeft < enemyRight && bulletTop < enemyBottom && bulletBottom > enemyTop)
            {
                deleteBullet(bullet);
                deleteEnemy(enemy);
                setScore(score() + 10);
                emit scoreChanged();
                break;
            }


        }
    }
}
