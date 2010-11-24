/***************************************************************************
 *   Copyright (C) 2010 by Paul-Christian Volkmer
 *   paul-christian.volkmer@mni.fh-giessen.de
 *
 *   This file is part of DataSetEditor.
 *
 *   DataSetEditor is free software: you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation, either version 3 of the License, or
 *   (at your option) any later version.
 *
 *   DataSetEditor is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with DataSetEditor.  If not, see <http://www.gnu.org/licenses/>.
 ***************************************************************************/

#include <QtCore>
#include "datasettest.h"
#include "datatabletest.h"
#include "xmlreadertest.h"
#include "xmlwritertest.h"
#include "flatxmlwritertest.h"
#include "flatxmlreadertest.h"
#include "filevalidatortest.h"

int main ( int argc, char** argv ) {
    QApplication app(argc, argv);

    Q_INIT_RESOURCE(schema);

    if (QString(argv[argc-1]) == "DataSetTest") {
        DataSetTest dst;
        QTest::qExec ( &dst,argc-1,argv );
    }
    else if (QString(argv[argc-1]) == "DataTableTest") {
        DataTableTest dtt;
        QTest::qExec ( &dtt,argc-1,argv );
    }
    else if (QString(argv[argc-1]) == "XmlReaderTest") {
        XmlReaderTest xrt;
        QTest::qExec ( &xrt,argc-1,argv );
    }
    else if (QString(argv[argc-1]) == "XmlWriterTest") {
        XmlWriterTest xwt;
        QTest::qExec ( &xwt,argc-1,argv );
    }
    else if (QString(argv[argc-1]) == "FlatXmlReaderTest") {
        FlatXmlReaderTest fxrt;
        QTest::qExec ( &fxrt,argc-1,argv );
    }
    else if (QString(argv[argc-1]) == "FlatXmlWriterTest") {
        FlatXmlWriterTest fxwt;
        QTest::qExec ( &fxwt,argc-1,argv );
    }
    else if (QString(argv[argc-1]) == "FileValidatorTest") {
        FileValidatorTest fvt;
        QTest::qExec ( &fvt,argc-1,argv );
    }
    else {
        DataSetTest dst;
        QTest::qExec ( &dst,argc,argv );
        DataTableTest dtt;
        QTest::qExec ( &dtt,argc,argv );
        XmlReaderTest xrt;
        QTest::qExec ( &xrt,argc,argv );
        XmlWriterTest xwt;
        QTest::qExec ( &xwt,argc,argv );
        FlatXmlReaderTest fxrt;
        QTest::qExec ( &fxrt,argc,argv );
        FlatXmlWriterTest fxwt;
        QTest::qExec ( &fxwt,argc,argv );
        FileValidatorTest fvt;
        QTest::qExec ( &fvt,argc,argv );
    }
}
