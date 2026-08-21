#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>
#include <QTimer>
#include "Bullet.h"
#include "Enemy.h"
#include <vector>
#include <QDebug>
#include <QQmlListProperty>


// add public QObject as sometimes it fails to inherit
class Controller: public QObject
{
    Q_OBJECT

    // q property is a macro, allows changes to sync to qml
    Q_PROPERTY(double x READ x WRITE setX NOTIFY xChanged)
    Q_PROPERTY(double y READ y WRITE setY NOTIFY yChanged)
    Q_PROPERTY(QQmlListProperty<Bullet> bullets READ bullets NOTIFY bulletsChanged)
    Q_PROPERTY(QQmlListProperty<Enemy> enemies READ enemies NOTIFY enemiesChanged)
    Q_PROPERTY(double score READ score WRITE setScore NOTIFY scoreChanged)

    // class constructor
public:
    Controller(QObject* parent = nullptr);

    // Getters to retrieve private variables
    // note - making the getter name the same as the variable name in q_property works best
    double x()
    {
        return m_x;
    }
    double y()
    {
        return m_y;
    }

    double score()
    {
        return m_score;
    }

    // Setters to update private variables
    void setX(double value)
    {
        if(m_x != value)
        {
            m_x = value;
            emit xChanged();
        }
    }
    void setY(double value)
    {
        if(m_y != value)
        {
            m_y = value;
            emit yChanged();
        }
    }

    void setScore(double value)
    {
        if(m_score != value)
        {
            m_score = value;
            emit scoreChanged();
        }
    }

    // invokable functions to call to move player
    // definitions in source file Controller.cpp

    Q_INVOKABLE void moveLeft();

    Q_INVOKABLE void moveRight();

    Q_INVOKABLE void moveUp();

    Q_INVOKABLE void moveDown();

    Q_INVOKABLE void applyThrust();

    // function to create new bullets
    Q_INVOKABLE void fireBullet();

    // function to create new enemies
    Q_INVOKABLE void createEnemy();

    Q_INVOKABLE QString showScore();

    // exposes c++ objects or class to qml
    QQmlListProperty<Bullet> bullets()
    {
        return QQmlListProperty(this, &bulletList);
    }

    QQmlListProperty<Enemy> enemies()
    {
        return QQmlListProperty(this, &enemyList);
    }

// slot takes timer signal to auto update y pos i.e. gravity
// definition in source file Controller.cpp
public slots:
    void updateState();
    void deleteBullet(Bullet* bullet);
    void deleteEnemy(Enemy* enemy);
    void checkCollision();

signals: // Qt signals, use emit to send signal
    void xChanged();
    void yChanged();
    void bulletsChanged();
    void enemiesChanged();
    void scoreChanged();

private:
    double m_x; // stores current x position
    double m_y; // stores current y position
    double xSpeed; // stores increment to change x
    double ySpeed; // stores increment to change y
    double minPos; // stores the minimum value for x and y position 0
    double maxX; // maximum movement of x in width
    double maxY; // maximum move of y in height
    double maxThrust; // fixed thrust value 15
    double gravity; // fixed gravity value 0.5
    QTimer time;
    QTimer spawnEnemy;
    QList<Bullet*> bulletList;
    QList<Enemy*> enemyList;
    double m_score = 0;

};

#endif // CONTROLLER_H
