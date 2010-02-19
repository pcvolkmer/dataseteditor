SOURCES += main.cpp \
 dataset.cpp \
 datatable.cpp \
 xmlreader.cpp \
 ui/mainwindow.cpp \
 ui/infodialog.cpp \
 ui/elementnamedialog.cpp \
 xmlwriter.cpp \
 flatxmlreader.cpp \
 flatxmlwriter.cpp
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
 ui/infodialog.h \
 ui/elementnamedialog.h \
 xmlwriter.h \
 flatxmlreader.h \
 flatxmlwriter.h \
 version.h
QT += xml

FORMS += ui/mainWindow.ui \
 ui/infoDialog.ui \
 ui/elementNameDialog.ui

RESOURCES += ressources/ressources.qrc

TRANSLATIONS += ressources/i18n/locales/de_DE.ts

