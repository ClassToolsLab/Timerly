/**
 * @file timeritem.cpp
 * @brief 倒计时计时器状态模型实现。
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
#include "timeritem.h"

#include <algorithm>

TimerItem::TimerItem(qint64 totalMs, QObject *parent)
    : QObject(parent), m_totalMs(std::max<qint64>(1000, totalMs)),
      m_baseRemainingMs(m_totalMs), m_remainingMs(m_totalMs) {}

qint64 TimerItem::remainingMs() const {
    if (m_state != State::Running)
        return m_remainingMs;
    return std::max<qint64>(0, m_baseRemainingMs - m_clock.elapsed());
}

void TimerItem::setDuration(qint64 totalMs) {
    m_totalMs = std::max<qint64>(1000, totalMs);
    m_baseRemainingMs = m_totalMs;
    m_remainingMs = m_totalMs;
    m_state = State::Idle;
    emit changed();
}

void TimerItem::adjustDuration(qint64 deltaMs) {
    const qint64 newTotal = std::max<qint64>(1000, m_totalMs + deltaMs);
    const qint64 applied = newTotal - m_totalMs;
    if (applied == 0)
        return;

    m_totalMs = newTotal;
    if (m_state == State::Running) {
        // 运行中：保持已流逝时间不变，把增减量叠加到剩余时间上。
        m_baseRemainingMs =
            std::clamp<qint64>(m_baseRemainingMs + applied, 0, newTotal);
        m_clock.restart();
    } else if (m_state == State::Paused) {
        m_remainingMs = std::clamp<qint64>(m_remainingMs + applied, 0, newTotal);
        m_baseRemainingMs = m_remainingMs;
    } else {
        // 未开始 / 已结束：按新时长回到未开始。
        m_state = State::Idle;
        m_remainingMs = newTotal;
        m_baseRemainingMs = newTotal;
    }
    emit changed();
}

void TimerItem::startOrPause() {
    if (m_state == State::Running) {
        m_remainingMs = remainingMs();
        m_state = State::Paused;
        emit changed();
        return;
    }

    // 已结束或尚未开始时，从完整时长重新计时。
    if (m_state == State::Finished || m_remainingMs <= 0) {
        m_remainingMs = m_totalMs;
    }
    m_baseRemainingMs = m_remainingMs;
    m_clock.start();
    m_state = State::Running;
    emit changed();
}

void TimerItem::reset() {
    m_baseRemainingMs = m_totalMs;
    m_remainingMs = m_totalMs;
    m_state = State::Idle;
    emit changed();
}

bool TimerItem::advance() {
    if (m_state != State::Running)
        return false;

    m_remainingMs = remainingMs();
    if (m_remainingMs <= 0) {
        m_remainingMs = 0;
        m_baseRemainingMs = 0;
        m_state = State::Finished;
        emit changed();
        return true;
    }
    emit changed();
    return false;
}
