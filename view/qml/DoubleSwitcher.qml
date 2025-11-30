import QtQuick
import QtQuick.Controls

Item {
    id: root
    property string firstTitle: ""
    property string secondTitle: ""
    property string mode: ""
    property var widthButton: 85
    width: widthButton + widthButton + 15;

    Row {
        spacing: 12

        CustomButton {
            id: firstBtn
            text: firstTitle
            widthB: widthButton
            checked: root.mode === firstTitle
            onClicked: root.mode = firstTitle
        }

        CustomButton {
            id: secondBtn
            text: secondTitle
            widthB: widthButton
            checked: root.mode === secondTitle
            onClicked: root.mode = secondTitle
        }
    }

    ButtonGroup {
        id: group
        buttons: [firstBtn, secondBtn]
    }
}