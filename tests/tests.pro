TEMPLATE = app

CONFIG += qtestlib

SOURCES += main.cpp \
../src/dataset.cpp \
../src/datatable.cpp \
 ../src/xmlreader.cpp \
 ../src/xmlwriter.cpp \
 ../src/flatxmlreader.cpp \
 ../src/flatxmlwriter.cpp \
 datasettest.cpp \
 datatabletest.cpp \
 flatxmlreadertest.cpp \
 flatxmlwritertest.cpp \
 xmlreadertest.cpp \
 xmlwritertest.cpp
HEADERS += datasettest.h \
 datatabletest.h \
 xmlreadertest.h \
 xmlwritertest.h \
 flatxmlreadertest.h \
 flatxmlwritertest.h
INCLUDEPATH += ../src

TARGETDEPS += ../bin/dataseteditor

QT += sql \
 xml


