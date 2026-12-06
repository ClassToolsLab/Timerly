/**
 * @file timeritem.h
 * @brief 单个倒计时计时器的状态模型（与界面解耦，供主页面与小窗共享）。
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
#ifndef TIMERITEM_H
#define TIMERITEM_H

#include <QElapsedTimer>
#include <QObject>

class TimerItem : public QObject {
    Q_OBJECT
public:
    enum class State { Idle, Running, Paused, Finished };

    explicit TimerItem(qint64 totalMs = 5 * 60 * 1000,
                       QObject *parent = nullptr);

    qint64 totalMs() const { return m_totalMs; }
    /// 当前剩余毫秒数；运行中按已流逝时间实时换算。
    qint64 remainingMs() const;
    State state() const { return m_state; }
    bool isRunning() const { return m_state == State::Running; }

    /// 重新设定时长并回到「未开始」。
    void setDuration(qint64 totalMs);
    /// 在当前时长上增减（可为负）；运行中会同步平移剩余时间。
    void adjustDuration(qint64 deltaMs);
    void startOrPause();
    void reset();

    /// 由 TimerManager 的统一节拍调用；返回 true 表示本次刚刚结束。
    bool advance();

signals:
    void changed();

private:
    qint64 m_totalMs = 5 * 60 * 1000;
    /// 最近一次开始/暂停时的剩余毫秒数。
    qint64 m_baseRemainingMs = 5 * 60 * 1000;
    /// 暂停状态下保留的剩余毫秒数。
    qint64 m_remainingMs = 5 * 60 * 1000;
    State m_state = State::Idle;
    QElapsedTimer m_clock;
};

#endif // TIMERITEM_H
