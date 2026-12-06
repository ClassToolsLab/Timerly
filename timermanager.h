/**
 * @file timermanager.h
 * @brief 计时器集合：统一节拍驱动最多 4 个 TimerItem，供页面与小窗共享。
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
#ifndef TIMERMANAGER_H
#define TIMERMANAGER_H

#include <QList>
#include <QObject>

class QTimer;
class TimerItem;

class TimerManager : public QObject {
    Q_OBJECT
public:
    /// 同时存在的计时器上限（2x2 网格）。
    static constexpr int kMaxTimers = 4;

    explicit TimerManager(QObject *parent = nullptr);

    QList<TimerItem *> items() const { return m_items; }
    bool canAdd() const { return m_items.size() < kMaxTimers; }

    /// 追加一个计时器；达到上限时返回 nullptr。
    TimerItem *addTimer(qint64 totalMs = 5 * 60 * 1000);
    /// 移除计时器；至少保留一个，最后一个不会被移除。
    void removeTimer(TimerItem *item);

signals:
    /// 计时器数量或成员发生变化，视图需要重建。
    void itemsChanged();
    /// 某个计时器刚刚结束。
    void timerFinished(TimerItem *item);

private:
    void onTick();

    QList<TimerItem *> m_items;
    QTimer *m_tick = nullptr;
};

#endif // TIMERMANAGER_H
