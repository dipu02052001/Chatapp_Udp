import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import Chat 1.0

ApplicationWindow {
    visible: true
    width: 360
    height: 640
    title: "Lets Chat"

    ChatBackend {
        id: chatBackend
        onMessageReceived: chatBox.text += msg + "\n"
    }

    Rectangle {
        anchors.fill: parent
        color: "white"

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 10
            spacing: 8

            TextField {
                placeholderText: "Enter your name"
                onEditingFinished: chatBackend.setUserName(text)
            }


            TextArea {
                id: chatBox
                readOnly: true
                Layout.fillWidth: true
                Layout.fillHeight: true
            }

            RowLayout {
                Layout.fillWidth: true

                TextField {
                    id: input
                    Layout.fillWidth: true
                    placeholderText: "Type message"
                }

                Button {
                    text: "Send"
                    onClicked: {
                        chatBackend.sendMessage(input.text)
                        input.text = ""
                    }
                }
            }
        }
    }

    Component.onCompleted: console.log("UI loaded")
}
