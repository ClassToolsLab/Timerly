/**
 * @file timerpage.h
 * @brief Timer 页面宿主：Sortition 风格左侧边栏 + 计时器/秒表/设置页堆栈。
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
#ifndef TIMERPAGE_H
#define TIMERPAGE_H

#include <QWidget>

class QStackedWidget;
class StopwatchManager;
class TimerManager;
class TimerMiniWindow;
class TimerProjectionWindow;
class TimerStore;

class TimerPage : public QWidget {
    Q_OBJECT
public:
    explicit TimerPage(const QString &dataDir, QWidget *parent = nullptr);
    ~TimerPage() override;

    /// 打开（或前置）小窗模式；供页面按钮与 URL 入口共用。
    void showMiniWindow();
    /// 打开全屏投屏模式；供页面按钮与 URL 入口共用。
    void showProjectionWindow();

    TimerManager *timerManager() const { return m_manager; }

private:
    QWidget *buildSettingsPage();

    TimerStore *m_store = nullptr;
    TimerManager *m_manager = nullptr;
    StopwatchManager *m_stopwatchManager = nullptr;
    QStackedWidget *m_stack = nullptr;
    TimerMiniWindow *m_mini = nullptr;
    TimerProjectionWindow *m_projection = nullptr;
};

#endif // TIMERPAGE_H
