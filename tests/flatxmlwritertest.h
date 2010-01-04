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

#ifndef FLATXMLWRITERTEST_H
#define FLATXMLWRITERTEST_H

#include <QtTest/QtTest>
#include "../src/dataset.h"
#include "../src/flatxmlwriter.h"

/**
 * @author Paul-Christian Volkmer <paul-christian.volkmer@mni.fh-giessen.de>
 */
class FlatXmlWriterTest : public QObject {
    Q_OBJECT

private slots:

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
                           + QString(" <Test1 A=\"Test1\" B=\"Test2\"/>\n")
                           + QString(" <Test1 A=\"Test3\" B=\"Test4\"/>\n")
                           + QString("</dataset>\n");

        FlatXmlWriter * xmlWriter = new FlatXmlWriter(ds);

        QString actual = xmlWriter->xml();

        QCOMPARE(actual, expected);

        delete ds;
        delete dt;
        delete xmlWriter;
    }

    void testShouldFailOnEmptyFilename() {
        DataSet * ds = new DataSet();
        try {
            FlatXmlWriter::saveToFile("", ds);
            QFAIL("XmlWriter should throw exception if filename is empty!");
        } catch (FlatXmlWriterException e) {
            //nop
        }
    }
};

#endif
