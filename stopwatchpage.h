/**
 * @file stopwatchpage.h
 * @brief 秒表页：最多 4 个独立秒表，2x2 卡片布局。
 *
 * @author ClassToolsLab
 *
 * Copyright 2025-2026 ClassToolsLab
 *
 * This file is part of ClassSuite.
 *
 * ClassSuite is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * ClassSuite is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with ClassSuite. If not, see <https://www.gnu.org/licenses/>.
 */
#ifndef STOPWATCHPAGE_H
#define STOPWATCHPAGE_H

#include <QList>
#include <QWidget>

class QGridLayout;
class QPushButton;
class StopwatchManager;

class StopwatchPage : public QWidget {
    Q_OBJECT
public:
    explicit StopwatchPage(StopwatchManager *manager, QWidget *parent = nullptr);

private:
    void rebuildCards();

    StopwatchManager *m_manager = nullptr;
    QWidget *m_gridHost = nullptr;
    QGridLayout *m_grid = nullptr;
    QPushButton *m_addButton = nullptr;
    QList<QWidget *> m_cards;
};

#endif // STOPWATCHPAGE_H
