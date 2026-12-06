/**
 * @file clockpage.cpp
 * @brief 时钟页实现：当前时间 / 日期，按整秒刷新。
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
#include "clockpage.h"

#include <QDateTime>
#include <QDialog>
#include <QFrame>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QLocale>
#include <QMouseEvent>
#include <QPushButton>
#include <QScreen>
#include <QTimer>
#include <QVBoxLayout>

namespace {
// 全屏时钟：黑底大字显示当前时间，Esc 或双击退出。
class FullScreenClock : public QDialog {
public:
    explicit FullScreenClock(QWidget *parent = nullptr) : QDialog(parent) {
        setWindowFlags(Qt::Window | Qt::FramelessWindowHint |
                       Qt::WindowStaysOnTopHint);
        setWindowTitle(QStringLiteral("时钟"));
        setAttribute(Qt::WA_DeleteOnClose);
        setStyleSheet(QStringLiteral("QDialog{background:#000000;}"));

        auto *root = new QVBoxLayout(this);
        root->setContentsMargins(24, 24, 24, 24);
        root->setSpacing(12);
        root->addStretch(1);

        m_timeLabel = new QLabel(this);
        m_timeLabel->setAlignment(Qt::AlignCenter);
        root->addWidget(m_timeLabel);

        m_dateLabel = new QLabel(this);
        m_dateLabel->setAlignment(Qt::AlignCenter);
        m_dateLabel->setStyleSheet(
            QStringLiteral("color:#9AA0A6;font-size:32px;"));
        root->addWidget(m_dateLabel);

        root->addStretch(1);

        auto *hint =
            new QLabel(QStringLiteral("按 Esc 或双击任意位置退出全屏"), this);
        hint->setAlignment(Qt::AlignHCenter);
        hint->setStyleSheet(QStringLiteral("color:#666666;font-size:16px;"));
        root->addWidget(hint);

        m_timer = new QTimer(this);
        m_timer->setInterval(1000);
        connect(m_timer, &QTimer::timeout, this, &FullScreenClock::updateClock);
        updateClock();
        m_timer->start();
    }

protected:
    void showEvent(QShowEvent *event) override {
        adjustFont();
        QDialog::showEvent(event);
    }

    void keyPressEvent(QKeyEvent *event) override {
        if (event->key() == Qt::Key_Escape) {
            close();
            return;
        }
        QDialog::keyPressEvent(event);
    }

    void mouseDoubleClickEvent(QMouseEvent *event) override {
        close();
        QDialog::mouseDoubleClickEvent(event);
    }

private:
    void adjustFont() {
        const QRect screenRect =
            screen() ? screen()->geometry() : QRect(0, 0, 1920, 1080);
        const int px = qBound(120, screenRect.height() * 28 / 100, 480);
        m_timeLabel->setStyleSheet(
            QStringLiteral("font-family:'Consolas','Courier New',"
                           "'Microsoft YaHei';font-weight:700;color:#FFFFFF;"
                           "font-size:%1px;letter-spacing:4px;")
                .arg(px));
    }

    void updateClock() {
        const QDateTime now = QDateTime::currentDateTime();
        m_timeLabel->setText(now.time().toString(QStringLiteral("HH:mm:ss")));
        static const QLocale locale(QLocale::Chinese, QLocale::China);
        m_dateLabel->setText(
            locale.toString(now.date(), QStringLiteral("yyyy年M月d日 dddd")));
    }

    QLabel *m_timeLabel = nullptr;
    QLabel *m_dateLabel = nullptr;
    QTimer *m_timer = nullptr;
};
} // namespace

ClockPage::ClockPage(QWidget *parent) : QWidget(parent) {
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(28, 20, 28, 20);
    root->setSpacing(12);

    auto *titleRow = new QHBoxLayout;
    titleRow->setContentsMargins(0, 0, 0, 0);
    titleRow->setSpacing(10);
    auto *title = new QLabel(QStringLiteral("时钟"), this);
    title->setStyleSheet(QStringLiteral("font-size:20px;font-weight:600;"));
    titleRow->addWidget(title);
    auto *hint = new QLabel(QStringLiteral("当前本地时间"), this);
    hint->setStyleSheet(QStringLiteral("color:#5A6472;font-size:13px;"));
    titleRow->addWidget(hint);
    titleRow->addStretch(1);

    auto *fullButton = new QPushButton(QStringLiteral("全屏"), this);
    fullButton->setFixedHeight(40);
    fullButton->setMinimumWidth(88);
    fullButton->setStyleSheet(QStringLiteral("QPushButton{font-size:14px;}"));
    fullButton->setToolTip(
        QStringLiteral("全屏大字号显示当前时间（Esc 退出）"));
    fullButton->setCursor(Qt::PointingHandCursor);
    connect(fullButton, &QPushButton::clicked, this, [this]() {
        auto *window = new FullScreenClock(this);
        window->showFullScreen();
        window->raise();
        window->activateWindow();
    });
    titleRow->addWidget(fullButton);
    root->addLayout(titleRow);

    // 时钟卡片随窗口一起放大，适合课堂大屏展示。
    auto *card = new QFrame(this);
    card->setObjectName(QStringLiteral("clockCard"));
    card->setAttribute(Qt::WA_StyledBackground, true);
    card->setStyleSheet(
        QStringLiteral("QFrame#clockCard{background:palette(alternate-base);"
                       "border:1px solid palette(mid);border-radius:8px;}"));
    auto *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(24, 24, 24, 24);
    cardLayout->setSpacing(10);
    cardLayout->addStretch(1);

    m_timeLabel = new QLabel(card);
    m_timeLabel->setAlignment(Qt::AlignCenter);
    m_timeLabel->setStyleSheet(
        QStringLiteral("font-family:'Consolas','Courier New','Microsoft YaHei';"
                       "font-size:96px;font-weight:600;letter-spacing:2px;"));
    cardLayout->addWidget(m_timeLabel);

    m_dateLabel = new QLabel(card);
    m_dateLabel->setAlignment(Qt::AlignCenter);
    m_dateLabel->setStyleSheet(
        QStringLiteral("color:#5A6472;font-size:20px;"));
    cardLayout->addWidget(m_dateLabel);

    cardLayout->addStretch(2);
    root->addWidget(card, 1);

    m_timer = new QTimer(this);
    m_timer->setInterval(1000);
    connect(m_timer, &QTimer::timeout, this, &ClockPage::updateClock);

    updateClock();
    // 对齐到整秒再启动定时器，避免显示的秒数滞后近一秒。
    const int msec = QDateTime::currentDateTime().time().msec();
    QTimer::singleShot(1000 - msec, this, [this]() {
        updateClock();
        m_timer->start();
    });
}

void ClockPage::updateClock() {
    const QDateTime now = QDateTime::currentDateTime();
    m_timeLabel->setText(now.time().toString(QStringLiteral("HH:mm:ss")));
    static const QLocale locale(QLocale::Chinese, QLocale::China);
    m_dateLabel->setText(
        locale.toString(now.date(), QStringLiteral("yyyy年M月d日 dddd")));
}
