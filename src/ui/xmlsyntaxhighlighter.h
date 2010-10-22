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

#ifndef XMLSYNTAXHIGHLIGHTER_H
#define XMLSYNTAXHIGHLIGHTER_H

#include <QtGui>

/** Extending QSyntaxHighlighter this class is a buildin syntaxhighlighter for
 * the textual edit mode of DataSetEditor.
 * @brief This class provides a dataset syntax highlighter.
 */
class XmlSyntaxHighlighter : public QSyntaxHighlighter {
    Q_OBJECT

public:
    XmlSyntaxHighlighter(QTextDocument * parent = 0);
protected:
    void highlightBlock(const QString & text);
private:
    void highlight(QString text, QString expression, QBrush color, int weight = QFont::Normal);
};

#endif
