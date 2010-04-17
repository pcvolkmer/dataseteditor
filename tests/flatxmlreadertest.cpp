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

#include "flatxmlreadertest.h"

QString FlatXmlReaderTest::xmlDataString() {
    return QString ( "<dataset>\n" )
           + QString ( " <Table1 A=\"Test1\" B=\"Test2\"/>\n" )
           + QString ( " <Table1 A=\"Test3\" B=\"Test4\"/>\n" )
           + QString ( " <Table2 A=\"Test5\" B=\"Test6\"/>\n" )
           + QString ( " <Table2 B=\"Test8\" A=\"Test7\"/>\n" )
           + QString ( "</dataset>\n" );
}

QString FlatXmlReaderTest::emptyXmlDataString() {
    return QString ( "<dataset>\n" )
           + QString ( "</dataset>\n" );
}

void FlatXmlReaderTest::testShouldReturnTableNames() {
    QString data = this->xmlDataString();
    FlatXmlReader * xmlReader = new FlatXmlReader ( data.toUtf8() );
    DataSet * ds = xmlReader->parse();

    QList<QString> expected;
    expected.append ( "Table1" );
    expected.append ( "Table2" );

    QList<QString> actual = ds->tableNames();

    QCOMPARE ( actual, expected );

    delete xmlReader;
    delete ds;
}

void FlatXmlReaderTest::testShouldReturnTableColumnNames() {
    QString data = this->xmlDataString();
    FlatXmlReader * xmlReader = new FlatXmlReader ( data.toUtf8() );
    DataSet * ds = xmlReader->parse();

    QList<QString> expected;
    expected.append ( "A" );
    expected.append ( "B" );

    QList<QString> actual = ds->table ( "Table1" )->columnNames();

    QCOMPARE ( actual, expected );

    delete xmlReader;
    delete ds;
}

void FlatXmlReaderTest::testShouldReturnTableRow() {
    QString data = this->xmlDataString();
    FlatXmlReader * xmlReader = new FlatXmlReader ( data.toUtf8() );
    DataSet * ds = xmlReader->parse();

    QList<QString> expected;
    expected.append ( "Test5" );
    expected.append ( "Test6" );

    QList<QString> actual = ds->table ( "Table2" )->fetchRow ( 0 );

    QCOMPARE ( actual, expected );

    delete xmlReader;
    delete ds;
}

void FlatXmlReaderTest::testShouldReturnCorrectColumnOrder() {
    QString data = this->xmlDataString();
    FlatXmlReader * xmlReader = new FlatXmlReader ( data.toUtf8() );
    DataSet * ds = xmlReader->parse();

    QList<QString> expected;
    expected.append ( "Test7" );
    expected.append ( "Test8" );

    QList<QString> actual = ds->table ( "Table2" )->fetchRow ( 1 );

    QCOMPARE ( actual, expected );

    delete xmlReader;
    delete ds;
}

void FlatXmlReaderTest::testShouldFailOnEmptyFilename() {
    DataSet * ds;
    try {
        ds = FlatXmlReader::readFromFile ( "" );
        QFAIL ( "XmlReader should throw exception if filename is empty!" );
    } catch ( FlatXmlReaderException e ) {
        //nop
    }
}

void FlatXmlReaderTest::testShouldFailOnCorruptFile() {
    DataSet * ds;
    try {
        FlatXmlReader * xmlReader = new FlatXmlReader ( "fail" );
        DataSet * ds = xmlReader->parse();
        QFAIL ( "XmlReader should throw exception if file is corrupt!" );
    } catch ( FlatXmlReaderException e ) {
        //nop
    }
}

void FlatXmlReaderTest::testShouldReadCorrectButEmptyFile() {
    QString data = this->emptyXmlDataString();
    FlatXmlReader * xmlReader = new FlatXmlReader ( data.toUtf8() );
    DataSet * ds = xmlReader->parse();

    int expected = 0;
    int actual = ds->countTables();

    QCOMPARE (actual, expected);
}
