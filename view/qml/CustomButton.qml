import QtQuick
import QtQuick.Controls

Button {
    property var widthB: 85
    property var bottomPaddingB: 0

    id: control
    checkable: true
    width: widthB; height: 30

    background: Rectangle {
        radius: 8
        
        border.color: control.checked ? "#2f74db" : "#666"
        border.width: control.checked ? 3 :
                (control.hovered ? 3 : 2)
        color: control.checked ? "#333846" : "#444"
    }

    contentItem: Text {
        text: control.text
        font.pixelSize: 14
        font.bold: control.checked ? true : control.hovered
        font.family: "Verdana"; 
        color: control.checked ? "#2f74db" : "#ccc"
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        bottomPadding: bottomPaddingB
    }
}