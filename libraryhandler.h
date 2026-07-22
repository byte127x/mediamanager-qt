#ifndef LIBRARYHANDLER_H
#define LIBRARYHANDLER_H

#include <QObject>
#include <QDebug>
#include <fstream>
#include <json.hpp>
#include <sys/stat.h>

/*
#include <tagparser/abstractattachment.h>
#include <tagparser/diagnostics.h>
#include <tagparser/mediafileinfo.h>
#include <tagparser/progressfeedback.h>
#include <tagparser/tag.h>
#include <tagparser/tagvalue.h>
*/

#include <taglib/taglib.h>
#include <taglib/fileref.h>
#include <taglib/infotag.h>
#include <taglib/tpropertymap.h>

#include "fileref.h"
#include "apefile.h"
#include "apetag.h"
#include "asffile.h"
#include "attachedpictureframe.h"
#include "commentsframe.h"
#include "flacfile.h"
#include "id3v1genres.h"
#include "id3v2tag.h"
#include "mpcfile.h"
#include "mpegfile.h"
#include "mp4file.h"
#include "tag.h"
#include "taglib.h"
#include "textidentificationframe.h"
#include "tstring.h"
#include "vorbisfile.h"

using json = nlohmann::json;

class LibraryHandler : QObject
{
    Q_OBJECT
public:
    LibraryHandler() {}
        //data = json::parse(file);

    void init() {
        std::srand(std::time({}));
        int times = 0;
        bool continueLoop = true;
        while (continueLoop) {
            std::ifstream file("media/library.json");
            try {
                data = json::parse(file);
                continueLoop = false;
            } catch (...) {
                //qDebug() << (std::string)std::filesystem::current_path();

                bool success = std::filesystem::create_directory("media/");

                Flush();
            }
            file.close();

            times++;
            if (times > 4) {
                qDebug() << "App cannot create library file ... imported files into the library will not be saved between sessions";
                continueLoop = false;
            }
        }

        artists = data["artists"];
        albums = data["albums"];
        songs = data["songs"];
        playlists = data["playlists"];

        //importSongToLibrary("/home/emily/Music/Green Day/2004 - American Idiot/07 Give Me Novacaine.m4a");     // missing album artist
        //importFileToLibrary("/home/emily/Documents/MediaManager/build/Desktop-Debug/media/error.mp3");
        //importSongToLibrary("/home/emily/Music/Soundtrack/2025 - KPOP DEMON HUNTERS/02 - How It’s Done.m4a");  // differing artist and album artist
        //importSongToLibrary("/home/emily/Music/SpecialThanks/2024 - PUNK RECORDS/02 New future.m4a");          // year includes date and timecode
        //importSongToLibrary("/home/emily/Music/The Beatles/1968 - The Beatles/06 - Helter Skelter.m4a");       // disc 2 out of 2
        //importSongToLibrary("/home/emily/Music/The Beatles/1968 - The Beatles/03 - Glass Onion.m4a");          // disc 1 out of 1

        //importFolder("/home/emily/Music/");

    };

    int Flush() {
        std::string out;

        if (data == NULL) {
            out = data.dump();
        } else {
            //out = "{\"artists\": {}, \"albums\": [], \"songs\": [], \"playlists\": []}";
            json templ;
            templ["songs"] = songs;
            templ["albums"] = albums;
            templ["artists"] = artists;
            templ["playlists"] = playlists;
            out = templ.dump();
        }

        try {
            std::ofstream outfile("media/library.json");
            outfile << out << std::endl;
            outfile.close();
        } catch(...) {
            return 1;
        }

        return 0;
    }

