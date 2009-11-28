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

#include "mainwindow.h"

MainWindow::MainWindow(QWidget* parent, Qt::WFlags fl)
        : QMainWindow( parent, fl ), Ui::MainWindow() {
    setupUi(this);

    connect(
        this->treeWidget,
        SIGNAL(itemClicked(QTreeWidgetItem *, int)),
        this,
        SLOT(onTableSelect(QTreeWidgetItem *, int))
    );

    this->ds = new DataSet();
}

MainWindow::~MainWindow() {
    delete ds;
}

void MainWindow::updateTreeWidget() {
    this->treeWidget->clear();

    QList<QString> names = ds->tableNames();

    QTreeWidgetItem * top = new QTreeWidgetItem();
    top->setText(0,"dataset");
    top->setIcon(0,QIcon(":/images/images/16x16/application-xml.png"));
    this->treeWidget->insertTopLevelItem(0,top);

    foreach (QString name, names) {
        QTreeWidgetItem * i = new QTreeWidgetItem(0);
        i->setText(0,name);
        i->setIcon(0,QIcon(":/images/images/16x16/application-vnd.sun.xml.calc.png"));
        top->addChild(i);
    }

    this->treeWidget->expandAll();
}

void MainWindow::onTableSelect(QTreeWidgetItem * item, int column) {
    if (! this->ds->isTable(item->text(column))) {
        this->tablesToolBar->setEnabled(false);
        this->_activeTableName.clear();
        this->actionRemoveTable->setEnabled(false);
        return;
    }
    this->tableView->setModel( this->ds->table( item->text(column) )->model());
    this->tablesToolBar->setEnabled(true);
    this->_activeTableName = item->text(column);
    this->actionRemoveTable->setEnabled(true);
}

void MainWindow::on_actionLoad_triggered() {
    QString filename = QFileDialog::getOpenFileName(this,
                       tr("Open Dataset"),
                       "./",
                       tr("XML Dataset (*.xml);;All Files (*.*)"));

    if (filename.isEmpty()) return;

    QFile file(filename);
    file.open(QIODevice::ReadOnly);
    XmlReader xml(file.readAll());
    file.close();
    this->tableView->clearSpans();
    try {
        delete ds;
        ds = xml.parse();
        this->updateTreeWidget();
    } catch (XmlReaderException e) {
        QMessageBox::warning(0,"File-Error","Unable to parse file!");
        return;
    }
}

void MainWindow::on_actionSave_triggered() {
    QString filename = QFileDialog::getSaveFileName(this,
                       tr("Save Dataset"),
                       "./",
                       tr("XML Dataset (*.xml)"));

    QFile file(filename);
    file.open(QIODevice::WriteOnly);
    file.write(this->ds->xml());
    file.close();
}

void MainWindow::on_actionInsertTable_triggered() {
    QString tableName = NewElementDialog::getNewElementName();
    if (! tableName.isEmpty()) {
        this->ds->add(new DataTable(tableName));
        this->updateTreeWidget();
    }
}

void MainWindow::on_actionRemoveTable_triggered() {
    if (! this->ds->isTable(this->_activeTableName)) return;
    this->ds->remove(this->ds->table(this->_activeTableName));

    this->tablesToolBar->setEnabled(false);
    this->actionRemoveTable->setEnabled(false);
    this->updateTreeWidget();
}

void MainWindow::on_actionTableSelect_triggered(bool active) {
    if (active) {
        this->treeWidget->setVisible(true);
    } else {
        this->treeWidget->setVisible(false);
    }
}

void MainWindow::on_actionDeleteColumn_triggered() {
    if (! this->ds->isTable(this->_activeTableName)) return;

    int column = this->tableView->currentIndex().column();
    this->ds->table(this->_activeTableName)->deleteColumn(column);
}

void MainWindow::on_actionInsertColumn_triggered() {
    QString columnName = NewElementDialog::getNewElementName();
    if ((! this->ds->isTable(this->_activeTableName))||(columnName.isEmpty()))
        return;

    int column = this->tableView->currentIndex().column();
    if (column == -1) {
        this->ds->table(this->_activeTableName)->appendColumn(columnName);
        return;
    }
    this->ds->table(this->_activeTableName)->insertColumn(columnName,column);
}

void MainWindow::on_actionDeleteRow_triggered() {
    if (! this->ds->isTable(this->_activeTableName)) return;

    int row = this->tableView->currentIndex().row();
    this->ds->table(this->_activeTableName)->deleteRow(row);
}

void MainWindow::on_actionInsertRow_triggered() {
    if (! this->ds->isTable(this->_activeTableName)) return;

    int row = (this->tableView->currentIndex().row());
    QList<QString> values;
    if (row == -1) {
        this->ds->table(this->_activeTableName)->appendRow(values);
        return;
    }
    this->ds->table(this->_activeTableName)->insertRow(values,row);
}

void MainWindow::on_actionAbout_triggered() {
    InfoDialog infoDialog;
    infoDialog.exec();
}
