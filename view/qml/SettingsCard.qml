import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root
    property Component contentComponent

    implicitWidth: 380
    implicitHeight: 90 
    Layout.alignment: Qt.AlignHCenter
    radius: 10
    color: "#3a3a3a"
    border.color: "#555"

    Loader {
        width: parent.width
        height: parent.height
        sourceComponent: root.contentComponent
    }
}