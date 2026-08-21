import QtQuick 2.15

Rectangle
{
    id: bullet
    width: 10
    height: 10
    color: "red"
    radius: 10
    x: model.x
    y: model.y
}
