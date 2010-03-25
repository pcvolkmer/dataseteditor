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

#ifndef ELEMENTNAMEDIALOG_H
#define ELEMENTNAMEDIALOG_H

#include <QtCore>
#include <QDialog>
#include "ui_elementNameDialog.h"

class ElementNameDialog : public QDialog, private Ui::ElementNameDialog {
    Q_OBJECT

public:
    static QString getCreatedElementName();
    static QString getRenamedElementName();

    enum DialogElement {
        DIALOG_TITLE,
        DIALOG_TEXT,
        DIALOG_ACCEPT_LABEL
    };

public slots:

protected:

protected slots:
    void on_okButton_clicked();
    void on_abortButton_clicked();

private:
    ElementNameDialog ( QMap<DialogElement,QString> content , QString * elementName, QWidget* parent = 0, Qt::WFlags fl = 0 );
    ~ElementNameDialog();
    void setContents ( QMap<DialogElement,QString> content );

    QString * _elementName;
};

#endif
