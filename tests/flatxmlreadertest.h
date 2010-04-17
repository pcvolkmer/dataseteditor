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
#include "../src/flatxmlreader.h"

/**
 * @author Paul-Christian Volkmer <paul-christian.volkmer@mni.fh-giessen.de>
 */
class FlatXmlReaderTest : public QObject {
    Q_OBJECT

private:
    QString xmlDataString();
    QString emptyXmlDataString();

private slots:
    void testShouldReturnTableNames();
    void testShouldReturnTableColumnNames();
    void testShouldReturnTableRow();
    void testShouldReturnCorrectColumnOrder();
    void testShouldFailOnEmptyFilename();
    void testShouldFailOnCorruptFile();
    void testShouldReadCorrectButEmptyFile();
};

#endif
