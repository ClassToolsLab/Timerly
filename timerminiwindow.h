/**
 * @file timerminiwindow.h
 * @brief 计时器小窗：单个计时器的希沃白板式大数字界面。
 *
 * 布局参考希沃白板计时窗（标题 / 倒计时与秒表切换 / 大数字 / 全屏 · 开始 · 重置），
 * 但整体保持扁平：无渐变、无阴影。无操作一段时间后自动进入沉浸样式，
 * 只保留大数字，任意交互即恢复。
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
#ifndef TIMERMINIWINDOW_H
#define TIMERMINIWINDOW_H

#include <QDialog>
#include <QPoint>
#include <QRect>

class QFrame;
class QLabel;
class QPushButton;
class QTimer;
class TimerFace;
class TimerIconButton;
class StopwatchItem;
class StopwatchManager;
class TimerItem;
class TimerManager;

class TimerMiniWindow : public QDialog {
    Q_OBJECT
public:
    explicit TimerMiniWindow(TimerManager *manager,
                             StopwatchManager *stopwatches,
                             QWidget *parent = nullptr);

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void createTitleBar();
    void createTabs();
    void createControls();
    void bindItem();
    void bindStopwatch();
    void updateFace();
    void updatePlayButton();
    void updateTabStyle();

    void onPlayClicked();
    void onResetClicked();
    void toggleFullScreen();
    void noteActivity();
    void enterImmersive();
    void leaveImmersive();

    TimerManager *m_manager = nullptr;
    TimerItem *m_item = nullptr;
    StopwatchManager *m_stopwatchManager = nullptr;
    StopwatchItem *m_stopwatch = nullptr;

    QFrame *m_titleBar = nullptr;
    QLabel *m_titleLabel = nullptr;
    QPushButton *m_pinButton = nullptr;
    QPushButton *m_minButton = nullptr;
    QPushButton *m_closeButton = nullptr;

    QWidget *m_tabsRow = nullptr;
    QPushButton *m_countdownTab = nullptr;
    QPushButton *m_stopwatchTab = nullptr;

    TimerFace *m_face = nullptr;
    QWidget *m_controlsRow = nullptr;
    QPushButton *m_fullScreenButton = nullptr;
    TimerIconButton *m_playButton = nullptr;
    QPushButton *m_resetButton = nullptr;

    QTimer *m_idleTimer = nullptr;

    bool m_stopwatchMode = false;

    bool m_immersive = false;
    bool m_fullScreen = false;
    QRect m_savedGeometry;
    QRect m_preImmersiveGeometry;

    QPoint m_dragStart;
    bool m_dragging = false;
};

#endif // TIMERMINIWINDOW_H
