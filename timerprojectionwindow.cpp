/**
 * @file timerprojectionwindow.cpp
 * @brief 计时器投屏窗口实现。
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
#include "timerprojectionwindow.h"

#include "timerformat.h"
#include "timeritem.h"
#include "timermanager.h"

#include <QGridLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QMouseEvent>
#include <QVBoxLayout>

TimerProjectionWindow::TimerProjectionWindow(TimerManager *manager,
                                             QWidget *parent)
    : QDialog(parent), m_manager(manager) {
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint |
                   Qt::WindowStaysOnTopHint);
    setWindowTitle(QStringLiteral("计时器投屏"));
    setAttribute(Qt::WA_DeleteOnClose);
    setStyleSheet(QStringLiteral("QDialog{background:#000000;}"));

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(28, 24, 28, 12);
    root->setSpacing(8);

    m_grid = new QGridLayout;
    m_grid->setHorizontalSpacing(32);
    m_grid->setVerticalSpacing(16);
    root->addLayout(m_grid, 1);

    auto *hint = new QLabel(
        QStringLiteral("按 Esc 或双击任意位置退出投屏"), this);
    hint->setAlignment(Qt::AlignHCenter);
    hint->setStyleSheet(QStringLiteral("color:#777777;font-size:16px;"));
    root->addWidget(hint);

    connect(m_manager, &TimerManager::itemsChanged, this,
            &TimerProjectionWindow::rebuild);

    rebuild();
}

void TimerProjectionWindow::rebuild() {
    while (QLayoutItem *item = m_grid->takeAt(0)) {
        if (QWidget *widget = item->widget()) {
            widget->hide();
            widget->deleteLater();
        }
        delete item;
    }
    m_entries.clear();

    const QList<TimerItem *> items = m_manager->items();
    const int count = items.size();
    // 计时器越多，单个字号越小，保证 4 个计时器也能完整显示。
    m_fontPx = count <= 1 ? 260 : (count == 2 ? 200 : 140);

    for (int i = 0; i < count; ++i) {
        auto *box = new QWidget(this);
        auto *layout = new QVBoxLayout(box);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(4);

        auto *caption =
            new QLabel(QStringLiteral("计时器 %1").arg(i + 1), box);
        caption->setAlignment(Qt::AlignHCenter);
        caption->setStyleSheet(
            QStringLiteral("color:#9AA0A6;font-size:22px;"));
        layout->addWidget(caption);

        auto *time = new QLabel(QStringLiteral("--:--"), box);
        time->setAlignment(Qt::AlignCenter);
        layout->addWidget(time, 1);

        m_grid->addWidget(box, count <= 1 ? 0 : i / 2,
                          count <= 1 ? 0 : i % 2);
        m_entries.append({time, items.at(i)});
        connect(items.at(i), &TimerItem::changed, this,
                &TimerProjectionWindow::refresh);
    }

    refresh();
}

void TimerProjectionWindow::refresh() {
    for (const Entry &entry : m_entries) {
        if (!entry.time || !entry.item)
            continue;

        const bool showHours = entry.item->totalMs() >= 60 * 60 * 1000;
        entry.time->setText(
            timerfmt::countdown(entry.item->remainingMs(), showHours));

        QString color;
        switch (entry.item->state()) {
        case TimerItem::State::Running:
            color = QStringLiteral("#FFFFFF");
            break;
        case TimerItem::State::Finished:
            color = QStringLiteral("#FF5A5A");
            break;
        default:
            color = QStringLiteral("#B0B0B0");
            break;
        }
        entry.time->setStyleSheet(
            QStringLiteral("font-family:'Consolas','Courier New',"
                           "'Microsoft YaHei';font-size:%1px;"
                           "font-weight:700;color:%2;")
                .arg(m_fontPx)
                .arg(color));
    }
}

void TimerProjectionWindow::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Escape) {
        close();
        return;
    }
    QDialog::keyPressEvent(event);
}

void TimerProjectionWindow::mouseDoubleClickEvent(QMouseEvent *event) {
    close();
    QDialog::mouseDoubleClickEvent(event);
}
