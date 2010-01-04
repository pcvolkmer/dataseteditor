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

#ifndef FLATXMLREADERTEST_H
#define FLATXMLREADERTEST_H

#include <QtTest/QtTest>
#include "../src/dataset.h"
#include "../src/xmlreader.h"

/**
 * @author Paul-Christian Volkmer <paul-christian.volkmer@mni.fh-giessen.de>
 */
class FlatXmlReaderTest : public QObject {
    Q_OBJECT

private:

    QString xmlDataString() {
        return QString("<dataset>\n")
               + QString(" <Test1 A=\"Test1\" B=\"Test2\"/>\n")
               + QString(" <Test1 A=\"Test3\" B=\"Test4\"/>\n")
               + QString(" <Test2 A=\"Test5\" B=\"Test6\"/>\n")
               + QString(" <Test2 A=\"Test7\" B=\"Test8\"/>\n")
               + QString("</dataset>\n");
    }

private slots:

    void testShouldReturnTableNames() {
        QString data = this->xmlDataString();
        XmlReader * xmlReader = new XmlReader(data.toUtf8());
        DataSet * ds = xmlReader->parse();

        QList<QString> expected;
        expected.append("Test1");
        expected.append("Test2");

        QList<QString> actual = ds->tableNames();

        QCOMPARE(actual, expected);

        delete xmlReader;
        delete ds;
    }

    void testShouldReturnTableColumnNames() {
        QString data = this->xmlDataString();
        XmlReader * xmlReader = new XmlReader(data.toUtf8());
        DataSet * ds = xmlReader->parse();

        QList<QString> expected;
        expected.append("A");
        expected.append("B");

        QList<QString> actual = ds->table("Test1")->columnNames();

        QCOMPARE(actual, expected);

        delete xmlReader;
        delete ds;
    }

    void testShouldReturnTableRow() {
        QString data = this->xmlDataString();
        XmlReader * xmlReader = new XmlReader(data.toUtf8());
        DataSet * ds = xmlReader->parse();

        QList<QString> expected;
        expected.append("Test5");
        expected.append("Test6");

        QList<QString> actual = ds->table("Test2")->fetchRow(0);

        QCOMPARE(actual, expected);

        delete xmlReader;
        delete ds;
    }

    void testShouldFailOnEmptyFilename() {
        DataSet * ds;
        try {
            ds = XmlReader::readFromFile("");
            QFAIL("XmlReader should throw exception if filename is empty!");
        } catch (XmlReaderException e) {
            //nop
        }
    }

};

#endif
