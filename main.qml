import QtQuick 2.15
import QtQuick.Window 2.15
import QtMultimedia

Window {
    width: 400
    height: 720
    maximumHeight: 720
    minimumHeight: 720
    maximumWidth: 400
    minimumWidth: 400
    visible: true
    color: "#1C253D"
    title: qsTr("Qt C++ Invaders Game")

    SoundEffect
    {
        id: zap
        source: "qrc:/sounds/laser_1.wav"
    }

    Item {
        id: player
        width: 50
        height: 50
        x: control.x
        y: control.y
        focus: true //this makes this item the default to pick on keypress

        Image
        {
            id: playerimage
            anchors.fill: parent
            source: "qrc:/player/shiplight.png"
        }


        // Javascript used here for simple key press logic
        Keys.onPressed: (event) =>
                        {

                            if(event.key === Qt.Key_Left)
                            {
                                control.moveLeft()
                            }
                            if(event.key === Qt.Key_Right)
                            {
                                control.moveRight()
                            }
                            if(event.key === Qt.Key_Up)
                            {
                                control.applyThrust()
                            }
                            if(event.key === Qt.Key_Space)
                            {
                                control.fireBullet()
                            }

                        }

    }

    Text
    {
        id: scoreBoard
        text: "Score: " + control.showScore()
        font.family: "PT Mono"
        font.bold: true
        font.pointSize: 20
        color: "white"
        x: 20
        y: 20

        Connections
        {
            target: control
            function onScoreChanged(){
                scoreBoard.text = "Score: " + control.showScore()
            }
        }

    }

    // repeaters allow us to create repeated objects, model goes to the controller list
    Repeater {
        model: control.bullets
        delegate: Bullet{}
    }

    Repeater {
        model: control.enemies
        delegate: Enemy{}
    }


}
