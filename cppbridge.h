#ifndef CPPBRIDGE_H
#define CPPBRIDGE_H

#include <QObject>
#include <QtQmlIntegration>
#include <QMessageBox>

#include <libraryhandler.h>
#include <musichandler.h>


#if defined(__linux__) // dbus-specific mpris stuff
#include <mprishandler.h>
#endif

class CppBridge : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(int index READ getIndexQML WRITE setIndexQML)

public:
    qint64 getLength() const {
        auto ap = &audioPlayer;
        qint64 len = ap->getLength();
        return len;
    }

    void positionChangedSlot(int newPos) {
        qint64 songLength = getLength();
        lastKnownPos = newPos; // for mpris seeking slot

        emit lengthChanged((double)songLength);
        emit positionChanged((double)newPos);

        mprisServer.SetLength(songLength);
        mprisServer.SetPosition(newPos, isPlaying);
    }

    bool isPlaying = false;
    int queueIndex = 0;
    float volume = 0;
    int lastKnownPos = 0;

    MusicHandler audioPlayer;

    //CppBridge(QObject *parent);
public slots:
    int init() {
        #if defined(__linux__) // dbus-specific mpris stuff
        bool mprisSuccess = mprisServer.init();
        if (mprisSuccess != 0) {
            return 1;
        }
        #endif

        library.init();
        emit libraryLoaded(library.songsCount(), library.albumsCount());
        emit updateQueue(queue);


        // Handle Audio Interface (playing, pausing, seeking)
        QObject::connect(&audioPlayer, &MusicHandler::positionChanged, this, &CppBridge::positionChangedSlot);
        QObject::connect(&audioPlayer, &MusicHandler::startedPlaying, this, &CppBridge::musicStartedPlaying);
        QObject::connect(&audioPlayer, &MusicHandler::stoppedPlaying, this, &CppBridge::musicStoppedPlaying);
        QObject::connect(&audioPlayer, &MusicHandler::audioEnded, this, &CppBridge::next);

        // Handle MPRIS Input
        QObject::connect(&mprisServer, &MprisHandler::onSetPosition, this, &CppBridge::mprisSetPosition);
        QObject::connect(&mprisServer, &MprisHandler::onSeek, this, &CppBridge::mprisSeek);
        QObject::connect(&mprisServer, &MprisHandler::onPlay, this, &CppBridge::Play);
        QObject::connect(&mprisServer, &MprisHandler::onPause, this, &CppBridge::Pause);
        QObject::connect(&mprisServer, &MprisHandler::onTogglePlayPause, this, &CppBridge::togglePlayback);
        QObject::connect(&mprisServer, &MprisHandler::onStop, this, &CppBridge::Stop);
        QObject::connect(&mprisServer, &MprisHandler::onNext, this, &CppBridge::next);
        QObject::connect(&mprisServer, &MprisHandler::onPrev, this, &CppBridge::prev);
        QObject::connect(&mprisServer, &MprisHandler::onSetVolume, this, &CppBridge::mprisSetVolume);

        setVolume(1);

        reloadMediaInfo();
        return 0;
    }

    // QML Bridge specific
    void loadAlbumPage(int albumID) {
        emit openAlbumPage(albumID);
    }

    std::vector<QString> getArtists() {
        return library.getArtistsQML();
    }

    int getIndexQML() { return queueIndex; }
    void setIndexQML(const int &newIdx) {
        queueIndex = newIdx;
        ForcePlay();
    }

    std::vector<QString> libraryExtractSongInfo(int songID) {
        int albumID = library.songGetAlbumID(songID);

        QString title = QString::fromStdString(library.songGetTitle(songID));
        QString artist = QString::fromStdString(library.songGetPrimaryArtist(songID));
        QString album = QString::fromStdString(library.albumGetName(albumID));
        QString year = QString::fromStdString(library.albumGetYear(albumID));
        QString duration = QString::fromStdString(library.songGetTagDuration(songID));
        QString imgsrc = QString::fromStdString(library.albumGetCover(albumID));
        return {title, artist, album, year, duration, imgsrc};
    }

    std::vector<QString> libraryExtractAlbumInfo(int albumID) {
        QString album = QString::fromStdString(library.albumGetName(albumID));
        QString artist = QString::fromStdString(library.albumGetArtist(albumID));
        QString year = QString::fromStdString(library.albumGetYear(albumID));

        std::vector<std::string> genres = library.albumGetGenre(albumID);
        QString genre = "";
        if (genres.size() > 0) {
            genre = QString::fromStdString(genres.at(0));
        } else {
            genre = "Unknown Genre";
        }
        QString imgsrc = QString::fromStdString(library.albumGetCover(albumID));

        return {album, artist, year, genre, imgsrc};
    }

    std::vector<int> libraryGetArtistDiscography(QString artistQML) {
        std::string artist = artistQML.toStdString();
        std::vector<int> discography = library.artistGetDiscography(artist);
        return discography;
    }

    // Tracklist outputs: (65537, (1, 1, songid)), (65538, (1, 2, songid2)), (131073, (2, 1, songid3))
    QList<QList<QString>> libraryGetAlbumTracklist(int albumID) {

        std::vector<std::vector<json::value_type>> tracklistRaw = library.albumGetTracklist(albumID);
        std::list<std::pair<int, std::vector<int>>> sortTracklist = {};

        // Example Entry: {DiscNum (int), TrackNum (str), SongID (int)}

        for (int i = 0; i < tracklistRaw.size(); i++) {
            std::vector<json::value_type> trackInfo = tracklistRaw.at(i);

            int discNum = (int)trackInfo.at(0);
            int trackNum = std::stoi((std::string)trackInfo.at(1));
            int songID = (int)trackInfo.at(2);
            int sortingPreference = (discNum * 65536) + trackNum;
            // arbitrary maximum of 65,536 (2^16) songs per disc before sorting breaks down (DISC NUM ... 0000 0010 | 0000 0000 0000 0011 TRACK NUM) = disc 2 track 3
            // this is to sort by DISC NUMBER FIRST and TRACK NUMBER 2ND

            sortTracklist.push_back({sortingPreference, {discNum, trackNum, songID}});
        }

        sortTracklist.sort([](const auto& a, const auto& b) {
            return a.first < b.first;
        });

        QList<QString> discNums;
        QList<QString> trackNums;
        QList<QString> songIDs;

        for (auto data : sortTracklist) {
            std::vector<int> trackInfo = data.second;
            discNums.push_back(QString::fromStdString(std::to_string(trackInfo.at(0))));
            trackNums.push_back(QString::fromStdString(std::to_string(trackInfo.at(1))));
            songIDs.push_back(QString::fromStdString(std::to_string(trackInfo.at(2))));
        }

        return {discNums, trackNums, songIDs};
    }

    QList<QList<QString>> libraryGetArtistData(QString artistQML) {
        std::string artist = artistQML.toStdString();
        QList<QList<QString>> albumInfoMatrix;

        std::vector<int> discography = library.artistGetDiscography(artist);
        for (int i = 0; i < discography.size(); i++) {
            int currentAlbum = discography.at(i);

            QList<QString> albumInfo;
            albumInfo.append(QString::fromStdString(library.albumGetName(currentAlbum)));
            albumInfo.append(QString::fromStdString(library.albumGetArtist(currentAlbum)));
            albumInfo.append(QString::fromStdString(library.albumGetCover(currentAlbum)));
            albumInfoMatrix.append(albumInfo);
        }

        return albumInfoMatrix;
    }

    // Playback
    void musicStartedPlaying() { emit startPlaying(); isPlaying = true; }
    void musicStoppedPlaying() { emit stopPlaying(); isPlaying = false; }

    void playSongFromAllSongs(int songID) {
        queue.clear();
        queue.reserve(library.songsCount() - 1);
        for (int i = 0; i < library.songsCount(); i++) {
            queue.push_back(i);
        }
        queueIndex = songID;
        emit updateQueue(queue);

        ForcePlay();
    }

    void setQueue(QList<int> newQueue) {
        queue.clear();

        for (int i = 0; i < newQueue.length(); i++) {
            queue.push_back(newQueue.at(i));
        }
        emit updateQueue(queue);
    }

    void Play() {
        qDebug() << "Playing";
        mprisServer.Play();
        audioPlayer.Play();
    };

    void Pause() {
        qDebug() << "Pausing";
        mprisServer.Pause();
        audioPlayer.Pause();
    };

    void Stop() {
        qDebug() << "Stopping";

        mprisServer.Stop();
    };

    void ForcePlay() {
        Pause();
        setPosition(0);
        reloadMediaInfo();
        Play();
    }

    void togglePlayback() {
        if (isPlaying) {
            Pause();
        } else {
            Play();
        }
    };

    void prev() {
        queueIndex--;
        if (queueIndex <= -1) {
            queueIndex = 0;
            return;
        }

        ForcePlay();
    }

    void next() {
        queueIndex++;
        if (queueIndex >= queue.size()) {
            queueIndex = queue.size() - 1;
            return;
        }

        ForcePlay();
    }

    void setIndex(int newIdx) {
        queueIndex = newIdx;
        ForcePlay();
    }

    // Media Info
    void reloadMediaInfo() {
        int songID = getCurrentSongID();

        std::string title = library.songGetTitle(songID);
        std::string artist = library.songGetPrimaryArtist(songID);
        std::string source = library.songGetSource(songID);

        int albumID = library.songGetAlbumID(songID);
        std::string album = library.albumGetName(albumID);
        std::string coverPath = library.albumGetCover(albumID);

        emit displayMediaInfo(
            QString::fromStdString(title),
            QString::fromStdString(artist),
            QString::fromStdString(album),
            QString::fromStdString(coverPath),
            songID
        );
        mprisServer.SetMetadata(title, artist, album, coverPath);

        audioPlayer.changeSource(QString::fromStdString(source));
    }

    void setPosition(const double &a) {
        audioPlayer.changePosition((qint64)a);
    };

    void setVolume(const float newVol) {
        volume = newVol;
        audioPlayer.changeVolume(volume);
        mprisServer.SetVolume(volume);
    }

    QString lengthToTime(const double &num) {
        return QString::fromStdString(library.lengthToTime(num));
    }

signals:
    void lengthChanged(double len);
    void positionChanged(double pos);
    void displayMediaInfo(QString title, QString artist, QString album, QString coverPath, int songID);

    void startPlaying();
    void stopPlaying();

    void libraryLoaded(int songsLength, int albumsCount);
    void updateQueue(std::vector<int> queueToDisplay);

    void openAlbumPage(int albumID);

private:
    MprisHandler mprisServer;
    LibraryHandler library;

    std::vector<int> queue = {};

    void mprisSetPosition(const qint64 &a) {
        setPosition(a / 1000);
    }

    void mprisSeek(const qint64 &a) {
        setPosition(lastKnownPos + (a / 1000));
    }

    void mprisSetVolume(const float &newVol) {
        setVolume(newVol);
    }

    int getCurrentSongID() {
        int songID;
        if (queue.size() > queueIndex) {
            songID = queue.at(queueIndex);
        } else {
            songID = -1;
        }
        return songID;
    }
    // = mpris::Server::make("mediamanager");
    //mpris::Server &server;// = *opt;

};

#endif // CPPBRIDGE_H
