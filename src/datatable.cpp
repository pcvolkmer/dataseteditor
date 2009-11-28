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

#include "datatable.h"

DataTable::DataTable(QString name) {
    this->_name = name;
    this->_model = new QStandardItemModel();
}


DataTable::~DataTable() {
    delete this->_model;
}

QString DataTable::name() {
    return this->_name;
}

void DataTable::rename(QString name) {
    this->_name = name;
}

void DataTable::appendRow(QList<QString> values) {
    QList<QStandardItem*> items;
    foreach (QString value, values) {
        items.append(new QStandardItem(value));
    }
    this->_model->appendRow(items);
}

void DataTable::insertRow(QList<QString> values, int row, InsertMode mode) {
    QList<QStandardItem*> items;
    foreach (QString value, values) {
        items.append(new QStandardItem(value));
    }

    if (mode == DataTable::INSERT_AFTER_ACTUAL) row++;

    this->_model->insertRow(row,items);
}

void DataTable::deleteRow(int row) {
    this->_model->takeRow(row);
}

void DataTable::appendColumn(QString name) {
    QList<QStandardItem*> items;
    this->_model->appendColumn(items);
    this->_columnNames.append(name);
    this->setColumnNames(this->_columnNames);
}

void DataTable::insertColumn(QString name,int column, InsertMode mode) {
    QList<QStandardItem*> items;
    if (mode == DataTable::INSERT_AFTER_ACTUAL) column++;
    this->_model->insertColumn(column,items);
    this->_columnNames.insert(column,name);
    this->setColumnNames(this->_columnNames);
}

void DataTable::deleteColumn(int column) {
    this->_model->takeColumn(column);
    this->_columnNames.removeAt(column);
}

void DataTable::setColumnNames(QList<QString> names) {
    this->_columnNames = names;
    this->_model->setHorizontalHeaderLabels(names);
}

void DataTable::renameColumn(QString name, int column) {
    this->_columnNames.replace(column, name);
    this->_model->setHorizontalHeaderLabels(this->_columnNames);
}

QList<QString> DataTable::columnNames() {
    return this->_columnNames;
}

int DataTable::columnCount() {
    return this->_model->columnCount();
}

int DataTable::rowCount() {
    return this->_model->rowCount();
}

bool DataTable::isEmpty() {
    return (this->_model->rowCount() == 0) ? true : false;
}

QList<QString> DataTable::fetchRow(int row) {
    QList<QString> values;
    QList<QStandardItem*> items = this->_model->takeRow(row);
    this->_model->insertRow(row,items);
    foreach (QStandardItem *item, items) {
        values.append(item->text());
    }
    return values;
}

QStandardItemModel * DataTable::model() {
    return this->_model;
}

QDomDocument DataTable::domDocument() {
    QDomDocument doc;
    QDomElement table = doc.createElement("table");
    table.setAttribute("name",this->name());
    doc.appendChild(table);
    foreach(QString columnName, this->_columnNames) {
        QDomElement column = doc.createElement("column");
        QDomText name = doc.createTextNode(columnName);
        column.appendChild(name);
        table.appendChild(column);
    }

    int count = this->rowCount();
    for (int i = 0; i < count; i++) {
        QDomElement row = doc.createElement("row");
        foreach(QString val, this->fetchRow(i)) {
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

QByteArray DataTable::xml() {
    return this->domDocument().toByteArray();
}
