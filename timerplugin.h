/**
 * @file timerplugin.h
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
#ifndef TIMERPLUGIN_H
#define TIMERPLUGIN_H

#include "WECore/plugin/wplugininterface.h"

#include <QObject>
#include <QString>
#include <QtPlugin>

class TimerPage;
class QMainWindow;

// 「计时器」轻量插件。独立于其他子应用，只通过通用页面服务接口与外壳交互：
// 订阅 uipages::kTopicCollect 后把 TimerPage 注册为页面服务，
// 由外壳按服务发现挂成一个工具磁贴/标签页（惰性创建，避免 init 阶段卡启动）。
class TimerPlugin : public QObject, public WPluginInterface {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID WPluginInterface_iid FILE "metadata.json")
    Q_INTERFACES(WPluginInterface)

public:
    TimerPlugin();
    ~TimerPlugin() override;

    bool init(we::WMessage &msg) override;
    void recMsg(we::WMessage &msg) override;
    bool deinit(we::WMessage &msg) override;

private:
    /// 确保页面已创建（惰性）；URL 直接打开小窗时也走这里。
    TimerPage *ensurePage();

    /// 以“Init=start”独立启动时，把页面放进带 WECore 设置入口的主窗口。
    void showStandaloneWindow();

    TimerPage *m_page = nullptr;
    QMainWindow *m_window = nullptr;
    QString m_dataDir;
    bool m_inited = false;
    bool m_pageRegistered = false;
};

#endif // TIMERPLUGIN_H
