import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../Components"

CardFrame {
    property var delegate: defaultDelegate
    property var model: listView.model
    property var currentIndex: listView.currentIndex

    signal itemChanged(var item)

    id: baseContent
    radius: 5
    //anchors.fill: parent
    //anchors.margins: 15

    ScrollView {
        anchors.fill: parent
        anchors.topMargin: 5
        anchors.bottomMargin: 5
        anchors.leftMargin: 2
        anchors.rightMargin: 2

        ListView {
            id: listView
            boundsBehavior: Flickable.StopAtBounds
            clip: true

            model: ListModel { }
            delegate: baseContent.delegate

        }
    }

    Component {
        id: defaultDelegate

        Item {
            //property int row: 0
            property int indexOfThisDelegate: index
            id: baseDelegate
            width: listView.width
            height: 25

            ItemDelegate {
                width: parent.width - 5
                height: parent.height
                highlighted: listView.currentIndex === indexOfThisDelegate
                onClicked: {
                    listView.currentIndex = indexOfThisDelegate
                    itemChanged(listView.model.get(listView.currentIndex))
                }
            }

            Label {
                width: parent.width - 24
                height: parent.height

                anchors.margins: 2
                x: 12
                text: name
                verticalAlignment: Text.AlignVCenter
            }
        }
    }
}

