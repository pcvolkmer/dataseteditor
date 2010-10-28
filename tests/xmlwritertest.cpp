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

#include "xmlwritertest.h"

void XmlWriterTest::testShouldCreateXMLString() {
    DataSet * ds = new DataSet();

    DataTable * dt = new DataTable ( "Test1" );
    ds->add ( dt );

    QList<QString> columns;
    columns.append ( "A" );
    columns.append ( "B" );
    dt->setColumnNames ( columns );

    QList<QString> row;
    row.append ( "Test1" );
    row.append ( "Test2" );
    dt->appendRow ( row );

    row.clear();
    row.append ( "Test3" );
    row.append ( "Test4" );
    dt->appendRow ( row );

    QString expected = QString ( "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n" )
                       +QString ( "<dataset>\n" )
                       + QString ( "    <table name=\"Test1\">\n" )
                       + QString ( "        <column>A</column>\n" )
                       + QString ( "        <column>B</column>\n" )
                       + QString ( "        <row>\n" )
                       + QString ( "            <value>Test1</value>\n" )
                       + QString ( "            <value>Test2</value>\n" )
                       + QString ( "        </row>\n" )
                       + QString ( "        <row>\n" )
                       + QString ( "            <value>Test3</value>\n" )
                       + QString ( "            <value>Test4</value>\n" )
                       + QString ( "        </row>\n" )
                       + QString ( "    </table>\n" )
                       + QString ( "</dataset>\n" );

    XmlWriter * xmlWriter = new XmlWriter ( ds );

    QString actual = xmlWriter->xml();

    QCOMPARE ( actual, expected );

    delete ds;
    delete dt;
    delete xmlWriter;
}

void XmlWriterTest::testShouldFailOnEmptyFilename() {
    DataSet * ds = new DataSet();
    try {
        XmlWriter::saveToFile ( "", ds );
        QFAIL ( "XmlWriter should throw exception if filename is empty!" );
    } catch ( XmlWriterException e ) {
        //nop
    }
    delete ds;
}
void XmlWriterTest::testShouldCreateXMLStringWithNullValue() {
    DataSet * ds = new DataSet();

    DataTable * dt = new DataTable ( "Test1" );
    ds->add ( dt );

    QList<QString> columns;
    columns.append ( "A" );
    columns.append ( "B" );
    dt->setColumnNames ( columns );

    QList<QString> row;
    row.append ( "Test1" );
    row.append ( "Test2" );
    row.append ( "Test3" );
    dt->appendRow ( row );

    row.clear();
    row.append( NULL );
    row.append ( "Test4" );
    dt->appendRow ( row );

    QString expected = QString ( "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n" )
                       +QString ( "<dataset>\n" )
                       + QString ( "    <table name=\"Test1\">\n" )
                       + QString ( "        <column>A</column>\n" )
                       + QString ( "        <column>B</column>\n" )
                       + QString ( "        <row>\n" )
                       + QString ( "            <value>Test1</value>\n" )
                       + QString ( "            <value>Test2</value>\n" )
                       + QString ( "            <value>Test3</value>\n" )
                       + QString ( "        </row>\n" )
                       + QString ( "        <row>\n" )
                       + QString ( "            <null/>\n" )
                       + QString ( "            <value>Test4</value>\n" )
                       + QString ( "            <null/>\n" )
                       + QString ( "        </row>\n" )
                       + QString ( "    </table>\n" )
                       + QString ( "</dataset>\n" );

    XmlWriter * xmlWriter = new XmlWriter ( ds );

    QString actual = xmlWriter->xml();

    QCOMPARE ( actual, expected );

    delete ds;
    delete dt;
    delete xmlWriter;
}
