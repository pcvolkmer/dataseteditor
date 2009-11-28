SOURCES += main.cpp \
 dataset.cpp \
 datatable.cpp \
 xmlreader.cpp \
 ui/mainwindow.cpp \
 ui/newelementdialog.cpp \
 ui/infodialog.cpp
TEMPLATE = app
CONFIG += warn_on \
	  thread \
          qt
TARGET = dataseteditor
DESTDIR = ../bin
HEADERS += dataset.h \
datatable.h \
 xmlreader.h \
 ui/mainwindow.h \
 ui/newelementdialog.h \
 ui/infodialog.h
QT += xml

FORMS += ui/mainWindow.ui \
 ui/newElementDialog.ui \
 ui/infoDialog.ui

RESOURCES += ressources/ressources.qrc

TRANSLATIONS += ressources/i18n/locales/de_DE.ts

