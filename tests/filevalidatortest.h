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

#ifndef FILEVALIDATORTEST_H
#define FILEVALIDATORTEST_H

#include <QtTest/QtTest>
#include "../src/filevalidator.h"

/**
 * @author Paul-Christian Volkmer <pcvolkmer@users.sourceforge.net>
 */
class FileValidatorTest : public QObject {
    Q_OBJECT
private:
    QString xmlWithNullValue();
    QString xmlWithMissingTablename();
    QString xmlWithEmptyTablename();
    
private slots:
    void testNotVaildateFileOnNullValue();
    void testNotVaildateFileWithMissingTablename();
    void testNotVaildateFileWithEmptyTablename();
};

#endif
