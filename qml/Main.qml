import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: window

    width: 900
    height: 560
    visible: true
    title: qsTr("QML Splash Modal Example")
    color: "#101217"

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 20

        Label {
            text: qsTr("Reusable QML splash modal")
            color: "white"
            font.pixelSize: 28
            font.weight: Font.DemiBold
            Layout.alignment: Qt.AlignHCenter
        }

        Label {
            text: qsTr("Use the button or call splash.toggle() from QML to show and hide it.")
            color: "#b7bdc8"
            font.pixelSize: 15
            Layout.alignment: Qt.AlignHCenter
        }

        Button {
            text: splash.visible ? qsTr("Hide Splash") : qsTr("Show Splash")
            Layout.alignment: Qt.AlignHCenter
            onClicked: splash.toggle()
        }
    }

    SplashModal {
        id: splash
        anchors.fill: parent
        iconSource: "qrc:/qt/qml/QMLQount/assets/Icon.png"
        informationText: qsTr("Preparing QMLQount services...")
        visible: true
    }
}