    std::vector<std::string> walkPath(std::string path) {
        std::vector<std::string> out = {};
        struct stat sb;

        for (const auto& entry : std::filesystem::directory_iterator(path)) {
            std::filesystem::path outfilename = entry.path();
            std::string outfilename_str = outfilename.string();
            const char* path = outfilename_str.c_str();

            // Testing whether the path points to a
            // non-directory or not If it does, displays path
            if (stat(path, &sb) == 0 && !(sb.st_mode & S_IFDIR))
                out.push_back(path);
            else {
                std::vector<std::string> children = walkPath(path);
                for (int i = 0; i < children.size(); i++) {
                    out.push_back(children.at(i));
                }
            }
        }

        return out;
    }

    void importFolder(std::string path) {
        std::vector<std::string> allFiles = walkPath(path);
        qDebug() << "Importing folder ...";
        for (int i = 0; i < allFiles.size(); i++) {
            qDebug() << allFiles.at(i);
            importSongToLibrary(allFiles.at(i));
        }
        Flush();
    }

    std::string splitString(std::string source, std::string delimeter) {
        return source.substr(0, source.find(delimeter));
    }


    std::vector<json::value_type> getSongInfo(int songID) {
        if (songID < songs.size()) {
            return songs[songID];
        } else {
            return {"Song Not Found", -1, {"Default Artist"}, "media/error.mp3", "0:00", "An error occured."};
        }
    }

    std::vector<json::value_type> getAlbumInfo(int albumID) {
        if (albumID < albums.size()) {
            return albums[albumID];
        } else {
            return {"Default Album", "Default Artist", {-1,}, {"N/A"}, ""};
        }
    }

    std::vector<json::value_type> getArtistInfo(std::string artistName) {
        try {
            return artists[artistName];
        } catch (...) {
            qDebug() << "Cannot get artist info on: " << artistName;
            return {{-1,}, "Nobody knows of this artist."};
        }

        /*

        if (albumID < albums.size()) {
            return ;
        } else {
            return {{-1,}, "Nobody knows of this artist."};
        }*/
    }

    // Get Data from "songs":
    int songsCount() {
        return songs.size();
    }

    std::string songGetTitle(int songID) {
        std::vector<json::value_type> songInfo = getSongInfo(songID);
        return songInfo.at(0);
    }

    std::string songGetPrimaryArtist(int songID) {
        std::vector<json::value_type> songInfo = getSongInfo(songID);
        std::vector<std::string> songArtists = songInfo.at(2);
        std::string primaryArtist;
        try {
            primaryArtist = songArtists.at(0);
        } catch (std::out_of_range) {
            primaryArtist = "Unknown Artist";
        }

        return primaryArtist;
    }

    std::string songGetTagDuration(int songID) {
        std::vector<json::value_type> songInfo = getSongInfo(songID);
        std::string duration;
        try {
            duration = songInfo.at(4);
        } catch (std::out_of_range) {
            duration = "0:00";
        }

        return duration;
    }

    std::string songGetSource(int songID) {
        std::vector<json::value_type> songInfo = getSongInfo(songID);
        return songInfo.at(3);
    }

    std::string songGetAlbumArtist(int songID) {
        return albumGetArtist(songGetAlbumID(songID));
    }

    int songGetAlbumID(int songID) {
        std::vector<json::value_type> songInfo = getSongInfo(songID);
        int albumID = songInfo.at(1);
        return albumID;
    }

    // Get Data from "albums":
    int albumsCount() {
        return albums.size();
    }

    std::string albumGetArtist(int albumID) {
        std::vector<json::value_type> albumInfo = getAlbumInfo(albumID);
        return albumInfo.at(1);
    }

    std::string albumGetName(int albumID) {
        std::vector<json::value_type> albumInfo = getAlbumInfo(albumID);
        return albumInfo.at(0);
    }

    std::string albumGetCover(int albumID) {
        std::vector<json::value_type> albumInfo = getAlbumInfo(albumID);
        try {
            std::string path = (std::string)albumInfo.at(5);
            //qDebug() << path;
            if (path == "") { return defaultCoverPath; }
            return "file://" + std::filesystem::canonical(path).string();
        } catch (std::out_of_range) {
            return defaultCoverPath;
        }
    }

