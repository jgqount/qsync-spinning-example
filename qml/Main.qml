import QtQml
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window

ApplicationWindow {
    id: window

    property int popupPanelWidth: 900
    property int popupPanelHeight: 300

    width: Screen.width
    height: Screen.height
    visible: true
    title: qsTr("QML Popup Example")
    color: "transparent"
    flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint
    modality: Qt.ApplicationModal

//    ColumnLayout {
//        anchors.centerIn: parent
//        spacing: 20
//
//        Label {
//            text: qsTr("Reusable QML icon popup")
//            color: "green"
//            font.pixelSize: 28
//            font.weight: Font.DemiBold
//            Layout.alignment: Qt.AlignHCenter
//        }
//
//        Label {
//            text: qsTr("C++ emits toggle every 10 seconds; QML only renders the state.")
//            color: "#ffffff"
//            font.pixelSize: 15
//            Layout.alignment: Qt.AlignHCenter
//        }
//
//        Button {
//            text: iconPopup.spinning ? qsTr("Stop Spinner") : qsTr("Start Spinner")
//            Layout.alignment: Qt.AlignHCenter
//            onClicked: popupController.toggleNow()
//        }
//    }

    IconPopup {
        id: iconPopup
        
        parent: Overlay.overlay
        panelWidth: window.popupPanelWidth
        panelHeight: window.popupPanelHeight
        overlayColor: "transparent"
        iconSource: "qrc:/qt/qml/QMLQount/assets/Icon.png"
        informationText: iconPopup.spinning
            ? popupController.spinMsg
            : popupController.idleMsg
        spinning: true

        Component.onCompleted: open()

        Connections {
            target: popupController

            function onToggle(spinning) {
                iconPopup.spinning = spinning
            }
        }
    }
}
