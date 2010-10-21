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

#ifndef XMLREADER_H
#define XMLREADER_H

#include <QtCore>
#include <QtXml>
#include "dataset.h"
#include "datatable.h"
#include "abstractxmlreader.h"
#include "filevalidator.h"

/**
 * @author Paul-Christian Volkmer <paul-christian.volkmer@mni.fh-giessen.de>
 */
class XmlReader : public AbstractXmlReader {
public:
    XmlReader ( QByteArray data );

    DataSet * parse();
    static DataSet * readFromFile ( QString fileName );
    static DataSet * fromString( QString data );

private:
  class XmlReaderPrivate;
  XmlReaderPrivate * _p;
};

#endif
