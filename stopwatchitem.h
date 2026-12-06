/**
 * @file stopwatchitem.h
 * @brief 单个秒表的状态模型（与界面解耦，供秒表页与小窗共享）。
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
#ifndef STOPWATCHITEM_H
#define STOPWATCHITEM_H

#include <QElapsedTimer>
#include <QList>
#include <QObject>

class StopwatchItem : public QObject {
    Q_OBJECT
public:
    explicit StopwatchItem(QObject *parent = nullptr);

    qint64 elapsedMs() const;
    bool isRunning() const { return m_running; }
    bool hasStarted() const { return m_running || m_accumMs > 0; }
    const QList<qint64> &laps() const { return m_laps; }

    void startOrPause();
    void reset();
    void recordLap();
    /// 由 StopwatchManager 的统一节拍调用，驱动界面刷新。
    void tick();

signals:
    void changed();

private:
    qint64 m_accumMs = 0;
    QElapsedTimer m_clock;
    bool m_running = false;
    QList<qint64> m_laps;
};

#endif // STOPWATCHITEM_H
