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

#ifndef DATASET_H
#define DATASET_H

#include <QtCore>
#include <QtXml>
#include "datatable.h"

/** @brief This class represents a dataset containing some objects of DataTable.
 * @author Paul-Christian Volkmer <paul-christian.volkmer@mni.fh-giessen.de>
 */
class DataSet {
private:
    QList<DataTable*> _tables;

public:
    /** Constructs a new dataset.
     */
    explicit DataSet();
    ~DataSet();

    /** Adds a DataTable to this dataset.
     * @param table DataTable to be added to this dataset.
     */
    void add(DataTable * table);

    /** Removes a DataTable from this dataset.
     * @param table DataTable to be removed.
     * @see DataSet::remove(QString)
     */
    void remove(DataTable * table);

    /** Removes a DataTable from this dataset.
     * @param name Name of the DataTable to be removed.
     * @since Remove by name is available since version @b 0.1.20101022.
     * @see DataSet::remove(DataTable *)
     */
    void remove(QString name) ;

    /** Returns a single DataTable by name.
     * @param name Name of the DataTable to be returned.
     * @return DataTable with given name.
     */
    DataTable * table(QString name);

    /** Returns a list of DataTable in this dataset.
     * @return List of DataTables.
     */
    QList<DataTable *> tables();

    /** Checks if there is a DataTable with given name in this dataset.
     * @param name Name of the DataTable to be checked.
     * @return Returns TRUE if a DataTable with given name exists.
     */
    bool isTable(QString name);

    /** Counts DataTables in this dataset.
     * @return Number of DataTables in this dataset.
     */
    int countTables();

    /** Returns a list of the DataTables in this dataset.
     * @return List of the DataTables in this dataset.
     */
    QList<QString> tableNames();
};

#endif
