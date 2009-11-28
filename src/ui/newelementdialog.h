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

#ifndef NEWELEMENTDIALOG_H
#define NEWELEMENTDIALOG_H

#include <QtCore>
#include <QDialog>
#include "ui_newElementDialog.h"

class NewElementDialog : public QDialog, private Ui::NewElementDialog {
    Q_OBJECT

public:
    static QString getNewElementName();

public slots:

protected:

protected slots:
    void on_createButton_clicked();
    void on_abortButton_clicked();

private:
    NewElementDialog(QString * elementName, QWidget* parent = 0, Qt::WFlags fl = 0 );
    ~NewElementDialog();

    QString * _elementName;
};

#endif

