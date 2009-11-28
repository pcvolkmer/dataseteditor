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

#include "dataset.h"

DataSet::DataSet() {
}

DataSet::~DataSet() {
}

void DataSet::add(DataTable * table) {
    this->_tables.append(table);
}

void DataSet::remove(DataTable * table) {
    this->_tables.removeOne(table);
    delete table;
}

DataTable* DataSet::table(QString name) {
    foreach (DataTable * dt, this->_tables) {
        if (dt->name() == name) return dt;
    }

    return 0;
}

bool DataSet::isTable(QString name) {
    foreach (DataTable * dt, this->_tables) {
        if (dt->name() == name) return true;
    }
    return false;
}

int DataSet::countTables() {
    return this->_tables.size();
}

QList<QString> DataSet::tableNames() {
    QList<QString> result;
    foreach (DataTable * dt, this->_tables) {
        result.append(dt->name());
    }
    return result;
}

QByteArray DataSet::xml() {
    QDomDocument doc;
    QDomNode dataset = doc.createElement("dataset");

    foreach(DataTable * dt, this->_tables) {
        dataset.appendChild( dt->domDocument() );
    }

    doc.appendChild(dataset);
    return doc.toByteArray();
}