    std::string albumGetYear(int albumID) {
        std::vector<json::value_type> albumInfo = getAlbumInfo(albumID);
        try {
            return (std::string)albumInfo.at(4);
        } catch (std::out_of_range) {
            return "";
        }
    }

    std::vector<std::string> albumGetGenre(int albumID) {
        std::vector<json::value_type> albumInfo = getAlbumInfo(albumID);
        try {
            return albumInfo.at(3);
        } catch (std::out_of_range) {
            return {};
        }
    }

    std::vector<std::vector<json::value_type>> albumGetTracklist(int albumID) {
        std::vector<json::value_type> albumInfo = getAlbumInfo(albumID);
        try {
            return albumInfo.at(2);
        } catch (std::out_of_range) {
            return {};
        }
    }

    // Get Data from "artists"
    std::vector<QString> getArtistsQML() {
        std::vector<QString> out;
        /*
        for (int i = 0; i < artists.size(); i++) {
            out.push_back(QString::fromStdString(artists.at(i)));
            artists.
        }*/


        for(std::map<json::value_type, json::value_type>::const_iterator it = artists.begin(); it != artists.end(); it++)
        {
            std::string key = it->first;
            QString keyQML = QString::fromStdString(key);
            out.push_back(keyQML);
            //Do something
        }

        return out;
    }

    std::vector<int> artistGetDiscography(std::string artist) {
        std::vector<json::value_type> artistInfo = getArtistInfo(artist);

        try {
            return (std::vector<int>)artistInfo.at(0);
        } catch (std::out_of_range) {
            return {};
        }
    }

    std::string lengthToTime(double num) {
        int secs = ((int)num) / 1000; // convert milliseconds to seconds

        std::string mins = std::to_string((int) std::floor(secs / 60)); // gets minutes by diving seconds by 60 and getting the floor (59 seconds = 0 minutes, 61 seconds = 1 minute)

        int secsNoPadding = secs % 60;
        std::string secsStr;
        if (secsNoPadding > 9) {
            secsStr = std::to_string(secsNoPadding);
        } else {
            secsStr = "0" + std::to_string(secsNoPadding);
        }

        return mins + ":" + secsStr;
    }

public slots:
    // none
signals:
    // none
private:
    json data;
    std::map<json::value_type, json::value_type> artists;
    std::vector<json::value_type> songs;
    std::vector<json::value_type> albums;
    std::vector<json::value_type> playlists;

    std::string defaultCoverPath = "qrc:/ImgAssets/album.svg";
    std::string supportedExtentions[7] = {".mp3", ".wav", ".flac", ".m4a", ".ogg", ".wma", ".aiff"};

