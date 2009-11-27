/***************************************************************************
 *   Copyright (C) 2009 by Paul-Christian Volkmer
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

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtGui>
#include "ui_mainWindow.h"
#include "xmlreader.h"
#include "dataset.h"
#include "datatable.h"

class MainWindow : public QMainWindow, private Ui::MainWindow {
    Q_OBJECT

private:
    DataSet * ds;

public:
    MainWindow(QWidget* parent = 0, Qt::WFlags fl = 0 );
    ~MainWindow();
    /*$PUBLIC_FUNCTIONS$*/

public slots:
    /*$PUBLIC_SLOTS$*/

protected:
    /*$PROTECTED_FUNCTIONS$*/

protected slots:
    void onTableSelect(QTreeWidgetItem * item, int column);
    void on_actionLoad_triggered();
    void on_actionSave_triggered();
    void on_actionTableSelect_triggered(bool active);

};

#endif

