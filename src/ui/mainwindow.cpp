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

#include "mainwindow.h"

MainWindow::MainWindow ( QWidget* parent, Qt::WFlags fl )
        : QMainWindow ( parent, fl ), Ui::MainWindow() {
    setupUi ( this );
    this->_emptyModel = new QStandardItemModel();
    this->_ds = new DataSet();
    this->_settings = new QSettings("DataSetEditor","DataSetEditor");
    this->_actualFileName = new QString();
    this->_highlighter = new XmlSyntaxHighlighter(this->plainXmlEdit->document());
    this->restoreGeometry(this->windowGeometrySettings());

    this->tableView->setContextMenuPolicy(Qt::NoContextMenu);
    foreach (QAction * action, this->tablesToolBar->actions()) {
        this->tableView->addAction(action);
    }

    this->readDbSettings();

    this->_dbTablesComboBox = new QComboBox();
    this->_dbTablesComboBox->addItem("Select table to add ...");
    this->_dbTablesComboBox->setEnabled(false);
    connect(
        _dbTablesComboBox,
        SIGNAL(currentIndexChanged(QString)),
        this,
        SLOT(onDbTablesComboBox_currentIndexChanged(QString))
    );
    this->_dbTablesComboBox->setMinimumWidth(200);
    this->dbConnectorToolBar->addWidget(this->_dbTablesComboBox);
}

MainWindow::~MainWindow() {
    delete this->_emptyModel;
    delete this->_ds;
    delete this->_settings;
    delete this->_highlighter;
    delete this->_dbSettings;
    SqlConnector::destroy();
}

void MainWindow::openFile(QString fileName) {
    if ( fileName.isEmpty() ) return;
    this->tableView->clearSpans();
    try {
        delete this->_ds;
        this->_ds = XmlReader::readFromFile ( fileName );
        this->updateTreeWidget();
        this->_settings->setValue("lastLoadedFile",fileName);
        this->_actualFileName->clear();
        this->_actualFileName->insert(0,fileName);
        this->_datasetChanged = false;
    } catch ( XmlReaderException e ) {
        QMessageBox::warning ( 0,"File-Error","Unable to parse file" );
        this->_ds = new DataSet();
        QFile file(fileName);
        if (file.open(QIODevice::ReadOnly)) {
            this->tabWidget->setCurrentIndex(1);
            this->plainXmlEdit->setText(file.readAll());
            file.close();
        }
        return;
    }
    this->plainXmlEdit->setText( XmlWriter::toString(this->_ds) );
}

void MainWindow::updateTreeWidget() {
    this->treeWidget->clear();
    QList<QString> names = this->_ds->tableNames();
    QTreeWidgetItem * top = new QTreeWidgetItem();
    top->setText ( 0,"dataset" );
    top->setIcon ( 0,QIcon ( ":/images/images/16x16/application-xml.png" ) );
    this->treeWidget->insertTopLevelItem ( 0,top );
    foreach ( QString name, names ) {
        QTreeWidgetItem * i = new QTreeWidgetItem ( 0 );
        i->setText ( 0,name );
        i->setIcon ( 0,QIcon ( ":/images/images/16x16/application-vnd.sun.xml.calc.png" ) );
        top->addChild ( i );
    }
    this->treeWidget->expandAll();
}

void MainWindow::updateTableToolBar() {
    if ( this->_ds->isTable ( this->_activeTableName ) ) {
        if (
            ( this->tableView->currentIndex().column() == -1 )
            && ( this->tableView->currentIndex().row() == -1 )
        ) {
            this->actionDeleteColumn->setEnabled ( false );
            this->actionEditColumn->setEnabled ( false );
            this->actionDeleteRow->setEnabled ( false );
            return;
        }
        this->actionDeleteColumn->setEnabled ( true );
        this->actionEditColumn->setEnabled ( true );
        this->actionDeleteRow->setEnabled ( true );
    }
}

void MainWindow::setTableSelected ( bool selected ) {
    this->tablesToolBar->setEnabled ( selected );
    this->actionRemoveTable->setEnabled ( selected );
    this->tableNameButton->setEnabled ( selected );
    this->tableNameEdit->setEnabled ( selected );
    this->tableView->setContextMenuPolicy(Qt::ActionsContextMenu);
    if ( !selected ) {
        this->tableView->setModel ( this->_emptyModel );
        this->tableView->setContextMenuPolicy(Qt::NoContextMenu);
    }
}

