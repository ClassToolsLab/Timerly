/**
 * @file stopwatchpage.cpp
 * @brief 多秒表页面实现（2x2 卡片，扁平化，适合大屏触摸）。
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
#include "stopwatchpage.h"

#include "stopwatchitem.h"
#include "stopwatchmanager.h"
#include "timerformat.h"
#include "timerstyle.h"

#include <QDialog>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QStringList>
#include <QTableWidget>
#include <QVBoxLayout>

namespace {
constexpr int kGridSpacing = 14;

// 计次详情：列出每次计次的分段用时与总用时，秒表继续计次时实时追加。
void showLapList(QWidget *parent, StopwatchItem *item) {
    auto *dialog = new QDialog(parent);
    dialog->setAttribute(Qt::WA_DeleteOnClose, true);
    dialog->setWindowTitle(QStringLiteral("计次记录"));
    dialog->resize(360, 420);

    auto *layout = new QVBoxLayout(dialog);
    auto *table = new QTableWidget(dialog);
    table->setColumnCount(3);
    table->setHorizontalHeaderLabels({QStringLiteral("计次"),
                                      QStringLiteral("分段"),
                                      QStringLiteral("总用时")});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    layout->addWidget(table);

    auto rebuild = [table, item]() {
        const QList<qint64> laps = item->laps();
        table->setRowCount(laps.size());
        qint64 previous = 0;
        for (int i = 0; i < laps.size(); ++i) {
            const qint64 total = laps.at(i);
            const QStringList cells{
                QString::number(i + 1),
                timerfmt::stopwatch(total - previous),
                timerfmt::stopwatch(total)};
            for (int column = 0; column < cells.size(); ++column) {
                auto *cell = new QTableWidgetItem(cells.at(column));
                cell->setTextAlignment(Qt::AlignCenter);
                table->setItem(i, column, cell);
            }
            previous = total;
        }
        table->scrollToBottom();
    };
    QObject::connect(item, &StopwatchItem::changed, dialog,
                     [rebuild]() { rebuild(); });
    rebuild();

    dialog->show();
    dialog->raise();
}
} // namespace

StopwatchPage::StopwatchPage(StopwatchManager *manager, QWidget *parent)
    : QWidget(parent), m_manager(manager) {
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(28, 20, 28, 20);
    root->setSpacing(12);

    auto *titleRow = new QHBoxLayout;
    titleRow->setContentsMargins(0, 0, 0, 0);
    titleRow->setSpacing(10);
    auto *title = new QLabel(QStringLiteral("秒表"), this);
    title->setStyleSheet(QStringLiteral("font-size:20px;font-weight:600;"));
    titleRow->addWidget(title);
    auto *hint = new QLabel(QStringLiteral("可同时运行多个秒表"), this);
    hint->setStyleSheet(QStringLiteral("color:#5A6472;font-size:13px;"));
    titleRow->addWidget(hint);
    titleRow->addStretch(1);

    m_addButton = new QPushButton(QStringLiteral("添加秒表"), this);
    m_addButton->setObjectName(QStringLiteral("primaryButton"));
    m_addButton->setFixedHeight(40);
    m_addButton->setMinimumWidth(112);
    m_addButton->setStyleSheet(QStringLiteral("QPushButton{font-size:14px;}"));
    m_addButton->setCursor(Qt::PointingHandCursor);
    titleRow->addWidget(m_addButton);
    root->addLayout(titleRow);

    m_gridHost = new QWidget(this);
    m_gridHost->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_grid = new QGridLayout(m_gridHost);
    m_grid->setContentsMargins(0, 0, 0, 0);
    m_grid->setHorizontalSpacing(kGridSpacing);
    m_grid->setVerticalSpacing(kGridSpacing);
    m_grid->setColumnStretch(0, 1);
    m_grid->setColumnStretch(1, 1);
    root->addWidget(m_gridHost, 1);

    connect(m_addButton, &QPushButton::clicked, this, [this]() {
        m_manager->addStopwatch();
    });
    connect(m_manager, &StopwatchManager::itemsChanged, this,
            &StopwatchPage::rebuildCards);

    rebuildCards();
}

void StopwatchPage::rebuildCards() {
    while (QLayoutItem *item = m_grid->takeAt(0)) {
        if (QWidget *widget = item->widget()) {
            widget->hide();
            widget->deleteLater();
        }
        delete item;
    }
    m_cards.clear();

    const QList<StopwatchItem *> items = m_manager->items();
    for (int i = 0; i < items.size(); ++i) {
        StopwatchItem *item = items.at(i);
        auto *card = new QFrame(m_gridHost);
        card->setObjectName(QStringLiteral("stopwatchCard"));
        card->setAttribute(Qt::WA_StyledBackground, true);
        card->setStyleSheet(QStringLiteral(
            "QFrame#stopwatchCard{background:palette(alternate-base);"
            "border:1px solid palette(mid);border-radius:8px;}"));
        card->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        auto *layout = new QVBoxLayout(card);
        layout->setContentsMargins(18, 14, 18, 16);
        layout->setSpacing(10);

        auto *head = new QHBoxLayout;
        head->setContentsMargins(0, 0, 0, 0);
        auto *name = new QLabel(QStringLiteral("秒表 %1").arg(i + 1), card);
        name->setStyleSheet(QStringLiteral("font-size:17px;font-weight:600;"));
        head->addWidget(name);
        head->addStretch(1);
        auto *remove = new QPushButton(QStringLiteral("✕"), card);
        remove->setFixedSize(36, 36);
        remove->setFlat(true);
        remove->setCursor(Qt::PointingHandCursor);
        remove->setStyleSheet(
            QStringLiteral("QPushButton{border:none;background:transparent;"
                           "color:#8A8F98;font-size:16px;}"
                           "QPushButton:hover{color:#3A3F47;}"));
        remove->setVisible(items.size() > 1);
        head->addWidget(remove);
        layout->addLayout(head);

        auto *time = new QLabel(card);
        time->setAlignment(Qt::AlignCenter);
        time->setStyleSheet(QStringLiteral(
            "font-family:'Consolas','Courier New','Microsoft YaHei';"
            "font-size:40px;font-weight:600;"));
        layout->addWidget(time, 1);

        auto *lapInfo = new QPushButton(card);
        lapInfo->setFlat(true);
        lapInfo->setCursor(Qt::PointingHandCursor);
        lapInfo->setToolTip(QStringLiteral("查看全部计次"));
        lapInfo->setStyleSheet(QStringLiteral(
            "QPushButton{border:none;background:transparent;color:#5A6472;"
            "font-size:13px;padding:0;text-align:center;}"
            "QPushButton:hover{color:#0078D4;}"
            "QPushButton:disabled{color:#9AA0A6;}"));
        layout->addWidget(lapInfo);

        auto *buttons = new QHBoxLayout;
        buttons->setSpacing(10);
        buttons->addStretch(1);
        auto *start = new QPushButton(card);
        start->setObjectName(QStringLiteral("primaryButton"));
        start->setFixedHeight(40);
        start->setMinimumWidth(84);
        auto *lap = new QPushButton(QStringLiteral("计次"), card);
        lap->setFixedHeight(40);
        lap->setMinimumWidth(72);
        auto *reset = new QPushButton(QStringLiteral("重置"), card);
        reset->setFixedHeight(40);
        reset->setMinimumWidth(72);
        for (QPushButton *button : {start, lap, reset}) {
            button->setStyleSheet(QStringLiteral("QPushButton{font-size:14px;}"));
            button->setCursor(Qt::PointingHandCursor);
            buttons->addWidget(button);
        }
        buttons->addStretch(1);
        layout->addLayout(buttons);

        auto refresh = [item, time, lapInfo, start, lap, reset]() {
            time->setText(timerfmt::stopwatch(item->elapsedMs()));
            const int count = item->laps().size();
            if (count > 0) {
                const qint64 last = item->laps().last();
                lapInfo->setText(QStringLiteral("计次 %1 · 最近总用时 %2")
                                     .arg(count)
                                     .arg(timerfmt::stopwatch(last)));
            } else {
                lapInfo->setText(QStringLiteral("计次 0"));
            }
            start->setText(item->isRunning()
                               ? QStringLiteral("暂停")
                               : (item->hasStarted() ? QStringLiteral("继续")
                                                     : QStringLiteral("开始")));
            lap->setEnabled(item->isRunning() || item->hasStarted());
            lapInfo->setEnabled(count > 0);
            reset->setEnabled(item->hasStarted() || count > 0);
        };
        refresh();

        connect(item, &StopwatchItem::changed, card, refresh);
        connect(start, &QPushButton::clicked, card,
                [item]() { item->startOrPause(); });
        connect(lap, &QPushButton::clicked, card, [item]() { item->recordLap(); });
        connect(lapInfo, &QPushButton::clicked, card,
                [this, item]() { showLapList(this, item); });
        connect(reset, &QPushButton::clicked, card, [item]() { item->reset(); });
        connect(remove, &QPushButton::clicked, card,
                [this, item]() { m_manager->removeStopwatch(item); });

        if (items.size() == 1)
            m_grid->addWidget(card, 0, 0, 1, 2);
        else
            m_grid->addWidget(card, i / 2, i % 2);
        m_cards.append(card);
    }

    const int rows = items.size() <= 2 ? 1 : 2;
    for (int r = 0; r < 2; ++r)
        m_grid->setRowStretch(r, r < rows ? 1 : 0);

    m_addButton->setEnabled(m_manager->canAdd());
    m_addButton->setToolTip(
        m_manager->canAdd() ? QStringLiteral("添加一个秒表（最多 4 个）")
                            : QStringLiteral("最多同时放置 4 个秒表"));
}
