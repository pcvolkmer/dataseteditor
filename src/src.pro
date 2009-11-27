SOURCES += main.cpp \
 dataset.cpp \
 datatable.cpp \
 xmlreader.cpp \
 ui/mainwindow.cpp
TEMPLATE = app
CONFIG += warn_on \
	  thread \
          qt
TARGET = dataseteditor
DESTDIR = ../bin
HEADERS += dataset.h \
datatable.h \
 xmlreader.h \
 ui/mainwindow.h
QT += xml

FORMS += ui/mainWindow.ui

RESOURCES += ressources/ressources.qrc

TRANSLATIONS += ressources/i18n/locales/de_DE.ts

