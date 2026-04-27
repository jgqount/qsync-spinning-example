import QtQuick
import QtQuick.Controls

Popup {
    id: root

    property alias iconSource: icon.source
    property string informationText: ""
    property bool spinning: false
    property color overlayColor: "transparent"
    property color panelColor: "#ffffff"
    property color ringColor: "#9cff00"
    property color ringTrackColor: "#e2e6ec"
    property color textColor: "#2b3038"
    property int iconSize: 112
    property int ringSize: 192

    modal: true
    dim: true
    focus: true
    closePolicy: Popup.NoAutoClose
    width: parent.width 
    height: parent.height
    x: parent ? Math.round((parent.width - width) / 2) : 0
    y: parent ? Math.round((parent.height - height) / 2) : 0
    padding: 0

    onOpened: forceActiveFocus()

    Overlay.modal: Rectangle {
        color: root.overlayColor
    }

    background: Rectangle {
        radius: 28
        color: root.panelColor
        border.color: "#ffffff"
        border.width: 1
    }

    contentItem: Item {
        focus: true

        TapHandler {
            acceptedButtons: Qt.AllButtons
            onTapped: {
                root.Window.window.raise()
                root.Window.window.requestActivate()
                root.forceActiveFocus()
            }
        }

        Column {
            anchors.fill: parent
            anchors.margins: 28
            spacing: 18

            Item {
                width: parent.width
                height: root.ringSize

                Item {
                    id: spinner

                    width: root.ringSize
                    height: root.ringSize
                    anchors.centerIn: parent
                    visible: root.spinning

                    onVisibleChanged: {
                        if (!visible) {
                            rotation = 0
                        }
                    }

                    RotationAnimator on rotation {
                        from: 0
                        to: 360
                        duration: 1100
                        loops: Animation.Infinite
                        running: root.spinning
                    }

                    Canvas {
                        id: ringCanvas

                        anchors.fill: parent
                        antialiasing: true

                        onPaint: {
                            var ctx = getContext("2d")
                            var center = width / 2
                            var radius = (Math.min(width, height) - 10) / 2

                            ctx.clearRect(0, 0, width, height)
                            ctx.lineWidth = 6
                            ctx.lineCap = "round"

                            ctx.beginPath()
                            ctx.strokeStyle = root.ringTrackColor
                            ctx.arc(center, center, radius, 0, Math.PI * 2)
                            ctx.stroke()

                            ctx.beginPath()
                            ctx.strokeStyle = root.ringColor
                            ctx.arc(center, center, radius, -Math.PI / 2, Math.PI * 0.85)
                            ctx.stroke()
                        }
                    }
                }

                Image {
                    id: icon

                    width: root.iconSize
                    height: root.iconSize
                    anchors.centerIn: parent
                    fillMode: Image.PreserveAspectFit
                    smooth: true
                }
            }

            Label {
                width: parent.width
                text: root.informationText
                color: root.textColor
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                wrapMode: Text.WordWrap
                font.pixelSize: 16
                font.weight: Font.Medium
            }
        }
    }
}
