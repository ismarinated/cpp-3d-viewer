import QtQuick
import QtQuick.Controls


Button {
    id: control
    width: 50; height: 25

    background: Rectangle {
        radius: 8
        
        border.color: "#2f74db"
        border.width: control.down ? 4 :
                (control.hovered ? 3 : 2)
        color: "#333846"
    }

    contentItem: Text {
        text: control.text
        font.pixelSize: 12
        font.bold: true 
        font.family: "Verdana"; 
        color: "#ccc"
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }
}