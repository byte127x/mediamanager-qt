import QtQuick
import QtQuick.Layouts
import QtQuick.Controls

ScrollView {
    property int minWidth: 170
    property int maxWidth: 220
    property var albumData: ListModel {}

    property int maxColumns: Math.min(albumData.count, Math.max(1, Math.floor(width / minWidth)))
    property real newChildSize: Math.min(width / maxColumns, maxWidth)

    contentHeight: internalGrid.height

    Item {}


    GridLayout {
        property real gridWidth: Math.min(parent.width, maxColumns * newChildSize)

        width: gridWidth
        columns: Math.round(gridWidth / newChildSize)
        id: internalGrid
        columnSpacing: 5

        Repeater {
            id: albumRepeater
            model: albumData
            AlbumCard {
                id: card

                //title: modelData[0]
                //artist: modelData[1]
                required property var modelData

                title: modelData.name
                artist: modelData.artist
                albumID: modelData.id
                imgSource: modelData.img

                Layout.preferredWidth: newChildSize - internalGrid.columnSpacing
                height: 1
                Layout.minimumHeight: newChildSize + (cardHeight - cardWidth)
                //Layout.minimumHeight: newChildSize * cardAspectRatio


                /*
                Component.onCompleted: {
                    if (modelData[2]) {
                        card.imgSource = modelData[2]
                    } else {
                        card.imgSource = "qrc:/ImgAssets/album.svg"
                    }
                }
                */
            }
        }
    }

}
