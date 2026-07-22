import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import "../Components"

Item {
    id: base
    property list<string> columns
    property list<int> columnWidths
    property string expandColumn: columns[0]

    property var model: ListModel { }
    property int currentIndex

    signal itemSelected(int index)

    SplitView {
        /*
        x: 15
        y: 15
        width: parent.width - 30*/
        width: parent.width
        height: 25

        id: splitView

        // All headers
        Repeater {
            model: base.columns

            ItemDelegate {
                required property string modelData
                required property int index

                SplitView.preferredWidth: 100
                SplitView.minimumWidth: 40
                SplitView.fillHeight: true
                SplitView.fillWidth: modelData == expandColumn //index == 0 ? true: false
                clip: true
                id: titleHeader

                text: modelData

                onWidthChanged: {
                    base.columnWidths[index] = width

                    /*
                    for (let i = 0; i < listView.count; i++) {
                        var row = listView.itemAtIndex(i)
                        if (!row) {
                            continue
                        }

                        row.columnChanged(base.columnWidths)
                    }*/
                    //console.log(listView.itemAtIndex(0).columnChanged)
                }
            }
        }

        handle: Item {
            implicitWidth: 2
            implicitHeight: 15

            Rectangle {
                anchors.centerIn: parent

                width: 2
                height: parent.height

                color: "#44444444"
            }
        }
    }

    CardFrame {
        id: baseContent

        /*
        y: 50
        x: 15
        width: parent.width - 30
        height: parent.height - 65*/

        x: 0
        y: splitView.height + 5
        width: parent.width
        height: parent.height - splitView.height - 5
        //anchors.margins: 15
        radius: 5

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

                currentIndex: base.currentIndex
                model: base.model
                delegate: songsDelegate

                Component {
                    id: songsDelegate

                    Item {
                        //property int row: 0
                        property int indexOfThisDelegate: index
                        id: baseDelegate
                        width: baseContent.width
                        height: 26

                        property list<int> columnWidths: base.columnWidths


                        /*
                        signal columnChanged(var newColumnWidths)

                        onColumnChanged: (newColumnWidths) => {
                            columnWidths = newColumnWidths

                            let rows = internalRow.children
                            for (let i = 0; i < rows.length; i++) {
                                let row = rows[i]
                                if (row.count === undefined) {  // make sure we're grabbing an item and NOT a repeater
                                    row.width = newColumnWidths[i] - (i == 0 ? 10 : 0)    // first element is 10 pixels smaller to account for listview padding
                                }
                            }
                        }*/

                        ItemDelegate {
                            width: parent.width - 5
                            height: parent.height
                            highlighted: base.currentIndex === indexOfThisDelegate
                            onClicked: {
                                base.currentIndex = indexOfThisDelegate
                                base.itemSelected(base.currentIndex)
                            }
                        }

                        Row {
                            x: 15
                            height: parent.height
                            width: parent.width - 30
                            id: internalRow
                            property var allData: model

                            anchors.margins: 2

                            Repeater {
                                model: base.columns

                                Item {
                                    required property string modelData
                                    required property int index
                                    property int separatorWidth: 5

                                    width: baseDelegate.columnWidths[index] - (index == 0 ? 10 : 0)
                                    //width: 200
                                    //width: base.columnWidths[index]
                                    height: internalRow.height

                                    Label {
                                        id: internalText
                                        text: internalRow.allData[modelData]
                                        //text: base.columnWidths[0]

                                        //text: parent.width * 10000
                                        //width: titleHeader.width - 10
                                        width: (parent.width - separatorWidth)
                                        height: parent.height
                                        verticalAlignment: Text.AlignVCenter
                                    }
                                    Item {
                                        width: separatorWidth
                                        height: parent.height
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
