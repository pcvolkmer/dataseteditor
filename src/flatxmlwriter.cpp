/***************************************************************************
 *   Copyright (C) 2009  Paul-Christian Volkmer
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

#include "flatxmlwriter.h"

FlatXmlWriter::FlatXmlWriter(DataSet * ds) {
    this->_doc = new QDomDocument();
    this->_ds = ds;
}

FlatXmlWriter::~FlatXmlWriter() {
    delete this->_doc;
}

void FlatXmlWriter::saveToFile(QString fileName, DataSet * ds) {
    if (fileName.isEmpty()) throw FlatXmlWriterException();

    FlatXmlWriter xmlWriter(ds);

    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly)) {
        file.write("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
        file.write(xmlWriter.xml());
        file.close();
        return;
    }
    throw FlatXmlWriterException();
}

QByteArray FlatXmlWriter::xml() {
    QDomNode dataset = this->_doc->createElement("dataset");

    foreach(DataTable * dt, this->_ds->tables()) {
        dataset.appendChild( this->tableDocument(dt) );
    }

    this->_doc->appendChild(dataset);
    return this->_doc->toByteArray();
}

QDomDocument FlatXmlWriter::tableDocument( DataTable * dt ) {
    QDomDocument doc;
    QList<QString> columnNames = dt->columnNames();
    int count = dt->rowCount();

    for (int i = 0; i < count; i++) {
        QDomElement line = doc.createElement(dt->name());
        int col = 0;
        foreach(QString val, dt->fetchRow(i)) {
            line.setAttribute(columnNames.at(col++), val);
        }
        doc.appendChild(line);
    }

    return doc;
}
