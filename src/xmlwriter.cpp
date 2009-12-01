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

#include "xmlwriter.h"

XmlWriter::XmlWriter(DataSet * ds) {
    this->_doc = new QDomDocument();
    this->_ds = ds;
}

XmlWriter::~XmlWriter() {
    delete this->_doc;
}

void XmlWriter::saveToFile(QString fileName, DataSet * ds) {
    if (fileName.isEmpty()) throw XmlWriterException();

    XmlWriter xmlWriter(ds);

    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly)) {
        file.write("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
        file.write(xmlWriter.xml());
        file.close();
        return;
    }
    throw XmlWriterException();
}

QByteArray XmlWriter::xml() {
    QDomNode dataset = this->_doc->createElement("dataset");

    foreach(DataTable * dt, this->_ds->tables()) {
        dataset.appendChild( this->tableDocument(dt) );
    }

    this->_doc->appendChild(dataset);
    return this->_doc->toByteArray();
}

QDomDocument XmlWriter::tableDocument( DataTable * dt ) {
    QDomDocument doc;
    QDomElement table = doc.createElement("table");
    table.setAttribute("name",dt->name());
    doc.appendChild(table);
    foreach(QString columnName, dt->columnNames()) {
        QDomElement column = doc.createElement("column");
        QDomText name = doc.createTextNode(columnName);
        column.appendChild(name);
        table.appendChild(column);
    }

    int count = dt->rowCount();
    for (int i = 0; i < count; i++) {
        QDomElement row = doc.createElement("row");
        foreach(QString val, dt->fetchRow(i)) {
            QDomElement value = doc.createElement("value");
            QDomText text = doc.createTextNode(val);
            value.appendChild(text);
            row.appendChild(value);
        }
        table.appendChild(row);
    }

    doc.appendChild(table);

    return doc;
}
