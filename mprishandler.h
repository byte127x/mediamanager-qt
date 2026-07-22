#ifndef MPRISHANDLER_H
#define MPRISHANDLER_H

#include <mpris_server.hpp>
#include <QObject>
#include <QDebug>
#include <QCoreApplication>

class MprisHandler : public QObject
{
    Q_OBJECT

public:
    MprisHandler() {
    };

    int init() {
        mprisServerPtr = mpris::Server::make("mediamanager");
        if (!mprisServerPtr) {
            fprintf(stderr, "Can't connect to MPRIS: another application is open\n");
            return 1;
            //QCoreApplication::exit(1);
        }

        mpris::Server &server = *mprisServerPtr;

        server.set_identity("MediaManager (MPRIS Interface)");
        server.set_supported_uri_schemes({ "file" });
        server.set_supported_mime_types({ "application/octet-stream", "text/plain" });

        server.set_maximum_rate(1.0);
        server.set_minimum_rate(1.0);
        SetLength(1);

        server.on_quit([&] { std::exit(0); });
        server.on_next([&] { emit onNext(); });
        server.on_previous([&] { emit onPrev(); });
        server.on_pause([&] { emit onPause(); });
        server.on_play_pause([&] {
            /*if (audioPlayer.playing) { emit onPlay(); }
            else {  }

            audioPlayer.playing = !audioPlayer.playing;
            server.set_playback_status(audioPlayer.playing ? mpris::PlaybackStatus::Playing
                                                           : mpris::PlaybackStatus::Paused);*/
            //qDebug() << "play AND pause";
            //printf("Cannot Play/Pause toggle at this moment ...\n");
            emit onTogglePlayPause();
        });
        server.on_stop([&] { emit onStop(); });
        server.on_play([&] { emit onPlay(); });
        server.on_seek(        [&] (int64_t p) { emit onSeek(p); });
        server.on_set_position([&] (int64_t p) { emit onSetPosition(p); });
        server.on_open_uri([&] (std::string_view uri) { printf("Cannot open URIs at this moment ...\n"); });

        server.on_loop_status_changed([&] (mpris::LoopStatus status) { });
        server.on_rate_changed([&] (double rate) { });
        server.on_shuffle_changed([&] (bool shuffle) { });
        server.on_volume_changed([&] (double vol) { emit onSetVolume(vol); });

        server.start_loop_async();

        qDebug() << "innited mpris ok.";
        return 0;
    };

    void Pause() {
        mpris::Server &server = *mprisServerPtr;
        server.set_playback_status(mpris::PlaybackStatus::Paused);
    }

    void Play() {
        mpris::Server &server = *mprisServerPtr;
        server.set_playback_status(mpris::PlaybackStatus::Playing);
    }

    void Stop() {
        mpris::Server &server = *mprisServerPtr;
        server.set_playback_status(mpris::PlaybackStatus::Stopped);
    }

    void SetVolume(float volume) {
        mpris::Server &server = *mprisServerPtr;
        server.set_volume(volume);
    }

    // *1000 converts milliseconds (qt multimedia) to microseconds (mpris)
    void SetPosition(int64_t pos, bool isPlaying) {
        mpris::Server &server = *mprisServerPtr;
        //qDebug() << pos;

        // a hacky hack to make sure the KDE Media Player recognizes that the position is set immideately
        //Pause(); Play();
        //if (!isPlaying) { Pause(); }

        server.set_position(pos * 1000);
    }

    void SetLength(qint64 len) {
        length = (long)len * 1000;
        UpdateMetadata();
    }

    void SetMetadata(std::string title_n, std::string artist_n, std::string album_n, std::string arturl_n) {
        title = title_n;
        artist = artist_n;
        album = album_n;
        arturl = arturl_n;
        UpdateMetadata();
    }

signals:
    void onNext(); // audioPlayer.playlistIndex++;
    void onPrev(); // audioPlayer.playlistIndex--;
    void onPause(); // audioPlayer.playing = false;
    void onStop(); // audioPlayer.playing = false;
    void onPlay(); // audioPlayer.playing = true;

    void onTogglePlayPause();

    void onSeek(int64_t p); // m_position += p;
    void onSetPosition(int64_t p); // m_position  = p;
    void onSetVolume(double v);

private:
    std::unique_ptr<mpris::Server> mprisServerPtr;

    std::string artist = "Default Artist";
    std::string album = "Default Album";
    std::string title = "Default Song";
    std::string arturl = "";
    long length = 1;

    void UpdateMetadata() {
        mpris::Server &server = *mprisServerPtr;
        server.set_metadata({
            { mpris::Field::TrackId, sdbus::Variant("/1"            ) },
            { mpris::Field::Length,  sdbus::Variant(length) },
            { mpris::Field::Album,   sdbus::Variant(album) },
            { mpris::Field::Title,   sdbus::Variant(title) },
            { mpris::Field::Artist,  sdbus::Variant(artist) },
            { mpris::Field::ArtUrl,  sdbus::Variant(arturl) }
        } );
    }
};

#endif // MPRISHANDLER_H
