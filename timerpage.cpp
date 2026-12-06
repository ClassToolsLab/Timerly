/**
 * @file timerpage.cpp
 * @brief Timer 页面宿主实现。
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
#include "timerpage.h"

#include "clockpage.h"
#include "countdownpage.h"
#include "stopwatchmanager.h"
#include "stopwatchpage.h"
#include "timermanager.h"
#include "timerminiwindow.h"
#include "timerprojectionwindow.h"
#include "timerstore.h"

#include "WECore/config/WConfigWidget.h"
#include "WECore/config/WCoreSettings.h"
#include "WECore/def/wedef.h"
#include "WECore/plugin/wplugin.h"
#include "WECore/plugin/wplugindata.h"
#include "WECore/utils/navsidebar.h"

#include <QDialog>
#include <QDir>
#include <QFont>
#include <QHBoxLayout>
#include <QLabel>
#include <QStackedWidget>
#include <QVBoxLayout>

namespace {

// 「关于」页内容：由设置模板中的容器型 display 项承载。
QWidget *buildAboutPanel(QWidget *parent) {
    auto *panel = new QWidget(parent);
    auto *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);

    QString name = QStringLiteral("Timerly");
    QString desc = QStringLiteral("计时器工具");
    QString version;
    QString author;
    QString homepage;
    if (PPlugin) {
        if (!PPlugin->name().isEmpty())
            name = PPlugin->name();
        if (!PPlugin->desc().isEmpty())
            desc = PPlugin->desc();
        version = PPlugin->version();
        author = PPlugin->author();
        homepage = PPlugin->getMetaData(
                       QString::fromLatin1(we::Consts::Plugin::Homepage))
                       .toString();
    }

    auto *title = new QLabel(name, panel);
    QFont titleFont = title->font();
    titleFont.setPointSize(titleFont.pointSize() + 4);
    titleFont.setBold(true);
    title->setFont(titleFont);

    auto *descLabel = new QLabel(desc, panel);
    descLabel->setWordWrap(true);
    descLabel->setVisible(!desc.isEmpty());

    QString meta = QStringLiteral("版本：%1")
                       .arg(version.isEmpty() ? QStringLiteral("-") : version);
    if (!author.isEmpty())
        meta += QStringLiteral("<br/>作者：%1").arg(author);
    if (!homepage.isEmpty())
        meta += QStringLiteral("<br/>主页：<a href=\"%1\">%1</a>").arg(homepage);
    auto *metaLabel = new QLabel(meta, panel);
    metaLabel->setWordWrap(true);
    metaLabel->setOpenExternalLinks(true);
    metaLabel->setTextInteractionFlags(Qt::TextBrowserInteraction);

    auto *license = new QLabel(
        QStringLiteral("本程序使用 GNU Lesser General Public License v3.0 发布。"),
        panel);
    license->setWordWrap(true);
    QFont licenseFont = license->font();
    licenseFont.setPointSize(licenseFont.pointSize() - 1);
    license->setFont(licenseFont);

    layout->addWidget(title);
    layout->addWidget(descLabel);
    layout->addWidget(metaLabel);
    layout->addWidget(license);
    layout->addStretch();
    return panel;
}

} // namespace

TimerPage::TimerPage(const QString &dataDir, QWidget *parent) : QWidget(parent) {
    // 插件配置目录由 WECore 统一分配；未分配时回退到数据目录。
    QString configDir;
    if (PPlugin)
        configDir = PPlugin->configDir().absolutePath();
    if (configDir.isEmpty())
        configDir = dataDir;
    m_store = new TimerStore(dataDir, configDir, this);
    m_manager = new TimerManager(this);

    auto *root = new QHBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    auto *sidebar = new NavSideBar(this);
    sidebar->setExpandable(true);
    sidebar->setLogoText(QStringLiteral("时"));

    m_stack = new QStackedWidget(this);
    m_stack->addWidget(new ClockPage(m_stack));
    auto *countdown = new CountdownPage(m_manager, m_store, m_stack);
    connect(countdown, &CountdownPage::miniWindowRequested, this,
            &TimerPage::showMiniWindow);
    connect(countdown, &CountdownPage::projectionRequested, this,
            &TimerPage::showProjectionWindow);
    m_stack->addWidget(countdown);
    m_stopwatchManager = new StopwatchManager(this);
    m_stack->addWidget(new StopwatchPage(m_stopwatchManager, m_stack));
    m_stack->addWidget(buildSettingsPage());

    sidebar->addNavItem(QStringLiteral(":/timer/icons/clock.svg"),
                        QStringLiteral("时钟"));
    sidebar->addNavItem(QStringLiteral(":/timer/icons/timer.svg"),
                        QStringLiteral("计时器"));
    sidebar->addNavItem(QStringLiteral(":/timer/icons/stopwatch.svg"),
                        QStringLiteral("秒表"));
    sidebar->addFooterItem(QStringLiteral(":/timer/icons/settings.svg"),
                           QStringLiteral("设置"));
    sidebar->connectStack(m_stack);

    root->addWidget(sidebar);
    root->addWidget(m_stack, 1);
}

TimerPage::~TimerPage() {
    delete m_mini;
    delete m_projection;
}

void TimerPage::showMiniWindow() {
    if (!m_mini) {
        // 不挂到宿主页上：否则最小化主窗口时会把它一起隐藏，且小窗没有独立
        // 任务栏入口；生命周期由 ~TimerPage 负责。
        m_mini = new TimerMiniWindow(m_manager, m_stopwatchManager, nullptr);
        m_mini->setAttribute(Qt::WA_DeleteOnClose, true);
        connect(m_mini, &QObject::destroyed, this, [this]() { m_mini = nullptr; });
    }
    if (m_mini->isMinimized())
        m_mini->showNormal();
    else
        m_mini->show();
    m_mini->raise();
    m_mini->activateWindow();
}

void TimerPage::showProjectionWindow() {
    if (!m_projection) {
        m_projection = new TimerProjectionWindow(m_manager);
        connect(m_projection, &QObject::destroyed, this,
                [this]() { m_projection = nullptr; });
    }
    m_projection->showFullScreen();
    m_projection->raise();
    m_projection->activateWindow();
}

QWidget *TimerPage::buildSettingsPage() {
    auto *page = new QWidget(this);
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // WECore 设置页内嵌为普通控件（不再新开窗口）；模板在本插件 Store 中构建。
    auto *settings = new we::config::WConfigWidget(m_store->config(), page);
    settings->setWindowFlags(Qt::Widget);
    settings->setItemAdjuster(
        QStringLiteral("About"), QStringLiteral("Content"),
        [](we::config::WConfigItemWidget *item) {
            QWidget *host = item ? item->editorWidget() : nullptr;
            if (!host || !host->layout() || host->layout()->count() > 0)
                return;
            host->layout()->addWidget(buildAboutPanel(host));
        });
    layout->addWidget(settings);

    // 保存成功：独立运行时把基础设置与样式同步回宿主并立即应用。
    connect(settings, &QDialog::accepted, this, [this]() {
        if (PPlugin && PPlugin->isActiveMainWidget())
            we::config::WCoreSettings::syncToHost(m_store->config());
    });
    // 取消：内嵌模式下 WConfigWidget 会隐藏自身，这里重新显示以保持页面可见。
    connect(settings, &QDialog::rejected, settings,
            [settings]() { settings->show(); });

    return page;
}
