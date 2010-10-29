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

#ifndef FILEVALIDATOR_H
#define FILEVALIDATOR_H

#include <QtCore>
#include <QtXml>
#include <QtXmlPatterns>
#include <memory>
#include "filevalidatormessagehandler.h"

/** @brief The FileValidator class provides a validator for XML dataset files.
 * The content will be checked to pass XML schema valitation
 * @author Paul-Christian Volkmer <pcvolkmer@users.sourceforge.net>
 */
class FileValidator {
public:
    /** Checks given data against XML schema to ensure a valid XML dataset
     * @param data Dataset content to be validated
     * @return Returns true if data is valid
     */
    static bool validateXmlDataset(QByteArray data);

    /** Checks given data against XML schema to ensure a valid XML dataset
     * @param data Dataset content to be validated
     * @return Returns error line if data is invalid
     */
    static int validateXmlDatasetErrorLine(QByteArray data);
};

#endif
