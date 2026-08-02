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

#include "xmlwriter.h"

XmlWriter::XmlWriter ( DataSet * ds )
        : AbstractXmlWriter ( ds ) {
}

void XmlWriter::saveToFile ( QString fileName, DataSet * ds ) {
    if ( fileName.isEmpty() ) throw XmlWriterException();
    XmlWriter xmlWriter ( ds );
    if ( AbstractXmlWriter::storeFile ( fileName, xmlWriter.xml() ) ) return;
    throw XmlWriterException();
}

QString XmlWriter::toString( DataSet * ds ) {
    XmlWriter xmlWriter ( ds );
    return QString::fromUtf8(xmlWriter.xml());
}

QDomDocument XmlWriter::tableDocument ( DataTable * dt ) {
    QDomDocument doc;
    QDomElement table = doc.createElement ( "table" );
    table.setAttribute ( "name",dt->name() );
    doc.appendChild ( table );
    foreach ( QString columnName, dt->columnNames() ) {
        QDomElement column = doc.createElement ( "column" );
        QDomText name = doc.createTextNode ( columnName );
        column.appendChild ( name );
        table.appendChild ( column );
    }
    int count = dt->rowCount();
    for ( int i = 0; i < count; i++ ) {
        QDomElement row = doc.createElement ( "row" );
        int rows = dt->columnCount();
        foreach ( QString val, dt->fetchRow ( i ) ) {
            if (val == nullptr) {
                QDomElement nullValue = doc.createElement ( "null" );
                row.appendChild(nullValue);
            } else {
                QDomElement value = doc.createElement ( "value" );
                QDomText text = doc.createTextNode ( val );
                value.appendChild ( text );
                row.appendChild ( value );
            }
            rows--;
        }
        for (;rows > 0; rows--) {
            QDomElement nullValue = doc.createElement ( "null" );
            row.appendChild(nullValue);
        }
        table.appendChild ( row );
    }
    doc.appendChild ( table );
    return doc;
}
