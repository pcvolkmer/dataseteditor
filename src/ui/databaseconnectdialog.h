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

#ifndef DATABASECONNECTDIALOG_H
#define DATABASECONNECTDIALOG_H

#include <QtGui>
#include "ui_databaseConnectDialog.h"
#include "sqlconnector.h"

class DatabaseConnectDialog : public QDialog, private Ui::DatabaseConnectDialog {
    Q_OBJECT

public:
    DatabaseConnectDialog ( QList<QString> * settings,  QWidget* parent = 0, Qt::WFlags fl = 0 );
    ~DatabaseConnectDialog() {}

private:
    QList<QString> * _settings;
    QString dbDriverName(SqlConnector::Type type);
    SqlConnector::Type dbDriverType(QString itemText);

private slots:
    void on_connectButton_clicked();
};

#endif
