/**
 * @file clockpage.h
 * @brief 时钟页：大字显示当前本地时间与日期，每秒刷新。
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
#ifndef CLOCKPAGE_H
#define CLOCKPAGE_H

#include <QWidget>

class QLabel;
class QTimer;

class ClockPage : public QWidget {
    Q_OBJECT
public:
    explicit ClockPage(QWidget *parent = nullptr);

private:
    void updateClock();

    QLabel *m_timeLabel = nullptr;
    QLabel *m_dateLabel = nullptr;
    QTimer *m_timer = nullptr;
};

#endif // CLOCKPAGE_H
