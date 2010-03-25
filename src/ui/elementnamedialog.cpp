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

#include "elementnamedialog.h"

ElementNameDialog::ElementNameDialog (
    QMap<DialogElement,QString> content,
    QString * elementName,
    QWidget* parent,
    Qt::WFlags fl
) : QDialog ( parent, fl ), Ui::ElementNameDialog() {
    setupUi ( this );
    this->_elementName = elementName;
    this->setContents ( content );
}

ElementNameDialog::~ElementNameDialog() {
}

void ElementNameDialog::setContents ( QMap<DialogElement,QString> content ) {
    this->setWindowTitle ( content.value ( ElementNameDialog::DIALOG_TITLE ) );
    this->textLabel->setText ( content.value ( ElementNameDialog::DIALOG_TEXT ) );
    this->okButton->setText ( content.value ( ElementNameDialog::DIALOG_ACCEPT_LABEL ) );
}

QString ElementNameDialog::getCreatedElementName() {
    QString * elementName = new QString();
    QMap<DialogElement,QString> contents;
    contents.insert ( ElementNameDialog::DIALOG_TITLE, tr ( "New element" ) );
    contents.insert (
        ElementNameDialog::DIALOG_TEXT,
        tr ( "You wish to add a new element to the dataset.\n" )
        + tr ( "It is recommended to name all new elements you add to a dataset!" )
    );
    contents.insert ( ElementNameDialog::DIALOG_ACCEPT_LABEL, tr ( "Create" ) );
    ElementNameDialog dlg ( contents, elementName );
    dlg.exec();

    QString result = *elementName;
    delete elementName;
    return result;
}

QString ElementNameDialog::getRenamedElementName() {
    QString * elementName = new QString();
    QMap<DialogElement,QString> contents;
    contents.insert ( ElementNameDialog::DIALOG_TITLE, tr ( "Rename element" ) );
    contents.insert (
        ElementNameDialog::DIALOG_TEXT,
        tr ( "You wish to rename an existing element.\n" )
        + tr ( "Please type in the new name!" )
    );
    contents.insert ( ElementNameDialog::DIALOG_ACCEPT_LABEL, tr ( "Rename" ) );
    ElementNameDialog dlg ( contents, elementName );
    dlg.exec();

    QString result = *elementName;
    delete elementName;
    return result;
}

void ElementNameDialog::on_okButton_clicked() {
    this->_elementName->append ( this->nameEdit->text() );
    this->close();
}

void ElementNameDialog::on_abortButton_clicked() {
    this->close();
}
