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

    connect(this->treeWidget, SIGNAL(itemClicked(QTreeWidgetItem *, int)), this, SLOT(onTableSelect(QTreeWidgetItem *, int)));
    this->ds = new DataSet();
}

MainWindow::~MainWindow() {
}

void MainWindow::onTableSelect(QTreeWidgetItem * item, int column) {
    if (! this->ds->isTable(item->text(column))) return;
    this->tableView->setModel( this->ds->table( item->text(column) )->model());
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
    this->treeWidget->clear();
    this->tableView->clearSpans();
    try {
        ds = xml.parse();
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

void MainWindow::on_actionTableSelect_triggered(bool active) {
    if (active) {
        this->treeWidget->setVisible(true);
    } else {
        this->treeWidget->setVisible(false);
    }

}
