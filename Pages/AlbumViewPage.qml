import QtQuick
import QtQuick.Layouts
import "../Components"

CardFrame {
    property int albumID: 0
    property int playingSongID: -1
    property list<int> songIDs
    id: base


    function updateTracklistHighlight() {
        let songIsPlaying = -1

        for (let i = 0; i < songIDs.length; i++) {
            let songID = songIDs[i]
            if (songID === base.playingSongID) {
                songIsPlaying = i
            }
        }

        trackList.currentIndex = songIsPlaying
    }

    function updateAlbumInfo() {
        // Get album info from backend
        let basicAlbumInfo = cppbridge.libraryExtractAlbumInfo(albumID)
        albumText.text = basicAlbumInfo[0]
        detailsText.text = `${basicAlbumInfo[1]} • ${basicAlbumInfo[2]} • ${basicAlbumInfo[3]}`
        albumArt.source = basicAlbumInfo[4]

        trackList.model.clear()
        trackList.currentIndex = -1

        let albumTracklist = cppbridge.libraryGetAlbumTracklist(albumID)
        let discNums = albumTracklist[0]
        let trackNums = albumTracklist[1]
        let songIDs = albumTracklist[2]

        // Display album info in list
        for (let songIdx = 0; songIdx < songIDs.length; songIdx++) {
            let songID = songIDs[songIdx]
            let songInfo = cppbridge.libraryExtractSongInfo(songID)

            trackList.model.append({
                "#": `${discNums[songIdx]}-${trackNums[songIdx]}`,
                "Title": songInfo[0],
                "🕒": songInfo[4],
            })
        }

        base.songIDs = songIDs
        updateTracklistHighlight()
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 15
        spacing: 10

        GridLayout {
            Layout.maximumHeight: 170
            columns: 2
            columnSpacing: 10

            Picture {
                id: albumArt
                Layout.fillHeight: true
                Layout.minimumWidth: height
                Layout.preferredWidth: height

                Layout.rowSpan: 3
                radius: 10
            }

            ColumnLayout {
                Layout.margins: 5
                Layout.fillWidth: true
                spacing: 10

                Label { text: "BRING YOUR BOARD!!"; type: "h1"; Layout.fillWidth: true; id: albumText; }
                Label { text: "ELLEGARDEN • 2003 • Pop Punk"; type: "h3"; Layout.fillWidth: true; id: detailsText}

                RowLayout {
                    Layout.topMargin: 5
                    Button { text: "Play Album"; width: 100; centerText: true }
                    Button { text: "Edit Album"; width: 100; centerText: true }
                }
            }
        }

        ColumnView {
            Layout.fillHeight: true
            Layout.fillWidth: true
            id: trackList

            columns: ["#", "Title", "🕒"]
            expandColumn: "Title"

            onItemSelected: function(index) {
                cppbridge.setQueue(base.songIDs)
                cppbridge.setIndex(index)
            }
        }
    }

    Connections {
        target: cppbridge

        function onDisplayMediaInfo(_, _2, _3, _4, id) {
            base.playingSongID = id
            updateTracklistHighlight(id)
        }
    }
}
