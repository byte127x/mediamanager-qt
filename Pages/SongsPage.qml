import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import "../Components"

CardFrame {
    property var bridge
    property int margin: 15

    property int statusbarMargin: 10
    property int statusbarHeight: 16

    ColumnView {
        id: listView

        x: margin
        y: margin
        width: parent.width - (margin * 2)
        height: parent.height - (margin * 2) - statusbarHeight - statusbarMargin

        columns: ["Title", "Artist", "Album", "Year", "Duration"]
        onItemSelected: function(index) {
            cppbridge.playSongFromAllSongs(index);
        }
    }

    Label {
        x: margin + 5
        y: parent.height - statusbarHeight - margin
        height: statusbarHeight
        width: parent.width - (margin * 2) - 10

        id: statusbar
        text: "9999 Songs • 45:30 Hours • 69.7 TB"
    }


    Connections {
        target: cppbridge

        function onLibraryLoaded(songsCount) {
            for (let i = 0; i < songsCount; i++) {
                let extractedInfo = bridge.libraryExtractSongInfo(i)
                listView.model.append({
                    "Title": extractedInfo[0],
                    "Artist": extractedInfo[1],
                    "Album": extractedInfo[2],
                    "Year": extractedInfo[3],
                    "Duration": extractedInfo[4],
                })
            }

            statusbar.text = `${songsCount} Songs •`
        }

        function onDisplayMediaInfo(_, _2, _3, _4, songID) {
            listView.currentIndex = songID
        }
    }
}