    void importSongToLibrary(std::string path) {
        std::filesystem::path p = path;
        std::string extension = p.extension();

        bool extensionSupported = false;
        for (int i = 0; i < 7; i++) {
            std::string ext = supportedExtentions[i];
            if (extension == ext) {extensionSupported = true;}
        }

        if (!extensionSupported) {return;}


        // NEWER TAGLIB CODE
        const char *cPath = path.c_str();
        TagLib::FileRef f(cPath);
        TagLib::Tag * tag = f.tag();
        TagLib::AudioProperties * audioProp = f.audioProperties();
        TagLib::PropertyMap prop = f.tag()->properties();

        std::string title = tag->title().to8Bit(true);
        std::string album = tag->album().to8Bit(true);
        std::string artist = tag->artist().to8Bit(true);
        std::string albumartist = prop["ALBUMARTIST"].toString().to8Bit(true);
        std::string tracknum = std::to_string(tag->track());
        std::string discnum = prop["DISCNUMBER"].toString().to8Bit(true);
        std::string genre = tag->genre().to8Bit(true);
        std::string lyrics = "";
        std::string duration = lengthToTime(audioProp->lengthInMilliseconds());
        std::string year = std::to_string(tag->year());



        /*
        qDebug() << title;
        qDebug() << album;
        qDebug() << artist;
        qDebug() << albumartist;
        qDebug() << discnum;
        qDebug() << tracknum;
        qDebug() << genre;
        qDebug() << duration;
        qDebug() << year;
        qDebug() << "..................";
        */

        // Parse tags into JSON format
        if (title == "") { title = path; }
        if (tracknum == "") { tracknum = "0"; }
        if (discnum == "") { discnum = "1"; }
        discnum = splitString(discnum, "/");     // sometimes disc numbers are represented as DISC/ALL DISCS (1/1)
        genre = splitString(genre, ";");

        int discnumExport = std::stoi(discnum);

        if ((albumartist == "") && (artist == "")) { albumartist = artist = "Unknown Artist"; }
        else if (albumartist == "") { albumartist = artist; }
        else if (artist == "") { artist = albumartist; }

        if (album == "") { album = "Unknown Album"; }

        // Converts tag information into library-suitable data
        int songID = songs.size();
        int albumID = -1;
        std::vector<json::value_type> albumInfo;
        bool foundAlbumInfo = false;

        for (int idx = 0; idx < albums.size(); idx++) { // checks if the album already exists
            std::vector<json::value_type> checkedAlbumInfo = albums[idx];
            std::string checkedAlbumName = checkedAlbumInfo.at(0);
            std::string checkedAlbumArtist = checkedAlbumInfo.at(1);

            if ((checkedAlbumName == album) && (checkedAlbumArtist == albumartist)) {
                albumInfo = checkedAlbumInfo;
                albumID = idx;
                foundAlbumInfo = true;
            }
        }

        std::vector<json::value_type> artistInfo;
        try { // adds artist if missing (automatically adds new album)
            artistInfo = artists[albumartist];
        } catch (json::exception) {
            artistInfo.push_back(std::vector<json::value_type>());
            artistInfo.push_back("insert bio here");
        }

        if (!foundAlbumInfo) { // adds album if missing
            albumID = albums.size();
            albumInfo.push_back(album);
            albumInfo.push_back(albumartist);
            albumInfo.push_back(std::vector<json::value_type>());
            albumInfo.push_back(std::vector<json::value_type>{ genre });
            albumInfo.push_back(year);

            std::vector<json::value_type> newDiscog = artistInfo.at(0);
            newDiscog.push_back(albumID);
            artistInfo[0] = newDiscog;

            // extracts album art if available
            std::string artPath = ExtractAlbumArt(f);
            albumInfo.push_back(artPath);

            albums.push_back(albumInfo);
        }

        // Add song to album
        std::vector<json::value_type> trackList = albumInfo.at(2);
        std::vector<json::value_type> numberPlusID;
        numberPlusID.push_back(discnumExport); // disc number as an integer
        numberPlusID.push_back(tracknum);
        numberPlusID.push_back(songID);

        trackList.push_back(numberPlusID);
        albumInfo[2] = trackList;
        albums[albumID] = albumInfo;

        // Create song info
        std::vector<json::value_type> songInfo;
        songInfo.push_back(title);
        songInfo.push_back(albumID);
        songInfo.push_back(std::vector<json::value_type>{ artist });
        songInfo.push_back(path);
        songInfo.push_back(duration);
        songInfo.push_back(lyrics);

        // Push song/artist/album info into library
        artists[albumartist] = artistInfo;
        songs.push_back(songInfo);

        //Flush();

        //qDebug() << title << " || " << album << " || " << artist << "(" << albumartist << ")  || " << tracknum << "||" << genre << "||" << year;
    }

