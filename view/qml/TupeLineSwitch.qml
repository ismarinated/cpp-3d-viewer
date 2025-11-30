import QtQuick
import QtQuick.Controls

Item {
    id: root
    property string mode: "solid"
    width: 190;

    Row {
        spacing: 12

        CustomButton {
            id: parallelBtn
            text: "dash"
            checked: true
            onClicked: root.modeChanged("parallel")
        }

        CustomButton {
            id: centralBtn
            text: "central"
            onClicked: root.modeChanged("central")
        }

        LabelSmall {
            leftPadding: 40
            text: "move" 
        }
    }

    ButtonGroup {
        id: group
        buttons: [parallelBtn, centralBtn]
    }
}