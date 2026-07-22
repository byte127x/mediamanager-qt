#ifndef MUSICHANDLER_H
#define MUSICHANDLER_H

#include <QObject>
#include <QtMultimedia>
#include <iostream>

class MusicHandler : public QObject
{
    Q_OBJECT

public:
    QAudioOutput* audioOutput = new QAudioOutput;
    QMediaDevices *q = new QMediaDevices;

    MusicHandler() {

        player->setAudioOutput(audioOutput);
        QObject::connect(player, &QMediaPlayer::positionChanged, this, &MusicHandler::positionChangedSlot);
        QObject::connect(player, &QMediaPlayer::playbackStateChanged, this, &MusicHandler::playbackStateChangedSlot);
        QObject::connect(player, &QMediaPlayer::mediaStatusChanged, this, &MusicHandler::mediaStatusChangedSlot);

        //QObject::connect(player, &QMediaDevices::audioOutputsChanged, this, &MusicHandler::audioOutputChangedSlot);

        player->setSource(QUrl::fromLocalFile("media/error.mp3"));
        audioOutput->setVolume(1);

        QObject::connect(q, &QMediaDevices::audioOutputsChanged, this, &MusicHandler::slotAgain);
        //player->play();
    };

    ~MusicHandler() {
        delete player;
        delete audioOutput;
    }

    int playlistIndex = 0;
    int64_t position = 0;
    bool playing = false;

    qint64 getLength() const {
        return player->duration();
    }

    void changePosition(qint64 newPos) {
        player->setPosition(newPos);
    }

    void changeVolume(double newVol) {
        audioOutput->setVolume(newVol);
    }

    void Play() {
        player->setPosition(player->position() + 1); // hack to make sure the audio doesnt glitch back on start
        player->play();
        qDebug() << audioOutput->volume();
    }
    void Pause() {
        player->pause();
    }

    void changeSource(QString newSource) {
        player->setSource(QUrl::fromLocalFile(newSource));
    }

public slots:
    void positionChangedSlot(int64_t newValue) {
        position = newValue;
        emit positionChanged(newValue);
    };

    void playbackStateChangedSlot(QMediaPlayer::PlaybackState state) {
        if (state == QMediaPlayer::PlayingState) {
            emit startedPlaying();
        } else {
            emit stoppedPlaying();
        }
    }

    void mediaStatusChangedSlot(QMediaPlayer::MediaStatus status) {
        if (player->mediaStatus() == QMediaPlayer::EndOfMedia) {
            emit audioEnded();
        }
    }

    void audioOutputChangedSlot() {
        qDebug() << "hi";
    }

    void slotAgain() {
        // change to new default audio output
        audioOutput->setDevice(q->defaultAudioOutput());
    }

signals:
    void positionChanged(int64_t newValue);

    void startedPlaying();
    void stoppedPlaying();
    void audioEnded();

private:
    QMediaPlayer* player = new QMediaPlayer;
};

#endif // MUSICHANDLER_H
