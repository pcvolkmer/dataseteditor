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

/** @brief This class represents a table in a dataset.
 * @author Paul-Christian Volkmer <paul-christian.volkmer@mni.fh-giessen.de>
 */
class DataTable {
public:
    /** Constructs a named table.
     * @param name name of the table.
     */
    DataTable(QString name);
    ~DataTable();

    /// Insert modes which can be used when inserting a column or a row into table.
    enum InsertMode {
        INSERT_BEFORE_ACTUAL,
        INSERT_AFTER_ACTUAL
    };

    /// Value types which can be used when inserting a column or a row into table.
    enum ValueType {
        TYPE_VALUE,
        TYPE_NULL,
        TYPE_NONE
    };

    /** Returns the name of this datatable.
     * @return Name of this datatable.
     */
    QString name();

    /** Renames this datatable.
     * @param name New name for this datatable.
     */
    void rename(QString name);

    /** Appends a single row to this datatable.
     * @param values Values to be inserted.
     */
    void appendRow(QList<QString> values);

    /** Inserts a single row to this datatable.
     * @param values Values to be insterted.
     * @param row Index of the row the new row should be inserted. 
     * @param mode Insert mode to be used inserting a row. One of DataTable::InsertMode.
     */
    void insertRow(QList<QString> values, int row, InsertMode mode = DataTable::INSERT_BEFORE_ACTUAL);

    /** Deletes a single row in this datatable.
     * @param row Index of the row to be deleted.
     */
    void deleteRow(int row);

    /** Returns the values of a single row in this datatable.
     * @param row Index of the row to be returned.
     * @return List of values in this row.
     */
    QList<QString> fetchRow(int row);

    /** Appends a single column to this datatable.
    * @param name Values to be inserted.
    */
    void appendColumn(QString name);

    /** Inserts a single column to this datatable.
    * @param name Values to be insterted.
    * @param column Index of the column the new column should be inserted. 
    * @param mode Insert mode to be used inserting a column. One of DataTable::InsertMode.
    */
    void insertColumn(QString name, int column, InsertMode mode = DataTable::INSERT_BEFORE_ACTUAL);

    /** Deletes a single column in this datatable.
    * @param column Index of the column to be deleted.
    */
    void deleteColumn(int column);

    /** Sets all column names to the given values. All existing names will be changed.
     * @param names List of new column names. 
     */
    void setColumnNames(QList<QString> names);
    
    /** Renames a single column.
     * @param name New name of column.
     * @param column Index of the column to be renamed.
     */
    void renameColumn(QString name, int column);
    
    /** Returns a list containing the column names.
     * @return List of column names.
     */
    QList<QString> columnNames();

    /** Counts the number of columns in this datatable.
     * @return Number of columns.
     */
    int columnCount();
    
    /** Counts the number of rows in this datatable.
     * @return Number of rows.
     */
    int rowCount();
    
    /** Checks if datatable is empty.
     * @return Returns TRUE if datatable is empty. 
     */
    bool isEmpty();
    
    /** Returns the QStandardItemModel of this datatable.
     * @return QStandardItemModel of this datatable.
     */
    QStandardItemModel * model();

private:
    QString _name;
    QList<QString> _columnNames;
    QStandardItemModel * _model;
};

#endif
