/**
 * @file timerminiwindow.cpp
 * @brief 计时器小窗实现：希沃白板式布局（扁平化）。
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
#include "timerminiwindow.h"

#include "timericonbutton.h"
#include "stopwatchitem.h"
#include "stopwatchmanager.h"
#include "timeritem.h"
#include "timermanager.h"
#include "timerstyle.h"

#include <QAbstractButton>
#include <QApplication>
#include <QFontMetricsF>
#include <QFrame>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <functional>

namespace {
const QColor kDigit(0x2B, 0x31, 0x40);
constexpr int kIdleTimeoutMs = 5000;
} // namespace

// ---------------------------------------------------------------
// 大数字显示：三位数字组 + 冒号（扁平）。
// ---------------------------------------------------------------
class TimerFace : public QWidget {
public:
    explicit TimerFace(QWidget *parent = nullptr) : QWidget(parent) {
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        setMinimumHeight(70);
        setMouseTracking(true);
    }

    void setTime(qint64 seconds) {
        if (m_seconds == seconds)
            return;
        m_seconds = qMax<qint64>(0, seconds);
        update();
    }
    void setImmersive(bool on) {
        if (m_immersive == on)
            return;
        m_immersive = on;
        update();
    }
    /// 是否在每组数字上下显示 +/− 按钮（秒表模式关闭）。
    void setSteppable(bool on) {
        if (m_steppable == on)
            return;
        m_steppable = on;
        update();
    }
    void setStepHandler(std::function<void(int, int)> handler) {
        m_onStep = std::move(handler);
    }

protected:
    void mousePressEvent(QMouseEvent *event) override {
        if (event->button() == Qt::LeftButton) {
            for (int i = 0; i < 12; ++i) {
                if (m_stepRects[i].isNull()
                    || !m_stepRects[i].contains(event->position()))
                    continue;
                if (m_onStep)
                    m_onStep(i / 2, (i % 2 == 0) ? 1 : -1);
                event->accept();
                return;
            }
        }
        QWidget::mousePressEvent(event);
    }

    void mouseMoveEvent(QMouseEvent *event) override {
        bool over = false;
        for (const QRectF &rect : m_stepRects) {
            if (!rect.isNull() && rect.contains(event->position())) {
                over = true;
                break;
            }
        }
        setCursor(over ? Qt::PointingHandCursor : Qt::ArrowCursor);
        QWidget::mouseMoveEvent(event);
    }

    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, true);
        painter.setRenderHint(QPainter::TextAntialiasing, true);

        const int hours = int(m_seconds / 3600);
        const int minutes = int((m_seconds / 60) % 60);
        const int seconds = int(m_seconds % 60);
        // 6 位数字，每位有独立的 +/−（共 12 个按钮）。
        const QString digits[6] = {
            QString::number(hours / 10),   QString::number(hours % 10),
            QString::number(minutes / 10), QString::number(minutes % 10),
            QString::number(seconds / 10), QString::number(seconds % 10),
        };
        QFont base;
        base.setFamilies({QStringLiteral("Bahnschrift"),
                          QStringLiteral("Segoe UI"),
                          QStringLiteral("Microsoft YaHei")});

        const bool showSteps = m_steppable && !m_immersive;
        // 每位数字上下各预留一条按钮带，数字仍尽量占满中间区域。
        const qreal reserved =
            showSteps ? qBound<qreal>(30.0, height() * 0.22, 56.0) : 0.0;
        const qreal availW = qMax<qreal>(1.0, width() - 32.0);
        const qreal availH = qMax<qreal>(1.0, height() - 2 * reserved - 8.0);
        qreal fs = availH * 0.92;

        auto build = [&](qreal pixelSize) {
            struct Layout {
                QFont digitFont;
                qreal digitW = 0;
                qreal digitHeight = 0;
                qreal ascent = 0;
                qreal colonW = 0;
                qreal gap = 0;
                qreal total = 0;
            } l;
            l.digitFont = base;
            l.digitFont.setPixelSize(qMax(12, int(pixelSize)));
            const QFontMetricsF fm(l.digitFont);
            l.digitW = fm.horizontalAdvance(QStringLiteral("0"));
            l.digitHeight = fm.height();
            l.ascent = fm.ascent();
            l.colonW = fm.horizontalAdvance(QStringLiteral(":"));
            l.gap = pixelSize * 0.10;
            l.total = 6 * l.digitW + 2 * (l.colonW + 2 * l.gap);
            return l;
        };

        auto layout = build(fs);
        if (layout.total > availW && layout.total > 0.0) {
            fs *= (availW / layout.total) * 0.98;
            layout = build(fs);
        }

        const qreal measure = layout.digitHeight;
        const qreal baseline = reserved + (height() - 2 * reserved - measure) / 2.0 +
                               layout.ascent;
        qreal x = (width() - layout.total) / 2.0;
        qreal digitX[6] = {0, 0, 0, 0, 0, 0};

        painter.setFont(layout.digitFont);
        painter.setPen(kDigit);
        for (int i = 0; i < 6; ++i) {
            digitX[i] = x;
            painter.drawText(QPointF(x, baseline), digits[i]);
            x += layout.digitW;
            if (i == 1 || i == 3) {
                x += layout.gap;
                painter.drawText(QPointF(x, baseline), QStringLiteral(":"));
                x += layout.colonW + layout.gap;
            }
        }

        for (QRectF &rect : m_stepRects)
            rect = QRectF();
        if (!showSteps)
            return;

        // 每位数字上方「+」、下方「−」，共 12 个按钮。
        const qreal size = qMin<qreal>(40.0, reserved * 0.78);
        const qreal arm = size * 0.26;
        const QColor glyph(0x5A, 0x64, 0x72);
        const QColor ring(0xE1, 0xE4, 0xE8);
        const qreal penWidth = qMax<qreal>(2.0, size * 0.07);
        for (int i = 0; i < 6; ++i) {
            const qreal cx = digitX[i] + layout.digitW / 2.0;
            const qreal plusCy = reserved / 2.0;
            const qreal minusCy = height() - reserved / 2.0;

            QRectF plusRect(cx - size / 2.0, plusCy - size / 2.0, size, size);
            QRectF minusRect(cx - size / 2.0, minusCy - size / 2.0, size, size);

            painter.setBrush(Qt::NoBrush);
            painter.setPen(QPen(ring, 1.0));
            painter.drawEllipse(plusRect.adjusted(0.5, 0.5, -0.5, -0.5));
            painter.drawEllipse(minusRect.adjusted(0.5, 0.5, -0.5, -0.5));

            QPen glyphPen(glyph, penWidth);
            glyphPen.setCapStyle(Qt::RoundCap);
            painter.setPen(glyphPen);
            painter.drawLine(QPointF(cx - arm, plusCy), QPointF(cx + arm, plusCy));
            painter.drawLine(QPointF(cx, plusCy - arm), QPointF(cx, plusCy + arm));
            painter.drawLine(QPointF(cx - arm, minusCy),
                             QPointF(cx + arm, minusCy));

            m_stepRects[i * 2] = plusRect;
            m_stepRects[i * 2 + 1] = minusRect;
        }
    }

private:
    qint64 m_seconds = 0;
    bool m_immersive = false;
    bool m_steppable = true;
    /// 6 位数字，每位上方「+」、下方「−」，共 12 个命中区。
    QRectF m_stepRects[12];
    std::function<void(int, int)> m_onStep;
};

// ---------------------------------------------------------------

TimerMiniWindow::TimerMiniWindow(TimerManager *manager,
                                 StopwatchManager *stopwatches, QWidget *parent)
    : QDialog(parent), m_manager(manager), m_stopwatchManager(stopwatches) {
    setObjectName(QStringLiteral("timerMiniWindow"));
    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet(QStringLiteral("QDialog#timerMiniWindow{background:#FFFFFF;"
                                 "border:1px solid #E3E6EA;}"));
    // 独立顶层窗口（不是宿主窗口的 transient 子窗）：主窗口最小化时小窗保持
    // 显示，最小化自己时也有独立的任务栏入口可以还原。
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint |
                   Qt::CustomizeWindowHint);
    setWindowTitle(QStringLiteral("计时"));
    resize(640, 400);
    setMinimumSize(480, 300);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    createTitleBar();
    root->addWidget(m_titleBar);
    createTabs();
    root->addWidget(m_tabsRow);

    m_face = new TimerFace(this);
    // 时/分/秒各两位数字，每一位的上下 +/− 按该位权值增减（十位 ×10）。
    m_face->setStepHandler([this](int digit, int delta) {
        if (m_stopwatchMode || !m_item)
            return;
        static const qint64 kPlace[6] = {36000, 3600, 600, 60, 10, 1};
        static const int kMax[6] = {2, 9, 5, 9, 5, 9};
        const qint64 total = (m_item->totalMs() + 500) / 1000;
        const qint64 place = kPlace[digit];
        const int current = int((total / place) % 10);
        const int maxDigit = kMax[digit];
        const int next =
            (current + (delta > 0 ? 1 : -1) + maxDigit + 1) % (maxDigit + 1);
        qint64 newTotal = total + (next - current) * place;
        const qint64 maxTotal = 23 * 3600 + 59 * 60 + 59;
        newTotal = std::clamp<qint64>(newTotal, qint64(1), maxTotal);
        m_item->adjustDuration((newTotal - total) * 1000);
        noteActivity();
    });
    root->addWidget(m_face, 1);

    createControls();
    root->addWidget(m_controlsRow);

    m_idleTimer = new QTimer(this);
    m_idleTimer->setSingleShot(true);
    m_idleTimer->setInterval(kIdleTimeoutMs);
    connect(m_idleTimer, &QTimer::timeout, this,
            &TimerMiniWindow::enterImmersive);

    connect(m_manager, &TimerManager::itemsChanged, this,
            &TimerMiniWindow::bindItem);
    if (m_stopwatchManager) {
        connect(m_stopwatchManager, &StopwatchManager::itemsChanged, this,
                &TimerMiniWindow::bindStopwatch);
    }
    connect(m_manager, &TimerManager::timerFinished, this,
            [this](TimerItem *) {
                updateFace();
                updatePlayButton();
            });

    bindItem();
    bindStopwatch();

    // 跨窗口无操作判定：鼠标/键盘落在本窗口（含子控件）时视为有操作。
    qApp->installEventFilter(this);
    setMouseTracking(true);
    for (QWidget *child : findChildren<QWidget *>())
        child->setMouseTracking(true);
    m_idleTimer->start();
}

void TimerMiniWindow::createTitleBar() {
    m_titleBar = new QFrame(this);
    m_titleBar->setObjectName(QStringLiteral("timerMiniTitleBar"));
    m_titleBar->setFixedHeight(40);
    m_titleBar->setStyleSheet(
        QStringLiteral("QFrame#timerMiniTitleBar{background:#FFFFFF;"
                       "border-bottom:1px solid #EEEEEE;}"));

    auto *layout = new QHBoxLayout(m_titleBar);
    layout->setContentsMargins(16, 0, 8, 0);
    layout->setSpacing(2);

    m_titleLabel = new QLabel(QStringLiteral("计时"), m_titleBar);
    m_titleLabel->setStyleSheet(
        QStringLiteral("color:#333333;font-size:14px;font-weight:600;"));
    layout->addWidget(m_titleLabel);
    layout->addStretch(1);

    const QString headerStyle =
        QStringLiteral("QPushButton{background:transparent;border:none;"
                       "color:#8A8F98;font-size:15px;}"
                       "QPushButton:hover{color:#333333;}"
                       "QPushButton:checked{color:%1;}")
            .arg(timerstyle::accentHex());
    auto makeButton = [&](const QString &text, const QString &tip) {
        auto *button = new QPushButton(text, m_titleBar);
        button->setToolTip(tip);
        button->setFixedSize(34, 34);
        button->setFlat(true);
        button->setCursor(Qt::PointingHandCursor);
        button->setFocusPolicy(Qt::NoFocus);
        button->setStyleSheet(headerStyle);
        layout->addWidget(button);
        return button;
    };

    m_pinButton = makeButton(QStringLiteral("↑"), QStringLiteral("窗口置顶"));
    m_pinButton->setCheckable(true);
    m_minButton = makeButton(QStringLiteral("—"), QStringLiteral("最小化"));
    m_closeButton = makeButton(QStringLiteral("×"), QStringLiteral("关闭小窗"));

    connect(m_pinButton, &QPushButton::toggled, this, [this](bool onTop) {
        const bool wasVisible = isVisible();
        setWindowFlags(onTop ? (windowFlags() | Qt::WindowStaysOnTopHint)
                             : (windowFlags() & ~Qt::WindowStaysOnTopHint));
        if (wasVisible)
            show();
    });
    connect(m_minButton, &QPushButton::clicked, this,
            [this]() { showMinimized(); });
    connect(m_closeButton, &QPushButton::clicked, this, &QDialog::close);
}

void TimerMiniWindow::createTabs() {
    m_tabsRow = new QWidget(this);
    auto *layout = new QHBoxLayout(m_tabsRow);
    layout->setContentsMargins(0, 12, 0, 2);
    layout->setSpacing(0);
    layout->addStretch(1);

    const QString tabStyle =
        QStringLiteral("QPushButton{background:#FFFFFF;border:1px solid "
                       "#E1E4E8;color:#4B5563;font-size:13px;padding:0 18px;}"
                       "QPushButton:checked{background:%1;border:1px solid "
                       "%1;color:#FFFFFF;}")
            .arg(timerstyle::accentHex());

    m_countdownTab = new QPushButton(QStringLiteral("倒计时"), m_tabsRow);
    m_stopwatchTab = new QPushButton(QStringLiteral("秒表"), m_tabsRow);
    for (QPushButton *tab : {m_countdownTab, m_stopwatchTab}) {
        tab->setCheckable(true);
        tab->setFixedSize(104, 40);
        tab->setCursor(Qt::PointingHandCursor);
        tab->setFocusPolicy(Qt::NoFocus);
        tab->setStyleSheet(tabStyle);
        layout->addWidget(tab);
    }
    layout->addStretch(1);

    connect(m_countdownTab, &QPushButton::clicked, this, [this]() {
        m_stopwatchMode = false;
        updateTabStyle();
        updateFace();
        updatePlayButton();
    });
    connect(m_stopwatchTab, &QPushButton::clicked, this, [this]() {
        m_stopwatchMode = true;
        updateTabStyle();
        updateFace();
        updatePlayButton();
    });

    m_countdownTab->setChecked(true);
    updateTabStyle();
}

void TimerMiniWindow::createControls() {
    m_controlsRow = new QWidget(this);
    auto *layout = new QHBoxLayout(m_controlsRow);
    layout->setContentsMargins(72, 6, 72, 22);
    layout->setSpacing(12);

    const QString flatStyle =
        QStringLiteral("QPushButton{background:transparent;border:none;"
                       "color:#6B7280;font-size:14px;}"
                       "QPushButton:hover{color:#333333;}");

    m_fullScreenButton = new QPushButton(QStringLiteral("全屏"), m_controlsRow);
    m_fullScreenButton->setFixedHeight(38);
    m_fullScreenButton->setMinimumWidth(64);
    m_fullScreenButton->setCursor(Qt::PointingHandCursor);
    m_fullScreenButton->setFocusPolicy(Qt::NoFocus);
    m_fullScreenButton->setStyleSheet(flatStyle);

    m_resetButton = new QPushButton(QStringLiteral("重置"), m_controlsRow);
    m_resetButton->setFixedHeight(38);
    m_resetButton->setMinimumWidth(64);
    m_resetButton->setCursor(Qt::PointingHandCursor);
    m_resetButton->setFocusPolicy(Qt::NoFocus);
    m_resetButton->setStyleSheet(flatStyle);

    m_playButton = new TimerIconButton(m_controlsRow);
    m_playButton->setDiameter(56);
    m_playButton->setLook(TimerIconButton::Look::Filled);
    m_playButton->setGlyph(TimerIconButton::Glyph::Play);

    layout->addWidget(m_fullScreenButton);
    layout->addStretch(1);
    layout->addWidget(m_playButton, 0, Qt::AlignCenter);
    layout->addStretch(1);
    layout->addWidget(m_resetButton);

    connect(m_fullScreenButton, &QPushButton::clicked, this,
            &TimerMiniWindow::toggleFullScreen);
    connect(m_resetButton, &QPushButton::clicked, this,
            &TimerMiniWindow::onResetClicked);
    connect(m_playButton, &QAbstractButton::clicked, this,
            &TimerMiniWindow::onPlayClicked);
}

void TimerMiniWindow::bindItem() {
    // 小窗只展示 1 个计时器（列表中的第一个，即「计时器 1」）。
    TimerItem *first = m_manager->items().value(0);
    if (first == m_item)
        return;
    if (m_item)
        disconnect(m_item, nullptr, this, nullptr);
    m_item = first;
    if (m_item)
        connect(m_item, &TimerItem::changed, this, &TimerMiniWindow::updateFace);

    updateFace();
    updatePlayButton();
}

void TimerMiniWindow::bindStopwatch() {
    // 小窗秒表与「秒表」页共用同一个模型，固定绑定第 1 个秒表。
    StopwatchItem *first =
        m_stopwatchManager ? m_stopwatchManager->items().value(0) : nullptr;
    if (first == m_stopwatch)
        return;
    if (m_stopwatch)
        disconnect(m_stopwatch, nullptr, this, nullptr);
    m_stopwatch = first;
    if (m_stopwatch) {
        connect(m_stopwatch, &StopwatchItem::changed, this,
                &TimerMiniWindow::updateFace);
    }
    updateFace();
}

void TimerMiniWindow::updateFace() {
    qint64 seconds = 0;

    if (m_stopwatchMode) {
        seconds = m_stopwatch ? m_stopwatch->elapsedMs() / 1000 : 0;
    } else if (m_item) {
        const qint64 remaining = m_item->remainingMs();
        seconds = (remaining + 999) / 1000;
    }

    m_face->setTime(seconds);
    // 开始计时后隐藏 +/−；暂停或未开始时恢复。
    m_face->setSteppable(!m_stopwatchMode && m_item && !m_item->isRunning());
    updatePlayButton();
}

void TimerMiniWindow::updatePlayButton() {
    const bool running =
        m_stopwatchMode ? (m_stopwatch && m_stopwatch->isRunning())
                        : (m_item && m_item->isRunning());
    m_playButton->setGlyph(running ? TimerIconButton::Glyph::Pause
                                   : TimerIconButton::Glyph::Play);
}

void TimerMiniWindow::updateTabStyle() {
    m_countdownTab->setChecked(!m_stopwatchMode);
    m_stopwatchTab->setChecked(m_stopwatchMode);
}

void TimerMiniWindow::onPlayClicked() {
    if (m_stopwatchMode) {
        if (m_stopwatch)
            m_stopwatch->startOrPause();
        updateFace();
        return;
    }

    if (m_item)
        m_item->startOrPause();
    updatePlayButton();
}

void TimerMiniWindow::onResetClicked() {
    if (m_stopwatchMode) {
        if (m_stopwatch)
            m_stopwatch->reset();
        updateFace();
        return;
    }

    if (m_item)
        m_item->reset();
    updatePlayButton();
}



void TimerMiniWindow::toggleFullScreen() {
    // 防止上一轮拖拽状态在切换窗口状态后继续生效。
    m_dragging = false;
    if (!m_fullScreen) {
        if (m_immersive)
            leaveImmersive();
        m_savedGeometry = geometry();
        m_fullScreen = true;
        m_fullScreenButton->setText(QStringLiteral("退出全屏"));
        showFullScreen();
    } else {
        m_fullScreen = false;
        m_fullScreenButton->setText(QStringLiteral("全屏"));
        showNormal();
        setGeometry(m_savedGeometry);
    }
    noteActivity();
}

void TimerMiniWindow::noteActivity() {
    if (!isVisible())
        return;
    if (m_immersive)
        leaveImmersive();
    if (m_idleTimer)
        m_idleTimer->start();
}

void TimerMiniWindow::enterImmersive() {
    if (m_immersive || !isVisible() || isMinimized() || m_dragging)
        return;
    m_immersive = true;
    m_face->setImmersive(true);
    m_titleBar->hide();
    m_tabsRow->hide();
    m_controlsRow->hide();
    if (!m_fullScreen) {
        m_preImmersiveGeometry = geometry();
        resize(width(), 170);
    }
}

void TimerMiniWindow::leaveImmersive() {
    if (!m_immersive)
        return;
    m_immersive = false;
    m_face->setImmersive(false);
    m_titleBar->show();
    m_tabsRow->show();
    m_controlsRow->show();
    if (!m_fullScreen)
        setGeometry(m_preImmersiveGeometry);
    updateFace();
}

bool TimerMiniWindow::eventFilter(QObject *obj, QEvent *event) {
    switch (event->type()) {
    case QEvent::MouseMove:
    case QEvent::MouseButtonPress:
    case QEvent::MouseButtonDblClick:
    case QEvent::Wheel:
    case QEvent::KeyPress:
    case QEvent::TouchBegin: {
        auto *widget = qobject_cast<QWidget *>(obj);
        if (widget && (widget == this || isAncestorOf(widget)))
            noteActivity();
        break;
    }
    default:
        break;
    }
    return QDialog::eventFilter(obj, event);
}

void TimerMiniWindow::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Escape) {
        if (m_immersive) {
            leaveImmersive();
            return;
        }
        if (m_fullScreen) {
            toggleFullScreen();
            return;
        }
    }
    QDialog::keyPressEvent(event);
}

void TimerMiniWindow::mousePressEvent(QMouseEvent *event) {
    // 只有按在标题栏空白处才拖拽；按钮、标签页、全屏等子控件上的按下
    // 一律不进入拖拽，避免点按钮时把窗口一起拖走。
    if (event->button() == Qt::LeftButton && m_titleBar && !m_immersive
        && !m_fullScreen && m_titleBar->isVisible()) {
        QWidget *under = childAt(event->pos());
        const bool onTitleBar = under == m_titleBar || under == m_titleLabel;
        if (onTitleBar) {
            m_dragStart = event->globalPosition().toPoint() -
                          frameGeometry().topLeft();
            m_dragging = true;
        }
    }
    QDialog::mousePressEvent(event);
}

void TimerMiniWindow::mouseMoveEvent(QMouseEvent *event) {
    if (m_dragging && !m_fullScreen && (event->buttons() & Qt::LeftButton))
        move(event->globalPosition().toPoint() - m_dragStart);
    QDialog::mouseMoveEvent(event);
}

void TimerMiniWindow::mouseReleaseEvent(QMouseEvent *event) {
    m_dragging = false;
    QDialog::mouseReleaseEvent(event);
}
