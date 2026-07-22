import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import "../Components"

CardFrame {
    id: base
    property var yearsAndAlbums: ({})

    function changeItem(item) {
        let year = item["name"]
        if (year === "Unknown Year") {year = ""}

        let yearAlbums = base.yearsAndAlbums[year]
        albumViewer.albumData.clear()

        for (let i = 0; i < yearAlbums.length; i++) {
            let albumID = yearAlbums[i]
            let albumData = cppbridge.libraryExtractAlbumInfo(albumID)

            albumViewer.albumData.append({
                "id": albumID,
                "name": albumData[0],
                "artist": albumData[1]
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

    Connections {
        target: cppbridge

        function onLibraryLoaded(songsCount, albumsCount) {
            let yearsAndAlbums = {}
            let possibleYears = []

            for (let albumID = 0; albumID < albumsCount; albumID++) {
                let albumInfo = cppbridge.libraryExtractAlbumInfo(albumID)
                let year = albumInfo[2]

                if (yearsAndAlbums[year] === undefined) {
                    yearsAndAlbums[year] = []
                    possibleYears.push(year)
                }
                yearsAndAlbums[year].push(albumID)
            }

            possibleYears.sort()
            for (let i = 0; i < possibleYears.length; i++) {
                let year = possibleYears[i]
                listView.model.append({
                    "name": (year === "") ? "Unknown Year" : year
                })
            }

            base.yearsAndAlbums = yearsAndAlbums
        }
    }
}
