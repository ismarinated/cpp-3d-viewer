import QtQuick
import QtQuick.Layouts
import QtQuick.Controls

Row {
    id: row
    property var colors: []
    signal colorPicked(color c)
    spacing: 8

    Repeater {
        model: colors
        delegate: Button {
            id: btn_color
            width: 30; height: 30
            hoverEnabled: true
            background: Rectangle {
                anchors.fill: parent
                radius: 8
                border.color: btn_color.down ? Qt.darker("#2f74db", 1.4) :
                        (btn_color.hovered ? Qt.darker("#2f74db", 1.2) : "#2f74db")
                border.width: btn_color.down ? 4 :
                        (btn_color.hovered ? 3 : 2)
                color: modelData
            }
            onClicked: row.colorPicked(modelData)
        }
    }
}