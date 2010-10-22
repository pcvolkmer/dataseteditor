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

#ifndef ABSTRACTXMLREADER_H
#define ABSTRACTXMLREADER_H

#include <QtCore>
#include <QtXml>
#include "dataset.h"
#include "datatable.h"

/** @brief Exception thrown if an error occures within reading and/or parsing a dataset file.
 */
class XmlReaderException {};

/** @brief Abstract class for dataset readers
 * @author Paul-Christian Volkmer <paul-christian.volkmer@mni.fh-giessen.de>
 */
class AbstractXmlReader {
public:
    ~AbstractXmlReader();

protected:
    /** Constructor of every class which extends AbstractXmlReader
     * @param data Content of an XML dataset file
     */
    AbstractXmlReader ( QByteArray data );

    QDomDocument * _doc;
    DataSet * _ds;

    virtual DataSet * parse() = 0;
};

#endif
