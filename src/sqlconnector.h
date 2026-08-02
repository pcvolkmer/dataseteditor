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

#ifndef SQLCONNECTOR_H
#define SQLCONNECTOR_H

#include <QtSql>
#include "dataset.h"
#include "datatable.h"

class SqlConnector {
public:
    enum Type {
        DB2,
        MYSQL,
        MARIADB,
        PSQL,
        SQLITE,
        SQLITE2
    };

    static SqlConnector & instance(SqlConnector::Type type);

    static SqlConnector & instance();
    
    static void destroy();

    bool connect(QString dbName, QString dbHost, QString dbUser, QString dbPasswd);

    void close();

    QList<QString> tables();

    QList<QString> columns(QString tableName);

    DataTable * createDataTable(QString tableName);

    static QList<SqlConnector::Type> availableDrivers();

private:
    static SqlConnector * _instance;

    SqlConnector(SqlConnector::Type type);

    bool isDriverAvailable(SqlConnector::Type type);

    QString dbQtTypeName(SqlConnector::Type type);

    Type type;
};

#endif
