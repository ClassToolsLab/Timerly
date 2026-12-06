/**
 * @file timerprojectionwindow.h
 * @brief 计时器投屏窗口：全屏黑底、大字号显示全部计时器，适合课堂投屏。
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
#ifndef TIMERPROJECTIONWINDOW_H
#define TIMERPROJECTIONWINDOW_H

#include <QDialog>
#include <QList>

class QGridLayout;
class QLabel;
class TimerItem;
class TimerManager;

class TimerProjectionWindow : public QDialog {
    Q_OBJECT
public:
    explicit TimerProjectionWindow(TimerManager *manager,
                                   QWidget *parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;

private:
    struct Entry {
        QLabel *time = nullptr;
        TimerItem *item = nullptr;
    };

    void rebuild();
    void refresh();

    TimerManager *m_manager = nullptr;
    QGridLayout *m_grid = nullptr;
    QList<Entry> m_entries;
    int m_fontPx = 200;
};

#endif // TIMERPROJECTIONWINDOW_H
