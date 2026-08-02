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

#include "databaseconnectdialog.h"
DatabaseConnectDialog::DatabaseConnectDialog(
    QList< QString > * settings,
    QWidget* parent
) : QDialog(parent), Ui::DatabaseConnectDialog() {
    setupUi(this);
    
    this->_settings = settings;
    if (this->_settings->empty()) {
        return;
    }
    foreach(SqlConnector::Type driver, SqlConnector::availableDrivers()) {
        this->driverType->addItem(this->dbDriverName(driver));
    }
    this->dbName->setText(this->_settings->at(0));
    this->dbHost->setText(this->_settings->at(1));
    this->driverType->setCurrentIndex(
        this->driverType->findText(
            this->dbDriverName((SqlConnector::Type)this->_settings->at(2).toInt())
        )
    );
    this->_settings->clear();
}

void DatabaseConnectDialog::on_connectButton_clicked() {
    this->_settings->append(this->dbName->text());
    this->_settings->append(this->dbHost->text());
    this->_settings->append(
        QString::number(
            this->dbDriverType(
                this->driverType->currentText()),
            10
        )
    );
    this->_settings->append(this->saveSettings->isChecked()?"TRUE":"FALSE");
    this->_settings->append(this->dbUser->text());
    this->_settings->append(this->dbPassword->text());
    this->close();
}

QString DatabaseConnectDialog::dbDriverName(SqlConnector::Type type) {
    switch (type) {
    case SqlConnector::DB2:
        return "IBM DB2";
        break;
    case SqlConnector::MYSQL:
        return "MySQL 5.0 or greater";
        break;
    case SqlConnector::MARIADB:
        return "MariaDB";
        break;
    case SqlConnector::PSQL:
        return "PostgreSQL 8.0 or greater";
        break;
    case SqlConnector::SQLITE:
        return "SQLite 3 or greater";
        break;
    case SqlConnector::SQLITE2:
        return "SQLite 2";
        break;
    }
}

SqlConnector::Type DatabaseConnectDialog::dbDriverType(QString itemText) {
    if (itemText == "IBM DB2") return SqlConnector::DB2;
    if (itemText == "MySQL 5.0 or greater") return SqlConnector::MYSQL;
    if (itemText == "MariaDB") return SqlConnector::MARIADB;
    if (itemText == "PostgreSQL 8.0 or greater") return SqlConnector::PSQL;
    if (itemText == "SQLite 3 or greater") return SqlConnector::SQLITE;
    if (itemText == "SQLite 2") return SqlConnector::SQLITE2;
}
