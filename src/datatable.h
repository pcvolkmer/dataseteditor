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

#ifndef DATATABLE_H
#define DATATABLE_H

#include <QtCore>
#include <QStandardItemModel>
#include <QtXml>

/** This class represents a table in a dataset.
 * @author Paul-Christian Volkmer <paul-christian.volkmer@mni.fh-giessen.de>
 */
class DataTable {
public:
    /** Constructs a named table.
     * @param name name of the table
     */
    DataTable(QString name);
    ~DataTable();

    /// Insert modes which can be used when inserting a column or a row into table
    enum InsertMode {
        INSERT_BEFORE_ACTUAL,
        INSERT_AFTER_ACTUAL
    };

    /// Insert modes which can be used when inserting a column or a row into table
    enum ValueType {
        TYPE_VALUE,
        TYPE_NULL,
        TYPE_NONE
    };

    QString name();
    void rename(QString name);

    void appendRow(QList<QString> values);
    void insertRow(QList<QString> values, int row, InsertMode mode = DataTable::INSERT_BEFORE_ACTUAL);
    void deleteRow(int row);
    QList<QString> fetchRow(int row);

    void appendColumn(QString name);
    void insertColumn(QString name, int column, InsertMode mode = DataTable::INSERT_BEFORE_ACTUAL);
    void deleteColumn(int column);

    void setColumnNames(QList<QString> names);
    void renameColumn(QString name, int column);
    QList<QString> columnNames();

    int columnCount();
    int rowCount();
    bool isEmpty();
    QStandardItemModel * model();

private:
    QString _name;
    QList<QString> _columnNames;
    QStandardItemModel * _model;
};

#endif
