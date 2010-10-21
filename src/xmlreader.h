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

#ifndef XMLREADER_H
#define XMLREADER_H

#include <QtCore>
#include <QtXml>
#include "dataset.h"
#include "datatable.h"
#include "abstractxmlreader.h"
#include "filevalidator.h"

/** 
 * @author Paul-Christian Volkmer <paul-christian.volkmer@mni.fh-giessen.de>
 */
class XmlReader : public AbstractXmlReader {
public:
    /** Constructs a reader class for XML DataSet files.
     * @param data Content of an XML dataset file
     * @see AbstractXmlReader::AbstractXmlReader
     */ 
    XmlReader ( QByteArray data );

    /** Parse data into an DataSet object
     * If an error occures within parsing it throws an XmlReaderExeption.
     * @return DataSet object
     */
    DataSet * parse();
    
    /** Reads data from file into an DataSet object.
     * It uses XmlReader::parse() to parse the file.
     * @param fileName Name of file to be read in
     * @return DataSet object
     */ 
    static DataSet * readFromFile ( QString fileName );
    
    /** Reads data from string into an DataSet object.
     * It uses parse() to parse the file.
     * @param data String to be parsed into an DataSet object
     * @return DataSet object
     */ 
    static DataSet * fromString( QString data );

private:
    class XmlReaderPrivate;
    XmlReaderPrivate * _p;
};

#endif
