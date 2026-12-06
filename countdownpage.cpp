/**
 * @file countdownpage.cpp
 * @brief 多计时器页面实现（Windows 时钟风格的 2x2 卡片网格）。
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
#include "countdownpage.h"

#include "timercard.h"
#include "timeritem.h"
#include "timermanager.h"
#include "timerstore.h"

#include <QApplication>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QIntValidator>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>

namespace {
constexpr int kGridSpacing = 14;
} // namespace

CountdownPage::CountdownPage(TimerManager *manager, TimerStore *store,
                             QWidget *parent)
    : QWidget(parent), m_manager(manager), m_store(store) {
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(28, 20, 28, 20);
    root->setSpacing(12);

    auto *titleRow = new QHBoxLayout;
    titleRow->setContentsMargins(0, 0, 0, 0);
    titleRow->setSpacing(10);

    auto *title = new QLabel(QStringLiteral("计时器"), this);
    title->setStyleSheet(QStringLiteral("font-size:20px;font-weight:600;"));
    titleRow->addWidget(title);
    titleRow->addStretch(1);

    // 大屏/触摸屏操作区：40px 高、更宽点击区。
    const QString headerButtonStyle = QStringLiteral(
        "QPushButton{font-size:14px;padding:0 14px;}");
    auto *miniButton = new QPushButton(QStringLiteral("小窗"), this);
    miniButton->setFixedHeight(40);
    miniButton->setMinimumWidth(88);
    miniButton->setStyleSheet(headerButtonStyle);
    miniButton->setToolTip(QStringLiteral("在独立小窗中显示计时器"));
    miniButton->setCursor(Qt::PointingHandCursor);
    titleRow->addWidget(miniButton);

    auto *projectButton = new QPushButton(QStringLiteral("全屏"), this);
    projectButton->setFixedHeight(40);
    projectButton->setMinimumWidth(88);
    projectButton->setStyleSheet(headerButtonStyle);
    projectButton->setToolTip(
        QStringLiteral("全屏大字号显示计时器，适合课堂投屏（Esc 退出）"));
    projectButton->setCursor(Qt::PointingHandCursor);
    titleRow->addWidget(projectButton);

    m_addButton = new QPushButton(QStringLiteral("添加计时器"), this);
    m_addButton->setObjectName(QStringLiteral("primaryButton"));
    m_addButton->setFixedHeight(40);
    m_addButton->setMinimumWidth(128);
    m_addButton->setStyleSheet(headerButtonStyle);
    m_addButton->setCursor(Qt::PointingHandCursor);
    titleRow->addWidget(m_addButton);
    root->addLayout(titleRow);

    // 仅用于时长错误提示，平时不占高度。
    m_hint = new QLabel(this);
    m_hint->setStyleSheet(QStringLiteral("color:#C42B1C;font-size:13px;"));
    m_hint->setVisible(false);
    root->addWidget(m_hint);

    // 网格占满剩余空间：大屏上卡片随窗口一起放大，不再固定高度留白。
    m_gridHost = new QWidget(this);
    m_gridHost->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_grid = new QGridLayout(m_gridHost);
    m_grid->setContentsMargins(0, 0, 0, 0);
    m_grid->setHorizontalSpacing(kGridSpacing);
    m_grid->setVerticalSpacing(kGridSpacing);
    m_grid->setColumnStretch(0, 1);
    m_grid->setColumnStretch(1, 1);
    root->addWidget(m_gridHost, 1);

    // 底部左右分栏：左侧常用时长（无标题），右侧自定义时间（纯输入框）。
    auto *bottomRow = new QHBoxLayout;
    bottomRow->setContentsMargins(0, 0, 0, 0);
    bottomRow->setSpacing(28);

    auto *presetHost = new QWidget(this);
    auto *presetGrid = new QGridLayout(presetHost);
    presetGrid->setContentsMargins(0, 0, 0, 0);
    presetGrid->setHorizontalSpacing(8);
    presetGrid->setVerticalSpacing(8);

    const QList<QPair<QString, qint64>> presets = {
        {QStringLiteral("1 分"), 1 * 60 * 1000},
        {QStringLiteral("3 分"), 3 * 60 * 1000},
        {QStringLiteral("5 分"), 5 * 60 * 1000},
        {QStringLiteral("10 分"), 10 * 60 * 1000},
        {QStringLiteral("15 分"), 15 * 60 * 1000},
        {QStringLiteral("30 分"), 30 * 60 * 1000},
        {QStringLiteral("1 时"), 60 * 60 * 1000},
        {QStringLiteral("2 时"), 120 * 60 * 1000},
    };
    const QString chipStyle = QStringLiteral(
        "QPushButton{border:1px solid palette(mid);border-radius:8px;"
        "background:palette(button);padding:2px 10px;font-size:15px;}"
        "QPushButton:hover{border-color:#0078D4;color:#0078D4;}");
    for (int i = 0; i < presets.size(); ++i) {
        auto *button = new QPushButton(presets.at(i).first, presetHost);
        button->setFixedHeight(42);
        button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        button->setStyleSheet(chipStyle);
        button->setCursor(Qt::PointingHandCursor);
        connect(button, &QPushButton::clicked, this,
                [this, ms = presets.at(i).second]() { applyDuration(ms); });
        presetGrid->addWidget(button, i / 4, i % 4);
    }
    for (int c = 0; c < 4; ++c)
        presetGrid->setColumnStretch(c, 1);
    bottomRow->addWidget(presetHost, 3);

    auto *customHost = new QWidget(this);
    auto *customRow = new QHBoxLayout(customHost);
    customRow->setContentsMargins(0, 0, 0, 0);
    customRow->setSpacing(16);

    auto *fieldsHost = new QWidget(customHost);
    auto *fieldsLayout = new QHBoxLayout(fieldsHost);
    fieldsLayout->setContentsMargins(0, 0, 0, 0);
    fieldsLayout->setSpacing(12);
    customRow->addWidget(fieldsHost);

    const QString unitStyle =
        QStringLiteral("color:#5A6472;font-size:13px;font-weight:600;");
    const QString stepStyle = QStringLiteral(
        "QPushButton{border:1px solid palette(mid);border-radius:8px;"
        "background:palette(button);font-size:18px;color:#3A3F47;}"
        "QPushButton:hover{border-color:#0078D4;color:#0078D4;}");
    // 6 组（时/分/秒各两位数字），每组「+」在上、「−」在下，共 12 个按钮；
    // 时/分/秒 标签夹在两组数字之间（而不是在输入框下方）。
    auto makeDigitColumn = [&](int max) {
        auto *column = new QWidget(fieldsHost);
        auto *layout = new QVBoxLayout(column);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(4);

        auto *plus = new QPushButton(QStringLiteral("+"), column);
        plus->setFixedSize(52, 30);
        plus->setStyleSheet(stepStyle);
        plus->setCursor(Qt::PointingHandCursor);
        plus->setFocusPolicy(Qt::NoFocus);

        auto *edit = new QLineEdit(column);
        edit->setValidator(new QIntValidator(0, max, edit));
        edit->setAlignment(Qt::AlignCenter);
        edit->setFixedSize(52, 40);
        edit->setStyleSheet(QStringLiteral("QLineEdit{font-size:16px;}"));
        edit->setText(QStringLiteral("0"));

        auto *minus = new QPushButton(QStringLiteral("−"), column);
        minus->setFixedSize(52, 30);
        minus->setStyleSheet(stepStyle);
        minus->setCursor(Qt::PointingHandCursor);
        minus->setFocusPolicy(Qt::NoFocus);

        layout->addWidget(plus);
        layout->addWidget(edit);
        layout->addWidget(minus);

        auto step = [edit, max](int delta) {
            int value = edit->text().toInt();
            value = (value + delta + max + 1) % (max + 1);
            edit->setText(QString::number(value));
        };
        connect(minus, &QPushButton::clicked, column, [step]() { step(-1); });
        connect(plus, &QPushButton::clicked, column, [step]() { step(1); });

        fieldsLayout->addWidget(column);
        return edit;
    };
    auto addUnitLabel = [&](const QString &unit) {
        auto *label = new QLabel(unit, fieldsHost);
        label->setAlignment(Qt::AlignCenter);
        label->setStyleSheet(unitStyle);
        fieldsLayout->addWidget(label, 0, Qt::AlignVCenter);
    };

    m_hourTens = makeDigitColumn(2);
    m_hourOnes = makeDigitColumn(9);
    addUnitLabel(QStringLiteral("时"));
    m_minuteTens = makeDigitColumn(5);
    m_minuteOnes = makeDigitColumn(9);
    addUnitLabel(QStringLiteral("分"));
    m_secondTens = makeDigitColumn(5);
    m_secondOnes = makeDigitColumn(9);
    addUnitLabel(QStringLiteral("秒"));

    auto *applyButton = new QPushButton(QStringLiteral("设定"), customHost);
    applyButton->setFixedSize(84, 40);
    applyButton->setStyleSheet(QStringLiteral("QPushButton{font-size:14px;}"));
    applyButton->setCursor(Qt::PointingHandCursor);
    customRow->addWidget(applyButton, 0, Qt::AlignVCenter);
    bottomRow->addWidget(customHost, 2);
    root->addLayout(bottomRow);

    connect(miniButton, &QPushButton::clicked, this,
            &CountdownPage::miniWindowRequested);
    connect(projectButton, &QPushButton::clicked, this,
            &CountdownPage::projectionRequested);
    connect(m_addButton, &QPushButton::clicked, this,
            &CountdownPage::addTimer);
    connect(applyButton, &QPushButton::clicked, this, [this]() {
        const qint64 ms = customDurationMs();
        if (ms <= 0) {
            m_hint->setText(QStringLiteral("请设置大于 0 的时长。"));
            m_hint->setVisible(true);
            return;
        }
        applyDuration(ms);
    });
    connect(m_manager, &TimerManager::itemsChanged, this,
            &CountdownPage::rebuildCards);
    connect(m_manager, &TimerManager::timerFinished, this,
            &CountdownPage::notifyFinished);

    m_minuteOnes->setText(QStringLiteral("5"));
    rebuildCards();
}

void CountdownPage::rebuildCards() {
    // 重建期间旧卡片会被销毁，先清掉选中与指针。
    m_cards.clear();

    // 删除可能发生在卡片自身的按钮点击链里，用 deleteLater 避免销毁正在
    // 派发信号的发送者；先隐藏，防止旧卡片在下一轮事件循环前与新增卡片重叠。
    while (QLayoutItem *item = m_grid->takeAt(0)) {
        if (QWidget *widget = item->widget()) {
            widget->hide();
            widget->deleteLater();
        }
        delete item;
    }

    const QList<TimerItem *> items = m_manager->items();
    for (int i = 0; i < items.size(); ++i) {
        auto *card = new TimerCard(items.at(i), this);
        card->setIndex(i + 1);
        card->setRemovable(items.size() > 1);
        connect(card, &TimerCard::selected, this, &CountdownPage::selectCard);
        connect(card, &TimerCard::removeRequested, this,
                [this](TimerCard *source) {
                    m_manager->removeTimer(source->item());
                });
        if (items.size() == 1)
            m_grid->addWidget(card, 0, 0, 1, 2); // 单个计时器占满整行
        else
            m_grid->addWidget(card, i / 2, i % 2);
        m_cards.append(card);
    }

    // 行等分剩余高度：1-2 个一行，3-4 个两行，卡片随大屏一起放大。
    const int rows = items.size() <= 2 ? 1 : 2;
    for (int r = 0; r < 2; ++r)
        m_grid->setRowStretch(r, r < rows ? 1 : 0);

    if (!m_cards.isEmpty())
        selectCard(m_cards.first());

    updateAddButton();
}

void CountdownPage::selectCard(TimerCard *card) {
    if (!card)
        return;
    for (TimerCard *candidate : m_cards)
        candidate->setSelected(candidate == card);
}

TimerCard *CountdownPage::selectedCard() const {
    for (TimerCard *card : m_cards) {
        if (card->isSelected())
            return card;
    }
    return m_cards.isEmpty() ? nullptr : m_cards.first();
}

TimerItem *CountdownPage::selectedItem() const {
    TimerCard *card = selectedCard();
    return card ? card->item() : nullptr;
}

void CountdownPage::applyDuration(qint64 totalMs) {
    if (TimerItem *item = selectedItem()) {
        item->setDuration(totalMs);
        m_hint->setVisible(false);
    }
}

void CountdownPage::addTimer() {
    if (!m_manager->canAdd())
        return;

    // 新计时器沿用自定义时长（为空时默认 5 分钟）。
    qint64 ms = customDurationMs();
    if (ms <= 0)
        ms = 5 * 60 * 1000;

    if (TimerItem *item = m_manager->addTimer(ms)) {
        for (TimerCard *card : m_cards) {
            if (card->item() == item) {
                selectCard(card);
                break;
            }
        }
    }
}

void CountdownPage::updateAddButton() {
    const bool canAdd = m_manager->canAdd();
    m_addButton->setEnabled(canAdd);
    m_addButton->setToolTip(
        canAdd ? QStringLiteral("添加一个计时器（最多 4 个）")
               : QStringLiteral("最多同时放置 4 个计时器"));
}

qint64 CountdownPage::customDurationMs() const {
    auto digit = [](QLineEdit *edit) {
        return edit ? edit->text().toInt() : 0;
    };
    const int hours =
        qBound(0, digit(m_hourTens) * 10 + digit(m_hourOnes), 23);
    const int minutes =
        qBound(0, digit(m_minuteTens) * 10 + digit(m_minuteOnes), 59);
    const int seconds =
        qBound(0, digit(m_secondTens) * 10 + digit(m_secondOnes), 59);
    return (hours * 3600 + minutes * 60 + seconds) * 1000;
}

void CountdownPage::notifyFinished(TimerItem *item) {
    if (!m_store || !m_store->notifyOnFinish())
        return;

    const int index = m_manager->items().indexOf(item) + 1;
    QWidget *owner = QApplication::activeWindow();
    if (!owner)
        owner = window();
    if (owner)
        QApplication::alert(owner, 0);

    // 结束提醒连响两次，间隔 400 ms，避免单次提示音被忽略。
    QApplication::beep();
    QTimer::singleShot(400, qApp, []() { QApplication::beep(); });

    auto *box = new QMessageBox(
        QMessageBox::Information, QStringLiteral("计时结束"),
        index > 0 ? QStringLiteral("计时器 %1 的计时已结束。").arg(index)
                  : QStringLiteral("计时已结束。"),
        QMessageBox::Ok, owner);
    box->setAttribute(Qt::WA_DeleteOnClose, true);
    box->setWindowModality(Qt::NonModal);
    box->show();
    box->raise();
}