void MainWindow::setWindowState(MainWindow::WindowState state) {
    switch (state) {
    case MainWindow::GUI_MODE:
        this->actionInsertTable->setEnabled(true);
        this->actionTableSelect->setEnabled(true);
        this->actionExportFlatXML->setEnabled(true);
        break;
    case MainWindow::TEXTUAL_MODE:
        this->actionInsertTable->setEnabled(false);
        this->actionTableSelect->setEnabled(false);
        this->actionExportFlatXML->setEnabled(false);
        this->tablesToolBar->setEnabled(false);
        break;
    }
    this->updateTableToolBar();
}

void MainWindow::closeEvent( QCloseEvent * event ) {
    this->_settings->setValue("geometry", this->saveGeometry());
}

QByteArray MainWindow::windowGeometrySettings() {
    return this->_settings->value("geometry").toByteArray();
}

void MainWindow::readDbSettings() {
    this->_dbSettings = new QList<QString>();
    this->_dbSettings->append(this->_settings->value("dbName").toString());
    this->_dbSettings->append(this->_settings->value("dbHost").toString());
    this->_dbSettings->append(this->_settings->value("dbDriver").toString());
}

void MainWindow::on_treeWidget_itemClicked ( QTreeWidgetItem * item, int column ) {
    if ( ! this->_ds->isTable ( item->text ( column ) ) ) {
        this->tableView->setModel ( this->_emptyModel );
        this->setTableSelected ( false );
        this->_activeTableName.clear();
        this->tableNameEdit->clear();
        return;
    }
    this->tableView->setModel ( this->_ds->table ( item->text ( column ) )->model() );
    this->setTableSelected ( true );
    this->_activeTableName = item->text ( column );
    this->tableNameEdit->setText ( _activeTableName );
    this->updateTableToolBar();
}

void MainWindow::on_tableNameButton_clicked() {
    if ( ! this->_ds->isTable ( this->_activeTableName ) ) return;
    QString newTableName = this->tableNameEdit->text();
    this->_ds->table ( this->_activeTableName )->rename ( newTableName );
    this->_datasetChanged = true;
    this->_activeTableName.clear();
    this->tableNameEdit->clear();
    this->setTableSelected ( false );
    this->updateTreeWidget();
}

void MainWindow::on_tableView_pressed() {
    this->updateTableToolBar();
}

void MainWindow::on_actionLoad_triggered() {
    QString fileName = QFileDialog::getOpenFileName ( this,
                       tr ( "Open Dataset" ),
                       "./",
                       tr ( "XML Dataset (*.xml);;All Files (*.*)" ) );
    this->openFile(fileName);
}

void MainWindow::on_actionSave_triggered() {
    int tabIndex = this->tabWidget->currentIndex();
    this->tabWidget->setCurrentIndex(0);
    this->tabWidget->setCurrentIndex(tabIndex);
    QString fileName;
    fileName.append(this->_actualFileName);
    if (this->_actualFileName->isEmpty()) {
        fileName = QFileDialog::getSaveFileName ( this,
                   tr ( "Save Dataset" ),
                   "./",
                   tr ( "XML Dataset (*.xml)" ) );
    }
    if ( fileName.isEmpty() ) return;
    try {
        XmlWriter::saveToFile ( fileName, this->_ds );
    } catch ( XmlWriterException e ) {
        QMessageBox::warning ( 0,"File-Error","Unable to write file" );
        return;
    }
}

void MainWindow::on_actionSaveAs_triggered() {
    int tabIndex = this->tabWidget->currentIndex();
    this->tabWidget->setCurrentIndex(0);
    this->tabWidget->setCurrentIndex(tabIndex);
    QString fileName = QFileDialog::getSaveFileName ( this,
                       tr ( "Save Dataset" ),
                       "./",
                       tr ( "XML Dataset (*.xml)" ) );
    if ( fileName.isEmpty() ) return;
    try {
        XmlWriter::saveToFile ( fileName, this->_ds );
    } catch ( XmlWriterException e ) {
        QMessageBox::warning ( 0,"File-Error","Unable to write file" );
        return;
    }
}

void MainWindow::on_actionExportFlatXML_triggered() {
    QString fileName = QFileDialog::getSaveFileName ( this,
                       tr ( "Save Dataset" ),
                       "./",
                       tr ( "Flat XML Dataset (*.xml)" ) );
    if ( fileName.isEmpty() ) return;
    try {
        FlatXmlWriter::saveToFile ( fileName, this->_ds );
    } catch ( XmlWriterException e ) {
        QMessageBox::warning ( 0,"File-Error","Unable to write file" );
        return;
    }
}

