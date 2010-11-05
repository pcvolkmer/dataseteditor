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

#include "datatabletest.h"

void DataTableTest::testShouldReturnRow() {
    DataTable *dt = new DataTable ( "Test1" );
    QList<QString> row;
    row.append ( "Test1" );
    row.append ( "Test2" );
    dt->appendRow ( row );
    row.clear();
    row.append ( "Test3" );
    row.append ( "Test4" );
    dt->appendRow ( row );
    QList<QString> expected = row;
    QList<QString> actual = dt->fetchRow ( 1 );
    QCOMPARE ( actual, expected );
    delete dt;
}

void DataTableTest::testShouldReturnColumnCount() {
    DataTable *dt = new DataTable ( "Test1" );
    QList<QString> row;
    row.append ( "Test1" );
    row.append ( "Test2" );
    dt->appendRow ( row );
    int expected = 2;
    int actual = dt->columnCount();
    QCOMPARE ( actual, expected );
    delete dt;
}

void DataTableTest::testShouldReturnRowCount() {
    DataTable *dt = new DataTable ( "Test1" );
    QList<QString> row;
    row.append ( "Test1" );
    row.append ( "Test2" );
    row.append ( "Test3" );
    dt->appendRow ( row );
    row.clear();
    row.append ( "Test4" );
    row.append ( "Test5" );
    row.append ( "Test6" );
    dt->appendRow ( row );
    int expected = 2;
    int actual = dt->rowCount();
    QCOMPARE ( actual, expected );
    delete dt;
}

void DataTableTest::testShouldReturnColumnNames() {
    DataTable *dt = new DataTable ( "Test1" );
    QList<QString> expected;
    expected.append ( "Test1" );
    expected.append ( "Test2" );
    dt->setColumnNames ( expected );
    QList<QString> actual = dt->columnNames();
    QCOMPARE ( actual, expected );
    delete dt;
}

void DataTableTest::testShouldInsertColumn() {
    DataTable *dt = new DataTable ( "Test1" );
    QList<QString> columnNames;
    columnNames.append ( "Test1" );
    columnNames.append ( "Test3" );
    dt->setColumnNames ( columnNames );
    dt->insertColumn ( "Test2",1 );
    QList<QString> expected;
    expected.append ( "Test1" );
    expected.append ( "Test2" );
    expected.append ( "Test3" );
    QList<QString> actual = dt->columnNames();
    QCOMPARE ( actual, expected );
    int expectedCount = 3;
    int actualCount = dt->columnCount();
    QCOMPARE ( actualCount, expectedCount );
    delete dt;
}

void DataTableTest::testShouldAppendedColumn() {
    DataTable *dt = new DataTable ( "Test1" );

    QList<QString> columnNames;
    columnNames.append ( "Test1" );
    columnNames.append ( "Test3" );
    dt->setColumnNames ( columnNames );
    dt->appendColumn ( "Test2" );

    QList<QString> expected;
    expected.append ( "Test1" );
    expected.append ( "Test3" );
    expected.append ( "Test2" );
    QList<QString> actual = dt->columnNames();

    QCOMPARE ( actual, expected );

    int expectedCount = 3;
    int actualCount = dt->columnCount();

    QCOMPARE ( actualCount, expectedCount );

    delete dt;
}

void DataTableTest::testShouldDeleteColumn() {
    DataTable *dt = new DataTable ( "Test1" );

    QList<QString> columnNames;
    columnNames.append ( "Test1" );
    columnNames.append ( "Test2" );
    columnNames.append ( "Test3" );
    dt->setColumnNames ( columnNames );
    dt->deleteColumn ( 1 );

    QList<QString> expected;
    expected.append ( "Test1" );
    expected.append ( "Test3" );
    QList<QString> actual = dt->columnNames();

    QCOMPARE ( actual, expected );

    int expectedCount = 2;
    int actualCount = dt->columnCount();

    QCOMPARE ( actualCount, expectedCount );

    delete dt;
}

void DataTableTest::testShouldRenameColumn() {
    DataTable *dt = new DataTable ( "Test1" );

    QList<QString> columnNames;
    columnNames.append ( "Test1" );
    columnNames.append ( "Test3" );
    dt->setColumnNames ( columnNames );
    dt->renameColumn ( "Test2",1 );

    QList<QString> expected;
    expected.append ( "Test1" );
    expected.append ( "Test2" );
    QList<QString> actual = dt->columnNames();

    QCOMPARE ( actual, expected );

    delete dt;
}

void DataTableTest::testShouldReturnInsertedRow() {
    DataTable *dt = new DataTable ( "Test1" );

    QList<QString> row;
    row.append ( "Test1" );
    row.append ( "Test2" );
    dt->appendRow ( row );

    row.clear();
    row.append ( "Test5" );
    row.append ( "Test6" );
    dt->appendRow ( row );

    row.clear();
    row.append ( "Test3" );
    row.append ( "Test4" );
    dt->insertRow ( row, 1, DataTable::INSERT_BEFORE_ACTUAL );

    QList<QString> expected = row;
    QList<QString> actual = dt->fetchRow ( 1 );

    QCOMPARE ( actual, expected );

    delete dt;
}

void DataTableTest::testShouldDeleteRow() {
    DataTable *dt = new DataTable ( "Test1" );

    QList<QString> row;
    row.append ( "Test1" );
    row.append ( "Test2" );
    dt->appendRow ( row );

    row.clear();
    row.append ( "Test5" );
    row.append ( "Test6" );
    dt->appendRow ( row );

    row.clear();
    row.append ( "Test3" );
    row.append ( "Test4" );
    dt->appendRow ( row );

    dt->deleteRow ( 1 );

    QList<QString> expected = row;
    QList<QString> actual = dt->fetchRow ( 1 );

    QCOMPARE ( actual, expected );

    delete dt;
}

void DataTableTest::testShouldRenameTable() {
    DataTable * dtA = new DataTable ( "Test1" );
    dtA->rename ( "Test2" );
    QString expected( "Test2" );
    QString actual = dtA->name();
    QCOMPARE ( actual, expected );
    delete dtA;
}
