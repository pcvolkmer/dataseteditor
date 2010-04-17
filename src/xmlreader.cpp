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

#include "xmlreader.h"

XmlReader::XmlReader(QByteArray data) {
    this->_doc = new QDomDocument();
    if (! this->_doc->setContent(data))
        throw XmlReaderException();
}

XmlReader::~XmlReader() {
    delete this->_doc;
}

DataSet * XmlReader::readFromFile(QString fileName) {
    if (fileName.isEmpty()) throw XmlReaderException();

    QFile file(fileName);
    if (file.open(QIODevice::ReadOnly)) {
        XmlReader xmlReader(file.readAll());
        file.close();
        return xmlReader.parse();
    }
    throw XmlReaderException();
    return NULL;
}

DataSet * XmlReader::parse() {
    QDomElement docElem = this->_doc->documentElement();

    if (docElem.tagName() != "dataset") throw XmlReaderException();
    DataSet * ds = new DataSet();
    QDomNode node = docElem.firstChild();
    while (!node.isNull() && (node.toElement().tagName() == "table")) {
        QDomElement table = node.toElement();
        ds->add(this->parseTable(table));
        node = node.nextSibling();
    }
    return ds;
}

DataTable * XmlReader::parseTable(QDomElement table) {
    DataTable * dt = new DataTable(table.attribute("name"));
    QDomNode node = table.firstChild();

    QList<QString> columnNames;
    while (!node.isNull()) {
        if (node.toElement().tagName() == "column") {
            columnNames.append(node.toElement().text());
        } else if (node.toElement().tagName() == "row") {
            QDomNode value = node.firstChild();
            QList<QString> rowValues;
            while (!value.isNull()) {
                if (value.toElement().tagName() == "value") {
                    rowValues.append(value.toElement().text());
                }
                value = value.nextSibling();
            }
            dt->appendRow(rowValues);
        }
        node = node.nextSibling();
    }
    dt->setColumnNames(columnNames);

    return dt;
}
