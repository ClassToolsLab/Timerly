/**
 * @file stopwatchmanager.cpp
 * @brief 多个秒表的集合与统一节拍实现。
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
#include "stopwatchmanager.h"

#include "stopwatchitem.h"

#include <QTimer>

#include <utility>

StopwatchManager::StopwatchManager(QObject *parent) : QObject(parent) {
    m_tick = new QTimer(this);
    m_tick->setInterval(30);
    connect(m_tick, &QTimer::timeout, this, [this]() {
        for (StopwatchItem *item : std::as_const(m_items))
            item->tick();
    });
    addStopwatch();
}

bool StopwatchManager::anyRunning() const {
    for (StopwatchItem *item : m_items) {
        if (item->isRunning())
            return true;
    }
    return false;
}

StopwatchItem *StopwatchManager::addStopwatch() {
    if (!canAdd())
        return nullptr;

    auto *item = new StopwatchItem(this);
    m_items.append(item);
    connect(item, &StopwatchItem::changed, this, &StopwatchManager::syncTick);
    emit itemsChanged();
    return item;
}

void StopwatchManager::removeStopwatch(StopwatchItem *item) {
    if (!item || m_items.size() <= 1)
        return;
    m_items.removeAll(item);
    item->deleteLater();
    syncTick();
    emit itemsChanged();
}

void StopwatchManager::syncTick() {
    if (anyRunning()) {
        if (!m_tick->isActive())
            m_tick->start();
    } else {
        m_tick->stop();
    }
}
