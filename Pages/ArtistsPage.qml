import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import "../Components"

CardFrame {
    function changeItem(item) {
        let artist = item["name"]

        //albumViewer.albumData = cppbridge.libraryGetArtistData(artist)

        let discogIDs = cppbridge.libraryGetArtistDiscography(artist)
        let artistData = cppbridge.libraryGetArtistData(artist)
        albumViewer.albumData.clear()

        for (let i = 0; i < artistData.length; i++) {
            albumViewer.albumData.append({
                "id": discogIDs[i],
                "name": artistData[i][0],
                 "artist": artistData[i][1],
                 "img": artistData[i][2]
            })
        }
    }

    SplitView {
        anchors.fill: parent
        anchors.margins: 15

        ListBox {
            SplitView.fillHeight: true
            SplitView.preferredWidth: 200
            SplitView.minimumWidth: 50

            id: listView

            onItemChanged: (item) => {
                changeItem(item)
            }
        }

        ResponsiveAlbumFrame {
            id: albumViewer
            //radius: 5
            SplitView.minimumWidth: 125

        }

        handle: Item {
            implicitWidth: 15
            implicitHeight: 15

            Rectangle {
                anchors.centerIn: parent

                width: 2
                height: parent.height - 10

                color: "#44444444"
            }
        }
    }

    Component.onCompleted: {
    }

    Connections {
        target: cppbridge

        function onLibraryLoaded(songsCount) {
            let artists = cppbridge.getArtists()
            for (let i = 0; i < artists.length; i++) {
                listView.model.append({
                    "name": artists[i]
                })
            }
            changeItem({"name": artists[0]})

            //console.log(cppbridge.getArtists())


            /*
            for (let i = 0; i < songsCount; i++) {
                console.log(songsCount)
                let extractedInfo = cppbridge.libraryExtractSongInfo(i)
                listView.model.append({
                    "name": extractedInfo[0],
                    "artist": extractedInfo[1],
                    "album": extractedInfo[2],
                    "year": extractedInfo[3],
                    "duration": extractedInfo[4],
                })
            }*/
        }
    }
}
