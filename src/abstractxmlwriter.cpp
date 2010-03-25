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

#include "abstractxmlwriter.h"

AbstractXmlWriter::AbstractXmlWriter ( DataSet* ds ) {
    this->_doc = new QDomDocument();
    this->_ds = ds;
}

AbstractXmlWriter::~AbstractXmlWriter() {
    delete this->_doc;
}

bool AbstractXmlWriter::storeFile ( QString fileName, QByteArray content ) {
    QFile file ( fileName );
    if ( file.open ( QIODevice::WriteOnly ) && !content.isEmpty() ) {
        file.write ( "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n" );
        file.write ( content );
        file.close();
        return true;
    }
    return false;
}

QByteArray AbstractXmlWriter::xml() {
    QDomNode dataset = this->_doc->createElement ( "dataset" );

    foreach ( DataTable * dt, this->_ds->tables() ) {
        dataset.appendChild ( this->tableDocument ( dt ) );
    }

    this->_doc->appendChild ( dataset );
    return this->_doc->toByteArray();
}
