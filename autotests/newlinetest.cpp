/*
    Copyright 2015-2016 Harald Sitter <sitter@kde.org>

    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Lesser General Public
    License as published by the Free Software Foundation; either
    version 2.1 of the License, or (at your option) version 3, or any
    later version accepted by the membership of KDE e.V. (or its
    successor approved by the membership of KDE e.V.), which shall
    act as a proxy defined in Section 6 of version 3 of the license.

    This library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Lesser General Public License for more details.

    You should have received a copy of the GNU Lesser General Public
    License along with this library. If not, see <http://www.gnu.org/licenses/>.
*/

#include <QDirIterator>
#include <QObject>
#include <QTest>

#include <algorithm>

#include "testhelpers.h"

class NewlineTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    // Even a single space in an icon name can invalidate the GTK icon cache.
    void test_whitespace()
    {
        QList<QString> brokenFiles;
        QDirIterator it(PROJECT_SOURCE_DIR, QDir::Files | QDir::System, QDirIterator::Subdirectories);
        while (it.hasNext()) {
            it.next();
            const auto name = it.fileName();
            if (std::any_of(name.cbegin(), name.cend(), [](QChar c) { return c.isSpace(); })) {
                brokenFiles << it.filePath();
            }
        }
        failListContent(brokenFiles, QStringLiteral("Found whitespace in file names:\n"));
    }
};

QTEST_GUILESS_MAIN(NewlineTest)

#include "newlinetest.moc"
