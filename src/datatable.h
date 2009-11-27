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
#ifndef DATATABLE_H
#define DATATABLE_H

#include <QtCore>
#include <QStandardItemModel>
#include <QtXml>

/**
 * @author Paul-Christian Volkmer <paul-christian.volkmer@mni.fh-giessen.de>
 */
class DataTable {
public:
    DataTable(QString name);
    ~DataTable();
    QString name();
    void appendRow(QList<QString> values);
    QList<QString> fetchRow(int row);
    void setColumnNames(QList<QString> names);
    QList<QString> columnNames();
    int columnCount();
    int rowCount();
    QStandardItemModel * model();
    QDomDocument domDocument();
    QByteArray xml();

private:
    QString _name;
    QList<QString> _columnNames;
    QStandardItemModel * _model;
};

#endif
