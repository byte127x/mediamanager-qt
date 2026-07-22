import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../Components"

CardFrame {
    height: 100
    width: 800
    property var bridge

    ListBox {
        id: listView
        delegate: queueDelegate

        anchors.fill: parent
        anchors.margins: 15
    }

    Component {
        id: queueDelegate

        Item {
            //property int row: 0
            property int indexOfThisDelegate: index
            id: baseDelegate
            width: listView.width
            height: 50

            ItemDelegate {
                width: parent.width - 5
                height: parent.height
                highlighted: listView.currentIndex === indexOfThisDelegate
                onClicked: {
                    listView.currentIndex = indexOfThisDelegate

                    bridge.index = listView.currentIndex
                }
            }

            RowLayout {
                width: parent.width - 30
                height: parent.height

                anchors.margins: 2
                x: 15
                spacing: 10
                //anchors.leftMargin: 15

                //highlighted: clicked

                Picture {
                    Layout.preferredHeight: 35
                    Layout.preferredWidth: 35
                    source: imgsrc
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    Layout.maximumHeight: 35
                    Label {
                        text: name
                        verticalAlignment: Text.AlignVCenter
                        Layout.fillHeight: true
                        Layout.fillWidth: true
                    }

                    Label {
                        text: artist
                        verticalAlignment: Text.AlignVCenter
                        Layout.fillHeight: true
                        Layout.fillWidth: true
                    }
                }
            }
        }
    }


    Connections {
        target: cppbridge

        function onUpdateQueue(queue) {
            listView.model.clear()
            for (let i = 0; i < queue.length; i++) {
                let extractedInfo = bridge.libraryExtractSongInfo(queue[i])
                //let extractedInfo = ["a", "b", ""]
                listView.model.append({
                    "name": extractedInfo[0],
                    "artist": extractedInfo[1],
                    "imgsrc": extractedInfo[5],
                })

            }
        }

        function onDisplayMediaInfo() {
            listView.currentIndex = bridge.index
        }
    }
}
