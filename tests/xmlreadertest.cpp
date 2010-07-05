/***************************************************************************
 *   Copyright (C) 2010  Paul-Christian Volkmer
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

#include "xmlreadertest.h"

QString XmlReaderTest::xmlDataString() {
    return QString ( "<dataset>\n" )
           + QString ( " <table name=\"Test1\">\n" )
           + QString ( "  <column>A</column>\n" )
           + QString ( "  <column>B</column>\n" )
           + QString ( "  <row>\n" )
           + QString ( "   <value>Test1</value>\n" )
           + QString ( "   <value>Test2</value>\n" )
           + QString ( "  </row>\n" )
           + QString ( "  <row>\n" )
           + QString ( "   <value>Test3</value>\n" )
           + QString ( "   <value>Test4</value>\n" )
           + QString ( "  </row>\n" )
           + QString ( " </table>\n" )
           + QString ( " <table name=\"Test2\">\n" )
           + QString ( "  <column>C</column>\n" )
           + QString ( "  <column>D</column>\n" )
           + QString ( "  <row>\n" )
           + QString ( "   <value>Test5</value>\n" )
           + QString ( "   <value>Test6</value>\n" )
           + QString ( "  </row>\n" )
           + QString ( "  <row>\n" )
           + QString ( "   <value>Test7</value>\n" )
           + QString ( "   <value>Test8</value>\n" )
           + QString ( "  </row>\n" )
           + QString ( " </table>\n" )
           + QString ( " <table name=\"Test3\">\n" )
           + QString ( "  <column>X</column>\n" )
           + QString ( "  <column>Y</column>\n" )
           + QString ( "  <column>Z</column>\n" )
           + QString ( "  <row>\n" )
           + QString ( "   <null/>\n" )
           + QString ( "   <value>Test9</value>\n" )
           + QString ( "   <none/>\n" )
           + QString ( "  </row>\n" )
           + QString ( " </table>\n" )
           + QString ( "</dataset>\n" );
}

QString XmlReaderTest::emptyXmlDataString() {
    return QString ( "<dataset>\n" )
           + QString ( "</dataset>\n" );
}

void XmlReaderTest::testShouldReturnTableNames() {
    QString data = this->xmlDataString();
    XmlReader * xmlReader = new XmlReader ( data.toUtf8() );
    DataSet * ds = xmlReader->parse();

    QList<QString> expected;
    expected.append ( "Test1" );
    expected.append ( "Test2" );
    expected.append ( "Test3" );

    QList<QString> actual = ds->tableNames();

    QCOMPARE ( actual, expected );

    delete xmlReader;
    delete ds;
}

void XmlReaderTest::testShouldReturnTableColumnNames() {
    QString data = this->xmlDataString();
    XmlReader * xmlReader = new XmlReader ( data.toUtf8() );
    DataSet * ds = xmlReader->parse();

    QList<QString> expected;
    expected.append ( "A" );
    expected.append ( "B" );

    QList<QString> actual = ds->table ( "Test1" )->columnNames();

    QCOMPARE ( actual, expected );

    delete xmlReader;
    delete ds;
}

void XmlReaderTest::testShouldReturnTableRow() {
    QString data = this->xmlDataString();
    XmlReader * xmlReader = new XmlReader ( data.toUtf8() );
    DataSet * ds = xmlReader->parse();

    QList<QString> expected;
    expected.append ( "Test5" );
    expected.append ( "Test6" );

    QList<QString> actual = ds->table ( "Test2" )->fetchRow ( 0 );

    QCOMPARE ( actual, expected );

    delete xmlReader;
    delete ds;
}

void XmlReaderTest::testShouldFailOnEmptyFilename() {
    DataSet * ds;
    try {
        ds = XmlReader::readFromFile ( "" );
        QFAIL ( "XmlReader should throw exception if filename is empty!" );
    } catch ( XmlReaderException e ) {
        //nop
    }
}

void XmlReaderTest::testShouldFailOnCorruptFile() {
    DataSet * ds;
    try {
        XmlReader * xmlReader = new XmlReader ( "fail" );
        DataSet * ds = xmlReader->parse();
        QFAIL ( "XmlReader should throw exception if file is corrupt!" );
    } catch ( XmlReaderException e ) {
        //nop
    }
}

void XmlReaderTest::testShouldReadCorrectButEmptyFile() {
    QString data = this->emptyXmlDataString();
    XmlReader * xmlReader = new XmlReader ( data.toUtf8() );
    DataSet * ds = xmlReader->parse();

    int expected = 0;
    int actual = ds->countTables();

    QCOMPARE (actual, expected);
}

void XmlReaderTest::testShouldHandleNullAndNoneTag() {
    QString data = this->xmlDataString();
    XmlReader * xmlReader = new XmlReader ( data.toUtf8() );
    DataSet * ds = xmlReader->parse();

    QList<QString> expected;
    expected.append ( "" );
    expected.append ( "Test9" );
    expected.append ( "" );

    QList<QString> actual = ds->table ( "Test3" )->fetchRow ( 0 );

    QCOMPARE ( actual, expected );

    delete xmlReader;
    delete ds;
}
