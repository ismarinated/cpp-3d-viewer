import QtQuick
import QtQuick.Layouts

Rectangle {
    property alias valueText: valueLabel.text
    radius: 8
    height: 28
    width: Math.max(44, valueLabel.implicitWidth)
    color: "#333846"
    border.color: "#1d4786"
    border.width: 1

    RowLayout {
        anchors.fill: parent
        anchors.margins: 6
        Text {
            id: valueLabel
            color: "#ccc"
            font.pixelSize: 14
            text: "0"
        }
    }
}
