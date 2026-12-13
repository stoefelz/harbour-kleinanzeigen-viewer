TARGET = harbour-kleinanzeigen-viewer

CONFIG += sailfishapp
QT += dbus network
PKGCONFIG += qt5embedwidget

SOURCES += \
    src/dbusadaptor.cpp \
    src/harbour-kleinanzeigen-viewer.cpp

HEADERS += \
    src/dbusadaptor.h

# Alle QML-Dateien und Skripte
DISTFILES += \
    harbour-kleinanzeigen-viewer.desktop \
    qml/harbour-kleinanzeigen-viewer.qml \
    qml/pages/*.qml \
    qml/pages/*.js \
    qml/pages/*.py \
    qml/components/*.qml \
    qml/cover/*.qml \
    qml/pages/favourites/*.qml \
    qml/pages/filter/*.qml \
    qml/pages/startpage/*.qml \
    icons/*.png \
    icons/*.svg \
    rpm/harbour-kleinanzeigen-viewer.changes.in \
    rpm/harbour-kleinanzeigen-viewer.changes.run.in \
    rpm/harbour-kleinanzeigen-viewer.spec \
    rpm/harbour-kleinanzeigen-viewer.yaml \
    translations/*.ts

# Icons für Sailfish OS automatisch installieren
SAILFISHAPP_ICONS = 86x86 108x108 128x128 172x172

# Übersetzungen
CONFIG += sailfishapp_i18n
TRANSLATIONS += translations/harbour-kleinanzeigen-viewer-de.ts

# --- MANUELLE INSTALLS ---

python_libs.path = /usr/share/$$TARGET/python-libs
python_libs.files = \
    $$PWD/python-libs/beautifulsoup/bs4 \
    $$PWD/python-libs/soupsieve/soupsieve \
    $$PWD/python-libs/typing_extensions/src/typing_extensions.py

python_parser.path = $${python_libs.path}/kleinanzeigen_parser
python_parser.files = \
    $$PWD/python-libs/kleinanzeigen_parser/*.py \
    $$PWD/python-libs/kleinanzeigen_parser/LICENSE

INSTALLS += python_libs python_parser
