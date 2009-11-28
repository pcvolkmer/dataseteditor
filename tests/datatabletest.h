/***************************************************************************
 *   Copyright (C) 2009  Paul-Christian Volkmer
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

#ifndef DATATABLETEST_H
#define DATATABLETEST_H

#include <QtTest/QtTest>
#include "../src/datatable.h"

/**
 * @author Paul-Christian Volkmer <paul-christian.volkmer@mni.fh-giessen.de>
 */
class DataTableTest : public QObject {
    Q_OBJECT

private slots:

    void testShouldReturnRow() {
        DataTable *dt = new DataTable("Test1");

        QList<QString> row;
        row.append("Test1");
        row.append("Test2");
        dt->appendRow(row);

        row.clear();
        row.append("Test3");
        row.append("Test4");
        dt->appendRow(row);

        QList<QString> expected = row;
        QList<QString> actual = dt->fetchRow(1);

        QCOMPARE(actual, expected);

        delete dt;
    }

    void testShouldReturnColumnCount() {
        DataTable *dt = new DataTable("Test1");

        QList<QString> row;
        row.append("Test1");
        row.append("Test2");
        dt->appendRow(row);

        int expected = 2;
        int actual = dt->columnCount();

        QCOMPARE(actual, expected);

        delete dt;
    }

    void testShouldReturnRowCount() {
        DataTable *dt = new DataTable("Test1");

        QList<QString> row;
        row.append("Test1");
        row.append("Test2");
        row.append("Test3");
        dt->appendRow(row);

        row.clear();
        row.append("Test4");
        row.append("Test5");
        row.append("Test6");
        dt->appendRow(row);

        int expected = 2;
        int actual = dt->rowCount();

        QCOMPARE(actual, expected);

        delete dt;
    }

    void testShouldReturnColumnNames() {
        DataTable *dt = new DataTable("Test1");

        QList<QString> expected;
        expected.append("Test1");
        expected.append("Test2");

        dt->setColumnNames(expected);
        QList<QString> actual = dt->columnNames();

        QCOMPARE(actual, expected);

        delete dt;
    }

    void testShouldInsertColumn() {
        DataTable *dt = new DataTable("Test1");

        QList<QString> columnNames;
        columnNames.append("Test1");
        columnNames.append("Test3");
        dt->setColumnNames(columnNames);
        dt->insertColumn("Test2",1);

        QList<QString> expected;
        expected.append("Test1");
        expected.append("Test2");
        expected.append("Test3");
        QList<QString> actual = dt->columnNames();

        QCOMPARE(actual, expected);

        int expectedCount = 3;
        int actualCount = dt->columnCount();

        QCOMPARE(actualCount, expectedCount);

        delete dt;
    }

    void testShouldAppendedColumn() {
        DataTable *dt = new DataTable("Test1");

        QList<QString> columnNames;
        columnNames.append("Test1");
        columnNames.append("Test3");
        dt->setColumnNames(columnNames);
        dt->appendColumn("Test2");

        QList<QString> expected;
        expected.append("Test1");
        expected.append("Test3");
        expected.append("Test2");
        QList<QString> actual = dt->columnNames();

        QCOMPARE(actual, expected);

        int expectedCount = 3;
        int actualCount = dt->columnCount();

        QCOMPARE(actualCount, expectedCount);

        delete dt;
    }

    void testShouldDeleteColumn() {
        DataTable *dt = new DataTable("Test1");

        QList<QString> columnNames;
        columnNames.append("Test1");
        columnNames.append("Test2");
        columnNames.append("Test3");
        dt->setColumnNames(columnNames);
        dt->deleteColumn(1);

        QList<QString> expected;
        expected.append("Test1");
        expected.append("Test3");
        QList<QString> actual = dt->columnNames();

        QCOMPARE(actual, expected);

        int expectedCount = 2;
        int actualCount = dt->columnCount();

        QCOMPARE(actualCount, expectedCount);

        delete dt;
    }

    void testShouldRenameColumn() {
        DataTable *dt = new DataTable("Test1");

        QList<QString> columnNames;
        columnNames.append("Test1");
        columnNames.append("Test3");
        dt->setColumnNames(columnNames);
        dt->renameColumn("Test2",1);

        QList<QString> expected;
        expected.append("Test1");
        expected.append("Test2");
        QList<QString> actual = dt->columnNames();

        QCOMPARE(actual, expected);

        delete dt;
    }

    void testShouldReturnInsertedRow() {
        DataTable *dt = new DataTable("Test1");

        QList<QString> row;
        row.append("Test1");
        row.append("Test2");
        dt->appendRow(row);

        row.clear();
        row.append("Test5");
        row.append("Test6");
        dt->appendRow(row);

        row.clear();
        row.append("Test3");
        row.append("Test4");
        dt->insertRow(row, 1, DataTable::INSERT_BEFORE_ACTUAL);

        QList<QString> expected = row;
        QList<QString> actual = dt->fetchRow(1);

        QCOMPARE(actual, expected);

        delete dt;
    }

    void testShouldDeleteRow() {
        DataTable *dt = new DataTable("Test1");

        QList<QString> row;
        row.append("Test1");
        row.append("Test2");
        dt->appendRow(row);

        row.clear();
        row.append("Test5");
        row.append("Test6");
        dt->appendRow(row);

        row.clear();
        row.append("Test3");
        row.append("Test4");
        dt->appendRow(row);

        dt->deleteRow(1);

        QList<QString> expected = row;
        QList<QString> actual = dt->fetchRow(1);

        QCOMPARE(actual, expected);

        delete dt;
    }

    void testShouldReturnXmlString() {
        DataTable *dt = new DataTable("Test1");

        QList<QString> columns;
        columns.append("A");
        columns.append("B");
        dt->setColumnNames(columns);

        QList<QString> row;
        row.append("Test1");
        row.append("Test2");
        dt->appendRow(row);

        row.clear();
        row.append("Test3");
        row.append("Test4");
        dt->appendRow(row);

        QString expected = QString("<table name=\"Test1\" >\n")
                           + QString(" <column>A</column>\n")
                           + QString(" <column>B</column>\n")
                           + QString(" <row>\n")
                           + QString("  <value>Test1</value>\n")
                           + QString("  <value>Test2</value>\n")
                           + QString(" </row>\n")
                           + QString(" <row>\n")
                           + QString("  <value>Test3</value>\n")
                           + QString("  <value>Test4</value>\n")
                           + QString(" </row>\n")
                           + QString("</table>\n");
        QString actual = dt->xml();

        QCOMPARE(actual, expected);

        delete dt;
    }
};

#endif