void MainWindow::on_actionImportFlatXML_triggered() {
    QString fileName = QFileDialog::getOpenFileName ( this,
                       tr ( "Open Dataset" ),
                       "./",
                       tr ( "Flat XML Dataset (*.xml);;All Files (*.*)" ) );
    if ( fileName.isEmpty() ) return;
    this->tableView->clearSpans();
    try {
        delete this->_ds;
        this->_ds = FlatXmlReader::readFromFile ( fileName );
        this->updateTreeWidget();
    } catch ( XmlReaderException e ) {
        QMessageBox::warning ( 0,"File-Error","Unable to parse file" );
        this->_ds = new DataSet();
        return;
    }
    this->plainXmlEdit->setText( XmlWriter::toString(this->_ds) );
}

void MainWindow::on_actionInsertTable_triggered() {
    QString tableName = ElementNameDialog::getCreatedElementName();
    if ( ! tableName.isEmpty() ) {
        this->_ds->add ( new DataTable ( tableName ) );
        this->updateTreeWidget();
        this->_datasetChanged = true;
    }
}

void MainWindow::on_actionRemoveTable_triggered() {
    if ( ! this->_ds->isTable ( this->_activeTableName ) ) return;
    this->_ds->remove ( this->_ds->table ( this->_activeTableName ) );
    this->tablesToolBar->setEnabled ( false );
    this->actionRemoveTable->setEnabled ( false );
    this->updateTreeWidget();
    this->tableNameEdit->clear();
    this->setTableSelected ( false );
    this->_datasetChanged = true;
}

void MainWindow::on_actionTableSelect_triggered ( bool active ) {
    if ( active ) {
        this->treeWidget->setVisible ( true );
    } else {
        this->treeWidget->setVisible ( false );
    }
}

void MainWindow::on_actionDeleteColumn_triggered() {
    if ( ! this->_ds->isTable ( this->_activeTableName ) ) return;
    int column = this->tableView->currentIndex().column();
    this->_ds->table ( this->_activeTableName )->deleteColumn ( column );
    this->updateTableToolBar();
    this->_datasetChanged = true;
}

void MainWindow::on_actionEditColumn_triggered() {
    if ( ! this->_ds->isTable ( this->_activeTableName ) ) return;
    int column = this->tableView->currentIndex().column();
    if ( column >= 0 ) {
        QString columnName = ElementNameDialog::getRenamedElementName();
        if ( ! columnName.isEmpty() ) {
            this->_ds->table ( this->_activeTableName )->renameColumn ( columnName, column );
        }
        this->_datasetChanged = true;
    }
}

void MainWindow::on_actionInsertColumnLeft_triggered() {
    QString columnName = ElementNameDialog::getCreatedElementName();
    if ( ( ! this->_ds->isTable ( this->_activeTableName ) ) || ( columnName.isEmpty() ) ) return;
    int column = this->tableView->currentIndex().column();
    if ( column == -1 ) {
        this->_ds->table ( this->_activeTableName )->insertColumn ( columnName, 0, DataTable::INSERT_BEFORE_ACTUAL );
        this->_datasetChanged = true;
        this->updateTableToolBar();
        return;
    }
    this->_ds->table ( this->_activeTableName )->insertColumn ( columnName,column, DataTable::INSERT_BEFORE_ACTUAL );
    this->_datasetChanged = true;
    this->updateTableToolBar();
}

void MainWindow::on_actionInsertColumnRight_triggered() {
    QString columnName = ElementNameDialog::getCreatedElementName();
    if ( ( ! this->_ds->isTable ( this->_activeTableName ) ) || ( columnName.isEmpty() ) ) return;
    int column = this->tableView->currentIndex().column();
    if ( column == -1 ) {
        this->_ds->table ( this->_activeTableName )->appendColumn ( columnName );
        this->_datasetChanged = true;
        this->updateTableToolBar();
        return;
    }
    this->_ds->table ( this->_activeTableName )->insertColumn ( columnName,column, DataTable::INSERT_AFTER_ACTUAL );
    this->_datasetChanged = true;
    this->updateTableToolBar();
}

void MainWindow::on_actionDeleteRow_triggered() {
    if ( ! this->_ds->isTable ( this->_activeTableName ) ) return;
    int row = this->tableView->currentIndex().row();
    this->_ds->table ( this->_activeTableName )->deleteRow ( row );
    this->_datasetChanged = true;
    this->updateTableToolBar();
}

void MainWindow::on_actionInsertRowAbove_triggered() {
    if ( ! this->_ds->isTable ( this->_activeTableName ) ) return;
    int row = ( this->tableView->currentIndex().row() );
    QList<QString> values;
    if ( row == -1 ) {
        this->_ds->table ( this->_activeTableName )->insertRow ( values, 0, DataTable::INSERT_BEFORE_ACTUAL );
        this->_datasetChanged = true;
        this->updateTableToolBar();
        return;
    }
    this->_ds->table ( this->_activeTableName )->insertRow ( values, row, DataTable::INSERT_BEFORE_ACTUAL );
    this->_datasetChanged = true;
    this->updateTableToolBar();
}

