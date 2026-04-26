import QtQuick
import QtQuick.Controls

Item {
    id: root

    property alias iconSource: icon.source
    property string informationText: ""
    property color overlayColor: "#cc090b10"
    property color panelColor: "#f7f9fc"
    property color ringColor: "#9cff00"
    property color ringTrackColor: "#e2e6ec"
    property color textColor: "#2b3038"
    property int iconSize: 112
    property int ringSize: 168
    property int panelWidth: 320
    property int panelHeight: 300

    signal toggle()

    visible: false

    onToggle: visible = !visible

    Rectangle {
        anchors.fill: parent
        color: root.overlayColor
    }

    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.AllButtons
    }

    Rectangle {
        id: panel

        width: Math.min(root.panelWidth, root.width - 32)
        height: root.panelHeight
        anchors.centerIn: parent
        radius: 28
        color: root.panelColor
        border.color: "#ffffff"
        border.width: 1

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
                    visible: root.visible

                    RotationAnimator on rotation {
                        from: 0
                        to: 360
                        duration: 1100
                        loops: Animation.Infinite
                        running: spinner.visible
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
