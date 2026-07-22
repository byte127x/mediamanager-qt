cmake_minimum_required(VERSION 3.16)

project(MediaManager VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)
find_package(Qt6 REQUIRED COMPONENTS QuickControls2)
find_package(Qt6 REQUIRED COMPONENTS Multimedia)
find_package(Qt6 REQUIRED COMPONENTS Core)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appMediaManager
    main.cpp
)

qt_add_qml_module(appMediaManager
    URI MediaManager
    VERSION 1.0
    QML_FILES
        Main.qml
        QML_FILES Components/CardFrame.qml
        QML_FILES Panels/SidebarPanel.qml
        QML_FILES Components/Button.qml
        QML_FILES Components/ButtonGroup.qml
        QML_FILES Panels/ControlsPanel.qml
        QML_FILES Components/Picture.qml
        QML_FILES Components/Label.qml
        SOURCES
        SOURCES
        RESOURCES
        RESOURCES resources.qrc
        RESOURCES
        RESOURCES
        SOURCES
        SOURCES
        SOURCES
        SOURCES mpris_server.hpp
        SOURCES
        SOURCES
        SOURCES cppbridge.h cppbridge.cpp
        SOURCES
        SOURCES musichandler.h musichandler.cpp
        SOURCES mprishandler.h mprishandler.cpp
        QML_FILES Pages/HomePage.qml
        QML_FILES Pages/BasePage.qml
        QML_FILES Pages/ArtistsPage.qml
        QML_FILES Components/Separator.qml
        QML_FILES Components/LabeledSeparator.qml
        QML_FILES media/library.json
        SOURCES libraryhandler.h libraryhandler.cpp
        SOURCES json.hpp
        QML_FILES Pages/SongsPage.qml
        QML_FILES
        QML_FILES
        QML_FILES Panels/QueuePanel.qml
        QML_FILES Components/ListBox.qml
        QML_FILES Components/AlbumCard.qml
        QML_FILES Components/ResponsiveAlbumFrame.qml
        QML_FILES Pages/AlbumsPage.qml
        QML_FILES Components/AlbumCard_old.qml
        QML_FILES Components/ColumnView.qml
        QML_FILES Pages/AlbumViewPage.qml
        QML_FILES Pages/YearsPage.qml


)

qt6_add_resources(Resources.qrc)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appMediaManager PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appMediaManager
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appMediaManager PRIVATE Qt6::Multimedia)
target_link_libraries(appMediaManager PRIVATE Qt6::QuickControls2)
target_link_libraries(appMediaManager
    PRIVATE Qt6::Quick
)


include_directories(/usr/include/dbus-1.0)
include_directories(/usr/include/tagparser)
#include_directories(C:\pkg_mingw\include\taglib)

include(GNUInstallDirs)
#find_package(Python REQUIRED Development)
#target_link_libraries(appMediaManager PRIVATE Python::Python)
find_package(PkgConfig REQUIRED)
pkg_check_modules(Systemd IMPORTED_TARGET GLOBAL libsystemd>=239)
find_package(sdbus-c++ REQUIRED)
target_link_libraries(appMediaManager PRIVATE sdbus-c++)
#target_link_libraries(appMediaManager PRIVATE nlohmann_json::nlohmann_json)
target_link_libraries(appMediaManager PRIVATE Qt6::Core)
target_link_libraries(appMediaManager PRIVATE Qt6::Core)

find_package(zlib)
find_package(taglib 2.0.0 REQUIRED)
target_link_libraries(appMediaManager PRIVATE TagLib::tag)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
target_link_libraries(appMediaManager PRIVATE Qt6::Widgets)

install(TARGETS appMediaManager
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