    // heavily taken from https://github.com/rainmeter/rainmeter/blob/master/Library/NowPlaying/Cover.cpp
    std::string ExtractAlbumArt(TagLib::FileRef f) {
        qDebug() << "EXTRACTING -----";
        qDebug() << f.file()->name() ;
        qDebug() << "--------";
        std::string path = "";
        if (TagLib::MPEG::File* file = dynamic_cast<TagLib::MPEG::File*>(f.file()))
        {
            if (file->ID3v2Tag())
            {
                path = ExtractAlbumArt_ID3(file->ID3v2Tag());
            }
            if ((path == "") && file->APETag())
            {
                path = ExtractAlbumArt_APE(file->APETag());
            }
        }
        else if (TagLib::FLAC::File* file = dynamic_cast<TagLib::FLAC::File*>(f.file()))
        {
            path = ExtractAlbumArt_FLAC(file);

            if ((path == "") && file->ID3v2Tag())
            {
                path = ExtractAlbumArt_ID3(file->ID3v2Tag());
            }
        }
        else if (TagLib::MP4::File* file = dynamic_cast<TagLib::MP4::File*>(f.file()))
        {
            path = ExtractAlbumArt_MP4(file);
        }
        else if (TagLib::ASF::File* file = dynamic_cast<TagLib::ASF::File*>(f.file()))
        {
            path = ExtractAlbumArt_ASF(file);
        }
        else if (TagLib::APE::File* file = dynamic_cast<TagLib::APE::File*>(f.file()))
        {
            if (file->APETag())
            {
                path = ExtractAlbumArt_APE(file->APETag());
            }
        }
        else if (TagLib::MPC::File* file = dynamic_cast<TagLib::MPC::File*>(f.file()))
        {
            if (file->APETag())
            {
                path = ExtractAlbumArt_APE(file->APETag());
            }
        }

        return path;
    }

    std::string ExtractAlbumArt_APE(TagLib::APE::Tag* tag) {
        qDebug() << "APE is unimplemented";
        return "";
    }
    std::string ExtractAlbumArt_ID3(TagLib::ID3v2::Tag* tag) {
        const TagLib::ID3v2::FrameList& frameList = tag->frameList("APIC");
        if (!frameList.isEmpty())
        {
            // Just grab the first image.
            const auto* frame = (TagLib::ID3v2::AttachedPictureFrame*)frameList.front();
            return WriteCover(frame->picture());
        }

        return "";
    }
    std::string ExtractAlbumArt_FLAC(TagLib::FLAC::File* file) {
        const TagLib::List<TagLib::FLAC::Picture*>& picList = file->pictureList();
        if (!picList.isEmpty())
        {
            // Just grab the first image.
            const TagLib::FLAC::Picture* pic = picList[0];
            return WriteCover(pic->data());
        }

        return "";
    }
    std::string ExtractAlbumArt_MP4(TagLib::MP4::File* file) {
        TagLib::MP4::Tag* tag = file->tag();

        const TagLib::Map<TagLib::String, TagLib::MP4::Item>& itemListMap = tag->itemMap();
        if (itemListMap.contains("covr"))
        {
            const TagLib::MP4::CoverArtList& coverArtList = itemListMap["covr"].toCoverArtList();
            if (!coverArtList.isEmpty())
            {
                const TagLib::MP4::CoverArt* pic = &(coverArtList.front());
                return WriteCover(pic->data());
            }
        }

        return "";
    }
    std::string ExtractAlbumArt_ASF(TagLib::ASF::File* tag) {
        qDebug() << "ASF/WMA is unimplemented";
        return "";
    }

    std::string WriteCover(const TagLib::ByteVector& data) {
        // random cover name
        int random_value = std::rand();
        int random_value_2 = std::rand();
        long newvalue = random_value * random_value_2;
        std::string filename = "media/covers/" + std::to_string(newvalue);

        struct stat sb;
        if (stat("media/covers", &sb) != 0) {
            qDebug() << "creating covers folder";
            bool success = std::filesystem::create_directory("media/covers/");
        }

        FILE *fptr = std::fopen(filename.c_str(), "wb");

        bool written = std::fwrite(data.data(), 1, data.size(), fptr) == data.size();
        std::fclose(fptr);

        if (!written) {
            return "";
        } else {
            return filename;
        }
    }

};

#endif // LIBRARYHANDLER_H
