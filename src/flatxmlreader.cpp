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

#include "flatxmlreader.h"

FlatXmlReader::FlatXmlReader ( QByteArray data ) {
    this->_doc = new QDomDocument();
    if (! this->_doc->setContent(data))
        throw FlatXmlReaderException();
}

FlatXmlReader::~FlatXmlReader() {
    delete this->_doc;
}

DataSet * FlatXmlReader::readFromFile ( QString fileName ) {
    if ( fileName.isEmpty() ) throw FlatXmlReaderException();

    QFile file ( fileName );
    if ( file.open ( QIODevice::ReadOnly ) ) {
        FlatXmlReader xmlReader ( file.readAll() );
        file.close();
        return xmlReader.parse();
    }
    throw FlatXmlReaderException();
    return NULL;
}

DataSet * FlatXmlReader::parse() {
    QDomElement docElem = this->_doc->documentElement();

    if ( docElem.tagName() != "dataset" ) throw FlatXmlReaderException();
    this->_ds = new DataSet();
    QDomNode node = docElem.firstChild();
    while ( !node.isNull() ) {
        QDomElement entry = node.toElement();
        DataTable * dt = this->parseEntry ( entry );
        if ( ! this->_ds->tables().contains ( dt ) ) {
            this->_ds->add ( dt );
        }
        node = node.nextSibling();
    }
    return this->_ds;
}

DataTable * FlatXmlReader::parseEntry ( QDomElement entry ) {
    QString tableName = entry.tagName();
    DataTable * dt = NULL;
    QList<QString> rowValues;

    if ( ! this->_ds->isTable ( tableName ) ) {
        dt = new DataTable ( tableName );
    } else {
        dt = this->_ds->table ( tableName );
    }

    QDomNamedNodeMap attributes = entry.attributes();
    for ( int i=0; i<attributes.length(); i++ ) {
        QString columnName = attributes.item ( i ).nodeName();
        if ( ! dt->columnNames().contains ( columnName ) ) {
            dt->appendColumn ( columnName );
        }
        rowValues.append ( attributes.item ( i ).nodeValue() );
    }
    dt->appendRow ( rowValues );
    return dt;
}
