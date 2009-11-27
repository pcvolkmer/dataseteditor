TEMPLATE = app

CONFIG += qtestlib

SOURCES += main.cpp \
../src/dataset.cpp \
../src/datatable.cpp \
 ../src/xmlreader.cpp
HEADERS += datasettest.h \
 datatabletest.h \
 xmlreadertest.h
INCLUDEPATH += ../src

TARGETDEPS += ../bin/dataseteditor

QT += sql \
 xml


