/*extern "C"
{
#include <Python.h>
}*/

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>

#include <cppbridge.h>

/*
void mprisHandler() {
    sdbus::ServiceName serviceName{"org.mpris.MediaPlayer2.mediamanager"};
    auto connection = sdbus::createBusConnection(serviceName);

    sdbus::ObjectPath objectPath{"/org/mpris/MediaPlayer2"}; // mpris root functions
    auto mplayer2_obj = sdbus::createObject(*connection, std::move(objectPath));

    auto MprisQuit = [&mplayer2_obj]() {
        qDebug() << "Hey gng!!!";
        return;
    };

    mplayer2_obj->addVTable(
        sdbus::registerMethod("Quit").implementedAs(std::move(MprisQuit))
        );

    connection->enterEventLoop();
}
*/

void mediaPositionChanged(qint64 position) {
    qDebug() << position;
}

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QQuickStyle::setStyle("FluentWinUI3");

    #if defined(__linux__) // Or #if __linux__
        qDebug() << "Hello, GNU/Linux!" << '\n';
    #elif _WIN32
        qDebug() << "Hello, Windows!" << '\n';
    #else
        qDebug() << "Hello, Other!" << '\n';
    #endif

    // Music server


    // Music player
    /*QMediaPlayer* player = new QMediaPlayer;
    auto audioOutput = new QAudioOutput;
    QObject* o = new QObject;

    player->setAudioOutput(audioOutput);
    QObject::connect(player, &QMediaPlayer::positionChanged, o, positionChanged);
    player->setSource(QUrl::fromLocalFile("/home/emily/Video Music/The Hybrid Cafe OST (Ninty) - Collect and Serve - CC BY-NC-SA 4.0.mp3"));
    audioOutput->setVolume(50);
    player->play();*/

    // Load QML App
    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    CppBridge bridge;
    //engine.setInitialProperties({{"cppbridge", &bridge}});
    engine.setInitialProperties({
        {"cppbridge", QVariant::fromValue(&bridge)}
    });
    //qmlRegisterType<CppBridge>("org.mediamanager.bridge", 1, 0, "CppBridge");

    engine.loadFromModule("MediaManager", "Main");

    return app.exec();
}
