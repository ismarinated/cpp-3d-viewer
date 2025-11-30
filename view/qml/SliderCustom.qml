import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Slider {
    id: root
    from: 0
    to: 10
    stepSize: 1
    value: 5

    Layout.fillWidth: true
    snapMode: Slider.SnapAlways

    background: Rectangle {
        implicitHeight: 5
        radius: 3
        color: "#555555"
        anchors.verticalCenter: parent.verticalCenter

        Rectangle {
            width: root.visualPosition * parent.width
            height: parent.height
            radius: 3
            color: "#2f74db" 
        }
    }

    handle: Rectangle {
        width: 18
        height: 18
        radius: 12
        x: parent.leftPadding + parent.visualPosition * (parent.availableWidth - width)
        y: parent.height / 2 - height / 2
        color: "#ccc"
        border.color: parent.down ? Qt.darker("#2f74db", 1.4) :
                (parent.hovered ? Qt.darker("#2f74db", 1.2) : "#2f74db")
        border.width: parent.down ? 4 :
                (parent.hovered ? 3 : 2)
    }
}