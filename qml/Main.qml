import QtQml
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window

ApplicationWindow {
    id: window

    property int popupPanelWidth: 990
    property int popupPanelHeight: 300

    width: window.popupPanelWidth
    height: window.popupPanelHeight
    visible: true
    title: qsTr("QML Popup Example")
    color: "transparent"
    flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint
    modality: Qt.ApplicationModal

    Shortcut {
        sequences: [StandardKey.Quit]
        onActivated: Qt.quit()
    }

    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.AllButtons

        onPressed: function(mouse) {
            window.raise()
            window.requestActivate()
            iconPopup.forceActiveFocus()
            mouse.accepted = false
        }
    }


    IconPopup {
        id: iconPopup
        
        parent: Overlay.overlay
        overlayColor: "transparent"
        iconSource: "qrc:/qt/qml/QMLQount/assets/Icon.png"
        informationText: iconPopup.spinning
            ? popupController.spinMsg
            : popupController.idleMsg
        spinning: true

        onOpened: forceActiveFocus()

        Component.onCompleted: {
            open()
            forceActiveFocus()
        }

        Connections {
            target: popupController

            function onToggle(spinning) {
                iconPopup.spinning = spinning
            }
        }
    }
}
