#ifndef BULLET_H
#define BULLET_H

#include <QObject>
#include <QTimer>

class Controller;

class Bullet: public QObject
{
    Q_OBJECT

    // q property is a macro, allows changes to sync to qml
    Q_PROPERTY(double x READ x WRITE setX NOTIFY xChanged)
    Q_PROPERTY(double y READ y WRITE setY NOTIFY yChanged)

// class constructor
public:
    Bullet(Controller* controller, QObject* parent = nullptr);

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

public slots:
    void updateBullet();

signals: // Qt signals, use emit to send signal
    void xChanged();
    void yChanged();
    void bulletLost(Bullet* bullet);

private:
    double m_x; // stores current x position
    double m_y; // stores current y position
    double xSpeed; // stores increment to change x
    double ySpeed; // stores increment to change y
    double minPos; // stores the minimum value for x and y position 0
    double maxX; // maximum movement of x in width
    double maxY; // maximum move of y in height
    QTimer bulletTime;

};

#endif // BULLET_H
