/***************************************************************************
 *   Copyright (C) 2010  Paul-Christian Volkmer
 *   pcvolkmer@users.sourceforge.net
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

#include "filevalidatortest.h"

QString FileValidatorTest::xmlWithNullValue() {
    return QString ( "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n" )
           + QString ( "<dataset>\n" )
           + QString ( " <table name=\"Test1\">\n" )
           + QString ( "  <column>A</column>\n" )
           + QString ( "  <column>B</column>\n" )
           + QString ( "  <row>\n" )
           + QString ( "   <value>Test1</value>\n" )
           + QString ( "   <value>Test2</value>\n" )
           + QString ( "  </row>\n" )
           + QString ( "  <row>\n" )
           + QString ( "   <null>Test3</null>\n" )
           + QString ( "   <value>Test4</value>\n" )
           + QString ( "  </row>\n" )
           + QString ( " </table>\n" )
           + QString ( "</dataset>\n" );
}

QString FileValidatorTest::xmlWithMissingTablename() {
    return QString ( "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n" )
           + QString ( "<dataset>\n" )
           + QString ( " <table>\n" )
           + QString ( "  <column>A</column>\n" )
           + QString ( "  <column>B</column>\n" )
           + QString ( "  <row>\n" )
           + QString ( "   <value>Test1</value>\n" )
           + QString ( "   <value>Test2</value>\n" )
           + QString ( "  </row>\n" )
           + QString ( "  <row>\n" )
           + QString ( "   <null/>\n" )
           + QString ( "   <value>Test4</value>\n" )
           + QString ( "  </row>\n" )
           + QString ( " </table>\n" )
           + QString ( "</dataset>\n" );
}

QString FileValidatorTest::xmlWithEmptyTablename() {
    return QString ( "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n" )
           + QString ( "<dataset>\n" )
           + QString ( " <table name=\"\">\n" )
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
           + QString ( "</dataset>\n" );
}

void FileValidatorTest::testNotVaildateFileOnNullValue() {
    bool actual = FileValidator::validateXmlDataset(xmlWithNullValue().toUtf8());
    QVERIFY ( actual == false );
}

void FileValidatorTest::testNotVaildateFileWithMissingTablename() {
    bool actual = FileValidator::validateXmlDataset(xmlWithMissingTablename().toUtf8());
    QVERIFY ( actual == false );
}

void FileValidatorTest::testNotVaildateFileWithEmptyTablename() {
    bool actual = FileValidator::validateXmlDataset(xmlWithEmptyTablename().toUtf8());
    QVERIFY ( actual == false );
}
