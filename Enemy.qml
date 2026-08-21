import QtQuick 2.15

Item {
    id: enemy
    width: 50
    height: 50
    x: model.x
    y: model.y

    Image
    {
        id: enemyimage
        anchors.fill: parent
        source: "qrc:/enemy/enemy2.png"

    }
}

