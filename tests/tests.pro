TEMPLATE = app

CONFIG += qtestlib

SOURCES += main.cpp \
../src/dataset.cpp \
../src/datatable.cpp \
 ../src/xmlreader.cpp \
 ../src/xmlwriter.cpp
HEADERS += datasettest.h \
 datatabletest.h \
 xmlreadertest.h \
 xmlwritertest.h
INCLUDEPATH += ../src

TARGETDEPS += ../bin/dataseteditor

QT += sql \
 xml


