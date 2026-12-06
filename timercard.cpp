/**
 * @file timercard.cpp
 * @brief 计时器卡片实现（Windows 时钟风格，扁平化）。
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
#include "timercard.h"

#include "ringdial.h"
#include "timerformat.h"
#include "timericonbutton.h"
#include "timeritem.h"
#include "timerstyle.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPushButton>
#include <QVBoxLayout>

TimerCard::TimerCard(TimerItem *item, QWidget *parent)
    : QFrame(parent), m_item(item) {
    setObjectName(QStringLiteral("timerCard"));
    setAttribute(Qt::WA_StyledBackground, true);
    setFrameShape(QFrame::NoFrame);
    // 大屏卡片：随网格一起伸缩，不再固定高度。
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setCursor(Qt::PointingHandCursor);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(18, 14, 18, 16);
    root->setSpacing(10);

    auto *head = new QHBoxLayout;
    head->setContentsMargins(0, 0, 0, 0);
    head->setSpacing(4);
    m_title = new QLabel(this);
    m_title->setStyleSheet(
        QStringLiteral("font-size:17px;font-weight:600;"));
    head->addWidget(m_title);
    head->addStretch(1);
    m_removeButton = new QPushButton(QStringLiteral("✕"), this);
    m_removeButton->setObjectName(QStringLiteral("cardCloseButton"));
    m_removeButton->setToolTip(QStringLiteral("移除该计时器"));
    // 触摸屏可点的最小尺寸。
    m_removeButton->setFixedSize(36, 36);
    m_removeButton->setCursor(Qt::PointingHandCursor);
    m_removeButton->setFlat(true);
    m_removeButton->setStyleSheet(QStringLiteral(
        "QPushButton{border:none;background:transparent;color:#8A8F98;"
        "font-size:16px;}QPushButton:hover{color:#3A3F47;}"));
    head->addWidget(m_removeButton);
    root->addLayout(head);

    m_dial = new RingDial(this);
    m_dial->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    root->addWidget(m_dial, 1);

    auto *controls = new QHBoxLayout;
    controls->setContentsMargins(0, 0, 0, 0);
    controls->setSpacing(16);

    // 与小窗一致的时间增减：每次 1 分钟，触摸屏可直接点按。
    auto makeStepButton = [this](const QString &text, const QString &tip) {
        auto *button = new QPushButton(text, this);
        button->setFixedSize(48, 48);
        button->setCursor(Qt::PointingHandCursor);
        button->setToolTip(tip);
        button->setStyleSheet(
            QStringLiteral(
                "QPushButton{border:1px solid palette(mid);border-radius:24px;"
                "background:transparent;color:#5A6472;font-size:22px;}"
                "QPushButton:hover{border-color:%1;color:%1;}")
                .arg(timerstyle::accentHex()));
        return button;
    };
    m_minusButton = makeStepButton(QStringLiteral("−"),
                                   QStringLiteral("减少 1 分钟"));
    m_plusButton =
        makeStepButton(QStringLiteral("+"), QStringLiteral("增加 1 分钟"));

    m_startButton = new TimerIconButton(this);
    // 大屏触摸按钮：56px，远距离点按也更容易命中。
    m_startButton->setDiameter(56);
    m_startButton->setLook(TimerIconButton::Look::Filled);
    m_startButton->setGlyph(TimerIconButton::Glyph::Play);
    m_startButton->setToolTip(QStringLiteral("开始 / 暂停"));
    m_resetButton = new TimerIconButton(this);
    m_resetButton->setDiameter(56);
    m_resetButton->setLook(TimerIconButton::Look::Outlined);
    m_resetButton->setGlyph(TimerIconButton::Glyph::Reset);
    m_resetButton->setToolTip(QStringLiteral("重置"));
    controls->addStretch(1);
    controls->addWidget(m_minusButton);
    controls->addWidget(m_startButton);
    controls->addWidget(m_resetButton);
    controls->addWidget(m_plusButton);
    controls->addStretch(1);
    root->addLayout(controls);

    connect(m_startButton, &QAbstractButton::clicked, this,
            [this]() { m_item->startOrPause(); });
    connect(m_resetButton, &QAbstractButton::clicked, this,
            [this]() { m_item->reset(); });
    connect(m_minusButton, &QPushButton::clicked, this,
            [this]() { m_item->adjustDuration(-60 * 1000); });
    connect(m_plusButton, &QPushButton::clicked, this,
            [this]() { m_item->adjustDuration(60 * 1000); });
    connect(m_removeButton, &QPushButton::clicked, this,
            [this]() { emit removeRequested(this); });
    connect(m_item, &TimerItem::changed, this, &TimerCard::refresh);

    setIndex(1);
    updateStyle();
    refresh();
}

void TimerCard::setIndex(int index) {
    m_index = qMax(1, index);
    m_title->setText(QStringLiteral("计时器 %1").arg(m_index));
}

void TimerCard::setSelected(bool selected) {
    if (m_selected == selected)
        return;
    m_selected = selected;
    updateStyle();
}

void TimerCard::setRemovable(bool removable) {
    m_removeButton->setVisible(removable);
}

void TimerCard::updateStyle() {
    // Windows 时钟式卡片：极浅底色 + 细边框；选中时用统一主题色描边。
    setStyleSheet(
        m_selected
            ? QStringLiteral("QFrame#timerCard{background:palette("
                             "alternate-base);border:2px solid %1;"
                             "border-radius:8px;}")
                  .arg(timerstyle::accentHex())
            : QStringLiteral("QFrame#timerCard{background:palette("
                             "alternate-base);border:1px solid palette(mid);"
                             "border-radius:8px;}"));
}

void TimerCard::refresh() {
    const qint64 total = m_item->totalMs();
    const qint64 remaining = m_item->remainingMs();
    const bool showHours = total >= 60 * 60 * 1000;

    m_dial->setPrimaryText(timerfmt::countdown(remaining, showHours));
    m_dial->setProgress(total > 0 ? static_cast<qreal>(remaining) / total : 0.0);

    switch (m_item->state()) {
    case TimerItem::State::Running:
        m_dial->setAccentColor(timerstyle::accent());
        m_startButton->setGlyph(TimerIconButton::Glyph::Pause);
        break;
    case TimerItem::State::Paused:
    case TimerItem::State::Idle:
        m_dial->setAccentColor(timerstyle::muted());
        m_startButton->setGlyph(TimerIconButton::Glyph::Play);
        break;
    case TimerItem::State::Finished:
        m_dial->setAccentColor(timerstyle::finished());
        m_startButton->setGlyph(TimerIconButton::Glyph::Play);
        break;
    }

    m_resetButton->setEnabled(m_item->isRunning()
                              || m_item->state() == TimerItem::State::Finished
                              || remaining != total);
}

void TimerCard::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && !m_selected)
        emit selected(this);
    QFrame::mousePressEvent(event);
}
