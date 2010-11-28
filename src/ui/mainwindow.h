/***************************************************************************
 *   Copyright (C) 2010 by Paul-Christian Volkmer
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
#include <XmlDataSet>
#include "ui_mainWindow.h"
#include "elementnamedialog.h"
#include "infodialog.h"
#include "sqlconnector.h"
#include "databaseconnectdialog.h"
#include "xmlsyntaxhighlighter.h"

class MainWindow : public QMainWindow, private Ui::MainWindow {
    Q_OBJECT

public:
    MainWindow ( QWidget* parent = 0, Qt::WFlags fl = 0 );
    ~MainWindow();

    void openFile(QString fileName);

protected slots:
    void on_treeWidget_itemClicked ( QTreeWidgetItem * item, int column );
    void on_tableView_pressed();
    void on_tableNameButton_clicked();
    void on_plainXmlEdit_textChanged();
    void on_actionLoad_triggered();
    void on_actionSave_triggered();
    void on_actionSaveAs_triggered();
    void on_actionExportFlatXML_triggered();
    void on_actionImportFlatXML_triggered();
    void on_actionInsertTable_triggered();
    void on_actionRemoveTable_triggered();
    void on_actionTableSelect_triggered ( bool active );
    void on_actionDeleteColumn_triggered();
    void on_actionEditColumn_triggered();
    void on_actionInsertColumnLeft_triggered();
    void on_actionInsertColumnRight_triggered();
    void on_actionDeleteRow_triggered();
    void on_actionInsertRowAbove_triggered();
    void on_actionInsertRowUnder_triggered();
    void on_actionAbout_triggered();
    void on_actionQuit_triggered();
    void on_tabWidget_currentChanged(int index);
    void on_actionConnectToDatabase_triggered();
    void onDbTablesComboBox_currentIndexChanged(QString);

private:
    enum WindowState {
        GUI_MODE,
        TEXTUAL_MODE
    };

    DataSet * _ds;
    QString _activeTableName;
    QAbstractItemModel * _emptyModel;
    bool _datasetChanged;
    XmlSyntaxHighlighter * _highlighter;
    QSettings * _settings;
    QString * _actualFileName;
    QList<QString> * _dbSettings;
    QComboBox * _dbTablesComboBox;

    void updateTreeWidget();
    void updateTableToolBar();
    void setTableSelected ( bool selected );
    void setWindowState( WindowState state );
    void closeEvent( QCloseEvent * event );
    QByteArray windowGeometrySettings();
    void readDbSettings();
};

#endif
