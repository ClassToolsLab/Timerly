/**
 * @file stopwatchmanager.h
 * @brief 多个秒表的集合与统一节拍。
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
#ifndef STOPWATCHMANAGER_H
#define STOPWATCHMANAGER_H

#include <QList>
#include <QObject>

class QTimer;
class StopwatchItem;

class StopwatchManager : public QObject {
    Q_OBJECT
public:
    static constexpr int kMaxStopwatches = 4;

    explicit StopwatchManager(QObject *parent = nullptr);

    QList<StopwatchItem *> items() const { return m_items; }
    bool canAdd() const { return m_items.size() < kMaxStopwatches; }
    bool anyRunning() const;

    StopwatchItem *addStopwatch();
    void removeStopwatch(StopwatchItem *item);

signals:
    void itemsChanged();

private:
    void syncTick();

    QList<StopwatchItem *> m_items;
    QTimer *m_tick = nullptr;
};

#endif // STOPWATCHMANAGER_H
