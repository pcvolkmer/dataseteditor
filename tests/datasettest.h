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

#ifndef DATASETTEST_H
#define DATASETTEST_H

#include <QtTest/QtTest>
#include "../src/dataset.h"
#include "../src/datatable.h"

/**
 * @author Paul-Christian Volkmer <paul-christian.volkmer@mni.fh-giessen.de>
 */
class DataSetTest : public QObject {
    Q_OBJECT

private slots:

    void testShouldReturnTableCount() {
        DataSet * ds = new DataSet();

        DataTable * dt = new DataTable("Test1");
        ds->add(dt);

        int expected = 1;
        int actual = ds->countTables();
        QCOMPARE(actual, expected);

        delete ds;
        delete dt;
    }

    void testShouldReturnNameOfTables() {
        DataSet * ds = new DataSet();

        DataTable * dtA = new DataTable("Test1");
        ds->add(dtA);

        DataTable * dtB = new DataTable("Test2");
        ds->add(dtB);

        QList<QString> expected;
        expected.append("Test1");
        expected.append("Test2");

        QList<QString> actual = ds->tableNames();

        QCOMPARE(actual, expected);

        delete ds;
        delete dtA;
        delete dtB;
    }

    void testShouldReturnTable() {
        DataSet * ds = new DataSet();

        DataTable * dtA = new DataTable("Test1");
        ds->add(dtA);

        DataTable * dtB = new DataTable("Test2");
        ds->add(dtB);

        QString expected = dtB->name();
        QString actual = ds->table("Test2")->name();
        QCOMPARE(actual, expected);

        delete ds;
        delete dtA;
        delete dtB;
    }

    void testShouldDeleteTable() {
        DataSet * ds = new DataSet();

        DataTable * dtA = new DataTable("Test1");
        ds->add(dtA);

        DataTable * dtB = new DataTable("Test2");
        ds->add(dtB);

        ds->remove(ds->table("Test1"));

        QList<QString> expected;
        expected.append("Test2");
        QList<QString> actual = ds->tableNames();

        QCOMPARE(actual, expected);

        int expectedCount = 1;
        int actualCount = ds->countTables();

        QCOMPARE(actualCount, expectedCount);

        delete ds;
        delete dtB;
    }

    void testShouldRenameTable() {
        DataSet * ds = new DataSet();

        DataTable * dtA = new DataTable("Test1");
        ds->add(dtA);
        DataTable * dtB = new DataTable("Test3");
        ds->add(dtB);

        ds->table("Test3")->rename("Test2");

        QList<QString> expected;
        expected.append("Test1");
        expected.append("Test2");

        QList<QString> actual = ds->tableNames();

        QCOMPARE(actual, expected);

        delete ds;
        delete dtA;
        delete dtB;
    }

    void testShouldCreateXMLString() {
        DataSet * ds = new DataSet();

        DataTable * dt = new DataTable("Test1");
        ds->add(dt);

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

        QString expected = QString("<dataset>\n")
                           + QString(" <table name=\"Test1\" >\n")
                           + QString("  <column>A</column>\n")
                           + QString("  <column>B</column>\n")
                           + QString("  <row>\n")
                           + QString("   <value>Test1</value>\n")
                           + QString("   <value>Test2</value>\n")
                           + QString("  </row>\n")
                           + QString("  <row>\n")
                           + QString("   <value>Test3</value>\n")
                           + QString("   <value>Test4</value>\n")
                           + QString("  </row>\n")
                           + QString(" </table>\n")
                           + QString("</dataset>\n");

        QString actual = ds->xml();

        QCOMPARE(actual, expected);

        delete ds;
        delete dt;
    }
};

#endif
