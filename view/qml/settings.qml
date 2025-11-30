import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root
    width: 400
    height: 700

    Rectangle {
        id: mainRect
        width: parent.width
        height: parent.height
        anchors.fill: parent
        color: openGLView ? openGLView.backgroundColor : "#000000"

        ColumnLayout {
            id: settingsCol
            width: parent.width
            height: parent.height
            spacing: 10

            Item { Layout.fillHeight: true; implicitHeight: 10 }

            // ====== Вершины ======
            SettingsCard {
                contentComponent: Component {
                    ColumnLayout {
                        spacing: 12
                        width: parent.width
                        height: parent.height

                        RowLayout {
                            spacing: 12
                            Layout.fillHeight: true;
                            Layout.fillWidth: true;
                            Layout.topMargin: 10
                            Layout.leftMargin: 10
                            ColorRow {
                                colors: ["#fd4646", "#ffda34", "#2bff00", "#00eeff", "#0400ff", "#ff00c8"]
                                onColorPicked: function(c) {
                                    if (openGLView) openGLView.setVertexColor(c)
                                }
                            }
                            LabelSmall { 
                                Layout.rightMargin: 10
                                text: "vertecies" 
                            }
                        }

                        RowLayout {
                            spacing: 10
                            Layout.leftMargin: 10
                            Layout.bottomMargin: 50
                            DoubleSwitcher {
                                firstTitle: "■"
                                secondTitle: "⨉"
                                mode: openGLView && openGLView.vertexMode ? "■" : "⨉"
                                widthButton: 35
                                Layout.bottomMargin: 30
                                onModeChanged: function() {
                                    if (openGLView) {
                                        openGLView.setVertexMode(mode === "■"? true : false)
                                    }
                                }
                            }
                            SliderCustom {
                                id: vertexSize
                                from: 1; to: 20; stepSize: 1; value: openGLView ? openGLView.vertexSize : 7
                                onMoved: if (openGLView) openGLView.setVertexSize(value)
                            }
                            ValueBadge { 
                                Layout.rightMargin: 10
                                valueText: Math.round(vertexSize.value).toString() 
                            }
                        }
                    }
                }
            }

            // ====== Линии ======
            SettingsCard {
                implicitHeight: 50
                contentComponent: Component {
                    ColumnLayout {
                        spacing: 12
                        RowLayout {
                            spacing: 12
                            Layout.leftMargin: 10
                            ColorRow {
                                colors: ["#fd4646", "#ffda34", "#2bff00", "#00eeff", "#0400ff", "#ff00c8"]
                                onColorPicked: function(c) {
                                    if (openGLView) openGLView.setLineColor(c)
                                }
                            }
                            LabelSmall { 
                                Layout.rightMargin: 10
                                text: "lines" 
                            }
                        }

                    }
                }
            }

            // ====== Перемещение ======
            SettingsCard {
                implicitHeight: 170
                contentComponent: Component {
                    ColumnLayout {
                        spacing: 5
                        RowLayout {
                            spacing: 12
                            Layout.bottomMargin: 5
                            DoubleSwitcher {
                                firstTitle: "parallel"
                                secondTitle: "central"
                                mode: openGLView && openGLView.projectionMode === 0 ? "parallel" : "central"
                                Layout.topMargin: 10
                                Layout.bottomMargin: 30
                                Layout.leftMargin: 10
                                onModeChanged: function() {
                                    if (openGLView) {
                                        openGLView.setProjectionMode(mode === firstTitle ? 0 : 1)
                                    }
                                }
                            }
                            LabelSmall {
                                Layout.leftMargin: 35
                                topPadding: 5
                                text: "move" 
                            }
                        }
                        RowLayout {
                            spacing: 12
                            Layout.leftMargin: 13
                            Layout.bottomMargin: 5
                            LabelSmall { 
                                bottomPadding: 3
                                text: "x" 
                            }
                            SliderCustom {
                                id: moveX
                                from: -15; to: 15; stepSize: 1; value: 0
                                onMoved: if (openGLView) openGLView.setTransform(0, value)
                            }
                            ValueBadge { 
                                Layout.rightMargin: 10
                                valueText: Math.round(moveX.value).toString() 
                            }
                        }
                        RowLayout {
                            spacing: 12
                            Layout.leftMargin: 13
                            Layout.bottomMargin: 5
                            LabelSmall { 
                                bottomPadding: 4
                                text: "y" 
                            }
                            SliderCustom {
                                id: moveY
                                from: -15; to: 15; stepSize: 1; value: 0
                                onMoved: if (openGLView) openGLView.setTransform(1, value)
                            }
                            ValueBadge { 
                                Layout.rightMargin: 10
                                valueText: Math.round(moveY.value).toString() 
                            }
                        }
                        RowLayout {
                            spacing: 12
                            Layout.leftMargin: 13
                            Layout.bottomMargin: 10
                            LabelSmall { 
                                bottomPadding: 3
                                text: "z" 
                            }
                            SliderCustom {
                                id: moveZ
                                from: -15; to: 15; stepSize: 1; value: 0
                                onMoved: if (openGLView) openGLView.setTransform(2, value)
                            }
                            ValueBadge { 
                                Layout.rightMargin: 10
                                valueText: Math.round(moveZ.value).toString() 
                            }
                        }
                    }
                }
            }

            SettingsCard {
                implicitHeight: 130
                contentComponent: Component {
                    RowLayout {
                        spacing: 1
                        LabelSmall {
                            Layout.topMargin: 110
                            Layout.leftMargin: 8
                            text: "rotation"
                            font.pixelSize: 22
                            transform: Rotation {
                                angle: -90
                            } 
                        }
                        ColumnLayout {
                            RowLayout {
                                spacing: 12
                                Layout.leftMargin: -65
                                Layout.bottomMargin: 5
                                LabelSmall { 
                                    bottomPadding: 3
                                    text: "x" 
                                }
                                SliderCustom {
                                    id: rotationX
                                    from: -360; to: 360; stepSize: 30; value: 0
                                    onMoved: if (openGLView) openGLView.setTransform(3, value)
                                }
                                ValueBadge { 
                                    Layout.rightMargin: 10
                                    valueText: Math.round(rotationX.value).toString() 
                                }
                            }
                            RowLayout {
                                spacing: 12
                                Layout.leftMargin: -65
                                Layout.bottomMargin: 5
                                LabelSmall { 
                                    bottomPadding: 4
                                    text: "y" 
                                }
                                SliderCustom {
                                    id: rotationY
                                    from: -360; to: 360; stepSize: 30; value: 0
                                    onMoved: if (openGLView) openGLView.setTransform(4, value)
                                }
                                ValueBadge { 
                                    Layout.rightMargin: 10
                                    valueText: Math.round(rotationY.value).toString() 
                                }
                            }
                            RowLayout {
                                spacing: 12
                                Layout.leftMargin: -65
                                Layout.bottomMargin: 10
                                LabelSmall { 
                                    bottomPadding: 3
                                    text: "z" 
                                }
                                SliderCustom {
                                    id: rotationZ
                                    from: -360; to: 360; stepSize: 30; value: 0
                                    onMoved: if (openGLView) openGLView.setTransform(5, value)
                                }
                                ValueBadge { 
                                    Layout.rightMargin: 10
                                    valueText: Math.round(rotationZ.value).toString() 
                                }
                            }
                        }
                    }
                }
            }

            // ====== Масштабирование ======
            SettingsCard {
                implicitHeight: 50
                contentComponent: Component {
                    ColumnLayout {
                        spacing: 5
                        RowLayout {
                            spacing: 12
                            Layout.leftMargin: 13
                            LabelSmall { 
                                bottomPadding: 3
                                text: "scale"
                            }
                            SliderCustom {
                                id: scale
                                from: 0.25; to: 8; stepSize: 0.25; value: 1
                                onMoved: if (openGLView) openGLView.setTransform(6, value)
                            }
                            ValueBadge { 
                                Layout.rightMargin: 10
                                valueText: scale.value.toString() 
                            }
                        }
                    }
                }
            }


            // ====== Фон ======
            SettingsCard {
                implicitHeight: 50 
                contentComponent: Component {
                    ColumnLayout {
                        spacing: 12
                        RowLayout {
                            spacing: 12
                            Layout.leftMargin: 10
                            ColorRow {
                                colors: ["#000000", "#2e2e2e", "#8b8b8b", "#ffffff", "#6f77b8", "#45ff20"]
                                onColorPicked: function(c) {
                                    if (openGLView) openGLView.setBackgroundColor(c)
                                }
                            }
                            LabelSmall { 
                                Layout.rightMargin: 10
                                text: "background" 
                            }
                        }
                    }
                }
            }

            // ====== Информация ======
            SettingsCard {
                implicitHeight: 85 
                contentComponent: Component {
                    RowLayout {
                        spacing: 1
                        ColumnLayout {
                            spacing: 6
                            width: 100 
                            InfoRow { 
                                label: "Vertecies"; 
                                value: openGLView ? openGLView.verteciesCount  : "0" 
                                Layout.topMargin: 8
                                Layout.leftMargin: 13
                            }
                            InfoRow { 
                                label: "Edges"; 
                                value: openGLView ? openGLView.polygonsCount : "0" 
                                Layout.leftMargin: 13
                            }
                            InfoRow { 
                                label: "File"; 
                                value: openGLView ? openGLView.fileName : ""
                                Layout.leftMargin: 13
                                Layout.bottomMargin: 8
                            }
                        }
                        Column {
                            spacing: 10
                            Layout.leftMargin: -10
                            Row {
                                spacing: 10
                                anchors.horizontalCenter: file.horizontalCenter
                                SetButton{
                                    id: gif
                                    text: ".gif"
                                    onClicked: function(c) {
                                        if (openGLView) openGLView.saveGIF()
                                    }
                                }
                                SetButton{
                                    id: jpeg
                                    text: ".jpeg"
                                    onClicked: function(c) {
                                        if (openGLView) openGLView.saveJPEG()
                                    }
                                }
                                SetButton{
                                    id: bmp
                                    text: ".bmp"
                                    onClicked: function(c) {
                                        if (openGLView) openGLView.saveBMP()
                                    }
                                }
                            }
                            PrimaryButton{
                                id: file
                                text: "Upload file"
                                onClicked: function(c) {
                                    if (openGLView) openGLView.openFileDialog()
                                }
                            }
                        }
                    }
                }
            }

            Item { Layout.fillHeight: true; implicitHeight: 10 }
        }
    }
}