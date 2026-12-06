/**
 * @file timermanager.cpp
 * @brief 计时器集合实现：单个 100ms 节拍驱动全部计时器。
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
#include "timermanager.h"

#include "timeritem.h"

#include <QTimer>

TimerManager::TimerManager(QObject *parent) : QObject(parent) {
    m_tick = new QTimer(this);
    m_tick->setInterval(100);
    connect(m_tick, &QTimer::timeout, this, &TimerManager::onTick);
    m_tick->start();

    m_items.append(new TimerItem(5 * 60 * 1000, this));
}

TimerItem *TimerManager::addTimer(qint64 totalMs) {
    if (!canAdd())
        return nullptr;
    auto *item = new TimerItem(totalMs, this);
    m_items.append(item);
    emit itemsChanged();
    return item;
}

void TimerManager::removeTimer(TimerItem *item) {
    if (!item || m_items.size() <= 1)
        return;
    if (!m_items.removeOne(item))
        return;
    item->deleteLater();
    emit itemsChanged();
}

void TimerManager::onTick() {
    // 结束信号可能在槽里改动集合，先复制一份再遍历。
    const QList<TimerItem *> snapshot = m_items;
    for (TimerItem *item : snapshot) {
        if (item->advance())
            emit timerFinished(item);
    }
}
