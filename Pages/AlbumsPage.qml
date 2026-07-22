import QtQuick
import "../Components"

CardFrame {
    ResponsiveAlbumFrame {
        id: albumFrame
        anchors.fill: parent
        anchors.margins: 15
        //radius: 5
        //albumData: [
        //]
        albumData: ListModel {}
    }

    Connections {
        target: cppbridge

        function onLibraryLoaded(songsCount, albumsCount) {
            let info = []
            for (let i = 0; i < albumsCount; i++) {
                let extractedInfo = cppbridge.libraryExtractAlbumInfo(i)
                albumFrame.albumData.append({
                    "id": i,
                    "name": extractedInfo[0],
                    "artist": extractedInfo[1],
                    "img": extractedInfo[4]
                })
                /*
                listView.model.append({
                    "name": extractedInfo[0],
                    "artist": extractedInfo[1],
                    "album": extractedInfo[2],
                    "year": extractedInfo[3],
                    "duration": extractedInfo[4],
                })*/
                info.push(extractedInfo)
            }
            console.log("Library Loaded Albums Page")
            console.log(albumFrame.model)
            //albumFrame.albumData = info
        }
    }
}
