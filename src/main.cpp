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

#include <QApplication>
#include <QtGui>

#include "ui/mainwindow.h"

int main ( int argc, char *argv[] ) {
    QApplication app ( argc, argv );
    
    Q_INIT_RESOURCE(resources);
    Q_INIT_RESOURCE(schema);
    
    MainWindow mainWindow;
    mainWindow.show();
    if (argc >= 2) {
        mainWindow.openFile(argv[1]);
    }
    return app.exec();
}
