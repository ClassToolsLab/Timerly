/**
 * @file stopwatchitem.cpp
 * @brief 秒表状态模型实现。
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
#include "stopwatchitem.h"

StopwatchItem::StopwatchItem(QObject *parent) : QObject(parent) {}

qint64 StopwatchItem::elapsedMs() const {
    return m_accumMs + (m_running ? m_clock.elapsed() : 0);
}

void StopwatchItem::startOrPause() {
    if (m_running) {
        m_accumMs = elapsedMs();
        m_running = false;
    } else {
        m_clock.start();
        m_running = true;
    }
    emit changed();
}

void StopwatchItem::reset() {
    m_accumMs = 0;
    m_running = false;
    m_laps.clear();
    emit changed();
}

void StopwatchItem::recordLap() {
    const qint64 total = elapsedMs();
    if (!m_running && total <= 0)
        return;
    m_laps.append(total);
    emit changed();
}

void StopwatchItem::tick() {
    if (m_running)
        emit changed();
}
