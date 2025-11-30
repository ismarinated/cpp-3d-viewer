import QtQuick
import QtQuick.Layouts

RowLayout {
    property alias label: labelText.text
    property alias value: valueText.text
    spacing: 8

    Text { id: labelText; color: "#aab2bf"; font.pixelSize: 14 }
    Text { 
        id: valueText
        color: "#e8edf3"
        font.pixelSize: 14
        elide: Text.ElideRight
        Layout.preferredWidth: 155
        Layout.maximumWidth: 155
        clip: true
    }
}