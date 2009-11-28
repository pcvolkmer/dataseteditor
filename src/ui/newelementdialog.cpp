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

#include "newelementdialog.h"

NewElementDialog::NewElementDialog(QString * elementName, QWidget* parent, Qt::WFlags fl)
        : QDialog( parent, fl ), Ui::NewElementDialog() {
    setupUi(this);
    this->_elementName = elementName;
}

NewElementDialog::~NewElementDialog() {
}

QString NewElementDialog::getNewElementName() {
    QString * elementName = new QString();
    NewElementDialog dlg(elementName);
    dlg.exec();

    QString result = *elementName;
    delete elementName;
    return result;
}

void NewElementDialog::on_createButton_clicked() {
    this->_elementName->append(this->nameEdit->text());
    this->close();
}

void NewElementDialog::on_abortButton_clicked() {
    this->close();
}