void MainWindow::on_actionInsertRowUnder_triggered() {
    if ( ! this->_ds->isTable ( this->_activeTableName ) ) return;
    int row = ( this->tableView->currentIndex().row() );
    QList<QString> values;
    if ( row == -1 ) {
        this->_ds->table ( this->_activeTableName )->appendRow ( values );
        this->_datasetChanged = true;
        this->updateTableToolBar();
        return;
    }
    this->_ds->table ( this->_activeTableName )->insertRow ( values,row, DataTable::INSERT_AFTER_ACTUAL );
    this->_datasetChanged = true;
    this->updateTableToolBar();
}

void MainWindow::on_actionAbout_triggered() {
    InfoDialog infoDialog;
    infoDialog.exec();
}

void MainWindow::on_actionQuit_triggered() {
    this->close();
}

void MainWindow::on_tabWidget_currentChanged(int index) {
    DataSet * oldDs = this->_ds;
    this->setTableSelected(false);
    QString xml = this->plainXmlEdit->toPlainText();
    switch (index) {
    case 0:
        try {
            this->tableView->clearSpans();
            this->_ds = XmlReader::fromString(xml);
            this->updateTreeWidget();
            this->setWindowState(MainWindow::GUI_MODE);
        } catch ( XmlReaderException e ) {
            tabWidget->setCurrentIndex(1);
            QMessageBox::warning ( 0,"Parser-Error","Unable to parse xml!" );
            this->_ds = oldDs;
            this->plainXmlEdit->setText(xml);
            return;
        }
        break;
    case 1:
        this->plainXmlEdit->setText( XmlWriter::toString(this->_ds) );
        this->setWindowState(MainWindow::TEXTUAL_MODE);
        break;
    }
}

void MainWindow::on_plainXmlEdit_textChanged() {
    if (FileValidator::validateXmlDataset(this->plainXmlEdit->toPlainText().toUtf8())) {
        QList<QTextEdit::ExtraSelection> extraSelections;
        this->plainXmlEdit->setExtraSelections(extraSelections);
        return;
    }
    QList<QTextEdit::ExtraSelection> extraSelections;
    QTextEdit::ExtraSelection extraSelection;
    extraSelection.cursor = this->plainXmlEdit->textCursor();
    int errorLine = FileValidator::validateXmlDatasetErrorLine(this->plainXmlEdit->toPlainText().toUtf8());
    extraSelection.cursor.movePosition( QTextCursor::Start );
    for (int i = 0; i < errorLine; i++) {
        extraSelection.cursor.movePosition( QTextCursor::Down );
    }
    extraSelection.cursor.movePosition( QTextCursor::StartOfLine );
    extraSelection.cursor.movePosition( QTextCursor::EndOfLine, QTextCursor::KeepAnchor );
    extraSelection.format.setBackground( QColor::fromRgb(255,220,200) );
    extraSelections.append(extraSelection);
    this->plainXmlEdit->setExtraSelections(extraSelections);
}

void MainWindow::on_actionConnectToDatabase_triggered() {
    DatabaseConnectDialog * dcd = new DatabaseConnectDialog(this->_dbSettings);
    dcd->exec();

    if (this->_dbSettings->empty()) {
        this->readDbSettings();
        return;
    }

    SqlConnector dbConnector = SqlConnector::instance((SqlConnector::Type)this->_dbSettings->at(2).toInt());
    bool connected = dbConnector.connect(
                         this->_dbSettings->at(0),
                         this->_dbSettings->at(1),
                         this->_dbSettings->at(4),
                         this->_dbSettings->at(5)
                     );

    if (!connected) {
        QMessageBox::warning ( 0,"Database-Error","Unable to connect to database" );
        return;
    }

    if (this->_dbSettings->at(3) == "TRUE") {
        this->_settings->setValue("dbName",this->_dbSettings->at(0));
        this->_settings->setValue("dbHost",this->_dbSettings->at(1));
        this->_settings->setValue("dbDriver",this->_dbSettings->at(2));
    }

    this->_dbTablesComboBox->setEnabled(true);

    foreach(QString tabelName, dbConnector.tables()) {
        this->_dbTablesComboBox->addItem(tabelName);
    }
}

void MainWindow::onDbTablesComboBox_currentIndexChanged(QString tableName) {
    this->_ds->add(SqlConnector::instance().createDataTable(tableName));
    this->updateTreeWidget();
}
