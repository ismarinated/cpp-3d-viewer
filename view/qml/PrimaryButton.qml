import QtQuick
import QtQuick.Controls

Button {
    id: btn
    width: 105; height: 30

    background: Rectangle {
        anchors.fill: parent
        radius: 8
        color: btn.down ? Qt.darker("#2f74db", 1.3) :
                (btn.hovered ? Qt.darker("#2f74db", 1.1) : "#2f74db")
        border.color: "#333846"
        border.width: btn.down ? 4 :
                (btn.hovered ? 3 : 2)
        Rectangle {
            height: parent.height + (btn.down ? 10 :
                (btn.hovered ? 8 : 6))
            width: parent.width + (btn.down ? 10 :
                (btn.hovered ? 8 : 6)
            )
            color: "transparent" 
            border.width: parent.border.width
            border.color: parent.color
            radius: parent.radius
            anchors.centerIn: parent
        }
    }

    contentItem: Text {
        text: btn.text
        font.pixelSize: 15
        font.bold: true
        font.family: "Verdana"; 
        color: "#ccc"
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }
}