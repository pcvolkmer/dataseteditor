/***************************************************************************
 *   Copyright (C) 2010  Paul-Christian Volkmer
 *   pcvolkmer@users.sourceforge.net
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

#include "xmlsyntaxhighlighter.h"

XmlSyntaxHighlighter::XmlSyntaxHighlighter(QTextDocument * parent) : QSyntaxHighlighter(parent) {
}

void XmlSyntaxHighlighter::highlightBlock(const QString & text) {
    this->highlight(text, "<[^>]+>", Qt::blue);
    this->highlight(text, "<\\?xml", Qt::darkYellow);
    this->highlight(text, "\\?>", Qt::darkYellow);
    this->highlight(text, "\\b[a-zA-Z]+=", Qt::darkGreen);
    this->highlight(text, "\"[^\"]+\"", Qt::darkRed);
    this->highlight(text, "<null/>", Qt::red);
}

void XmlSyntaxHighlighter::highlight(QString text, QString expression, QBrush color, int weight ) {
    QTextCharFormat xmlTagFormat;
    xmlTagFormat.setFontWeight(weight);
    xmlTagFormat.setForeground(color);

    QRegExp xmlTagExpression(expression);
    int index = text.indexOf(xmlTagExpression);
    while (index >= 0) {
        int length = xmlTagExpression.matchedLength();
        this->setFormat(index, length, xmlTagFormat);
        index = text.indexOf(xmlTagExpression, index+length);
    }
}


