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

#include "filevalidatormessagehandler.h"

void FileValidatorMessageHandler::handleMessage(
    QtMsgType,
    const QString&,
    const QUrl&,
    const QSourceLocation& sourceLocation
) {
    // Do nothing to suppress any messages from QXmlSchemaValidator
    this->_sourceLocation = sourceLocation;
}

int FileValidatorMessageHandler::errorLine() {
    return this->_sourceLocation.line()-1;
}
