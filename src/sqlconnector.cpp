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

#include "sqlconnector.h"

SqlConnector * SqlConnector::_instance = 0;

SqlConnector::SqlConnector(SqlConnector::Type type) {
    QSqlDatabase::removeDatabase("default");
    this->type = type;
}

SqlConnector & SqlConnector::instance(SqlConnector::Type type) {
    if (! _instance) {
        _instance = new SqlConnector(type);
    }
    return * _instance;
}

SqlConnector & SqlConnector::instance() {
    return * _instance;
}

void SqlConnector::destroy() {
    if (_instance)
        delete _instance;
    _instance = NULL;
}

bool SqlConnector::isDriverAvailable(SqlConnector::Type type) {
    QSqlDatabase db = QSqlDatabase::database("default");
    return db.isDriverAvailable(this->dbQtTypeName(type));
}

QString SqlConnector::dbQtTypeName(SqlConnector::Type type) {
    switch (type) {
    case DB2:
        return "QDB2";
        break;
    case MYSQL:
        return "QMYSQL";
        break;
    case MARIADB:
        return "QMARIADB";
        break;
    case PSQL:
        return "QPSQL";
        break;
    case SQLITE:
        return "QSQLITE";
        break;
    case SQLITE2:
        return "QSQLITE2";
        break;
    }
}

bool SqlConnector::connect(QString dbName, QString dbHost, QString dbUser, QString dbPasswd) {
    QSqlDatabase db = QSqlDatabase::addDatabase(this->dbQtTypeName(this->type), "default");
    db.setDatabaseName(dbName);
    db.setHostName(dbHost);
    if (dbHost.contains(":"))
    {
        auto parts = dbHost.split(":");
        if (parts.size() > 1 && parts.at(1).toInt() > 0)
        {
            db.setHostName(parts.at(0));
            db.setPort(parts.at(1).toInt());
        }
    }
    db.setUserName(dbUser);
    db.setPassword(dbPasswd);
    if (db.open()) return true;
    qDebug() << db.connectOptions();
    return false;
}

void SqlConnector::close() {
    QSqlDatabase::removeDatabase("default");
}

QList< QString > SqlConnector::tables() {
    QList<QString> result;
    QSqlDatabase db = QSqlDatabase::database("default");
    if (! db.open()) return result;
    foreach (QString tableName, db.tables(QSql::Tables)) {
        QSqlRecord record = db.record(tableName);
        if (record.count() > 0 && !result.contains(tableName)) {
            result.append(tableName);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

QList< QString > SqlConnector::columns(QString tableName) {
    QSqlDatabase db = QSqlDatabase::database("default");
    if (! db.open()) return QList<QString>();
    QSqlRecord record = db.record(tableName);
    int fields = 0;
    QList<QString> result;
    while (fields < record.count()) {
        result.append(record.field(fields).name());
        fields++;
    }
    return result;
}

DataTable* SqlConnector::createDataTable(QString tableName) {
    DataTable * dt = new DataTable(tableName);
    foreach (QString columnName, this->columns(tableName)) {
        dt->appendColumn(columnName);
    }
    return dt;
}

QList< SqlConnector::Type > SqlConnector::availableDrivers() {
    QList<Type> result;
    QList<QString> qtDrivers = QSqlDatabase::drivers();
    if (qtDrivers.contains("QDB2")) result.append(SqlConnector::DB2);
    if (qtDrivers.contains("QMYSQL")) result.append(SqlConnector::MYSQL);
    if (qtDrivers.contains("QMARIADB")) result.append(SqlConnector::MARIADB);
    if (qtDrivers.contains("QPSQL")) result.append(SqlConnector::PSQL);
    // Do not connect to SQLite until connect dialog is able to handle this.
    //if (qtDrivers.contains("QSQLITE")) result.append(SqlConnector::SQLITE);
    //if (qtDrivers.contains("QSQLITE2")) result.append(SqlConnector::SQLITE2);
    return result;
}
