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

#ifndef FILEVALIDATORMESSAGEHANDLER_H
#define FILEVALIDATORMESSAGEHANDLER_H

#include <QtXmlPatterns>

/** @brief This class extends QAbstractMessageHandler to handle error messages
 * which occure on validating invalid XML dataset files.
 * @author Paul-Christian Volkmer <pcvolkmer@users.sourceforge.net>
 */
class FileValidatorMessageHandler : public QAbstractMessageHandler {
public:
    /** This method will be invoked if an message occures.
     * Actually it does nothing to suppress any messages from QXmlSchemaValidator.
     * @see QAbstractMessageHandler::handleMessage
     */
    void handleMessage(QtMsgType, const QString&, const QUrl&, const QSourceLocation&);
    
    /** This method returns the line number location if an error occures.
     * @return Line number of the error.
     */
    int errorLine();
    
private:
    QSourceLocation _sourceLocation;
};

#endif
