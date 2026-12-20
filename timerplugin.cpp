/**
 * @file timerplugin.cpp
 * @brief Timer 插件入口：解析数据目录并向 Suite 外壳注册「计时器」页面。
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
#include "timerplugin.h"

#include "timerpage.h"

#include "WECore/def/wedef.h"
#include "WECore/metadata/WEvent.h"
#include "WECore/plugin/wplugin.h"
#include "WECore/plugin/wplugindata.h"
#include "WECore/plugin/wpluginmessage.h"
#include "WECore/service/wserviceregistry.h"
#include "WECore/service/wuipageservice.h"
#include "WECore/system/wurlscheme.h"
#include "WECore/utils/wpath.h"
#include "WECore/we/webase.h"
#include "WECore/we/weclass.h"
#include "WECore/widget/wwidgetmanager.h"

#include <QDir>
#include <QFileInfo>
#include <QIcon>
#include <QMainWindow>
#include <QUrl>
#include <QUrlQuery>
#include <QVariantMap>
#include <QUuid>

using namespace we;
using namespace we::Consts;

namespace {
// 本插件页面服务的唯一标识后缀（同时用作注册名与请求主题）。
constexpr auto kSuitePageId = "5b9d3e2a-1c74-4f68-a2b9-3e6d8c0f7a15";

// 回环 / IP 字面量（localhost、127.0.0.1、::1）：不作为路由名。
bool isLoopbackHost(const QString &host) {
    if (host.compare(QStringLiteral("localhost"), Qt::CaseInsensitive) == 0)
        return true;
    if (host.isEmpty())
        return false;
    for (const QChar c : host) {
        if (!c.isDigit() && c != QLatin1Char('.') && c != QLatin1Char(':'))
            return false;
    }
    return true;
}

// 路由：应用自身协议（we-xxxxx://timer）取 host；本地 HTTP 回退地址
// （http://127.0.0.1:<port>/timer）取路径第一段。
QString routeOf(const QUrl &url) {
    const QString host = url.host().trimmed();
    if (!host.isEmpty() && !isLoopbackHost(host))
        return host;
    return url.path().section(QLatin1Char('/'), 1, 1);
}

bool isTimerUrl(const QUrl &url) {
    return routeOf(url).compare(QStringLiteral("timer"),
                                Qt::CaseInsensitive) == 0;
}
} // namespace

TimerPlugin::TimerPlugin() = default;

TimerPlugin::~TimerPlugin() = default;

bool TimerPlugin::init(WMessage &msg) {
    if (m_inited)
        return false;
    m_inited = true;

    // 统一上下文：后续界面代码依赖 PClass，必须最先设置。
    auto *weBase = qvariant_cast<WEBase *>(msg.map.value(Data::WEBase));
    auto *self = qvariant_cast<WPlugin *>(msg.map.value(Data::Plugin));
    PluginData::setData(weBase);
    PluginData::setPlugin(self);
    PluginData::setWidget(msg.object);

    // 本插件数据目录：WECore 统一存储根 data/<local-uuid>/ 下的 data 子目录。
    if (self)
        m_dataDir = self->dataDir().absolutePath();
    if (m_dataDir.isEmpty()) {
        const QString root = we::WPath(weBase).ensureDataFolder(
            self ? self->localUuid() : QUuid());
        if (!root.isEmpty())
            m_dataDir = QDir(root).filePath(we::Consts::Package::DirData);
    }
    QDir().mkpath(m_dataDir);

    // Standalone mode: the leaf config sets "Init": "start", so the plugin owns
    // the application window instead of waiting for a host page collection.
    if (self && self->initArg() == QStringLiteral("start"))
        showStandaloneWindow();

    WWidgetManager *widgetManager =
        weBase ? weBase->getWEClass()->widgetManager() : nullptr;
    WServiceRegistry *serviceRegistry =
        weBase ? weBase->getWEClass()->serviceRegistry() : nullptr;
    if (widgetManager && serviceRegistry) {
        // 页面服务名带本插件实例的本地 UUID，避免与其他插件冲突。
        const QString serviceName =
            QString::fromLatin1(uipages::kServiceNamePrefix) +
            (self ? self->localUuid().toString()
                  : QString::fromLatin1(kSuitePageId));
        const QString topic =
            QString::fromLatin1(uipages::kTopicPrefix) + serviceName;
        // 插件只负责提供 README.md 路径，介绍页由外壳渲染。
        const QString readmePath =
            self ? QFileInfo(self->path()).dir().filePath("README.md")
                 : QString();

        // 外壳启动后会广播收集主题；收到时才创建页面并注册服务，
        // 由外壳通过服务发现自动生成磁贴与标签页。
        widgetManager->subscribe(
            QString::fromLatin1(uipages::kTopicCollect), this,
            SubscribeFunc([this, serviceRegistry, serviceName, topic,
                           readmePath](const WEvent &) {
                // URL 入口可能已提前创建页面，这里只补注册，避免重复注册。
                if (!ensurePage() || m_pageRegistered)
                    return;
                QVariantMap metadata;
                metadata.insert(QString::fromLatin1(uipages::kMetaTitle),
                                QStringLiteral("计时器"));
                QIcon appIcon;
                appIcon.addFile(QStringLiteral(":/timer/icons/app_24.png"),
                                QSize(24, 24));
                appIcon.addFile(QStringLiteral(":/timer/icons/app_48.png"),
                                QSize(48, 48));
                appIcon.addFile(QStringLiteral(":/timer/icons/app_96.png"),
                                QSize(96, 96));
                appIcon.addFile(QStringLiteral(":/timer/icons/app_512.png"),
                                QSize(512, 512));
                appIcon.addFile(QStringLiteral(":/timer/icons/app.png"),
                                QSize(1024, 1024));
                metadata.insert(QString::fromLatin1(uipages::kMetaIcon), appIcon);
                metadata.insert(QString::fromLatin1(uipages::kMetaDesc),
                                QStringLiteral("倒计时计时器与秒表"));
                metadata.insert(QString::fromLatin1(uipages::kMetaReadme),
                                readmePath);
                serviceRegistry->registerService(
                    serviceName, topic, m_page, QStringLiteral("1.0"),
                    QString::fromLatin1(uipages::kIfaceId), metadata);
                m_pageRegistered = true;
            }));
    }

    // URL 入口（we-xxxxx://timer[?mode=mini]，本地 HTTP 回退同理）：
    // - mode=mini：直接打开计时器小窗，不依赖外壳窗口；
    // - 其余形态：转交外壳按页面路由切到「计时器」页。
    if (widgetManager) {
        const auto handleUrl = [this, weBase, widgetManager](const QUrl &url) {
            const QString mode = QUrlQuery(url)
                                     .queryItemValue(QStringLiteral("mode"))
                                     .trimmed()
                                     .toLower();
            if (mode == QStringLiteral("mini")) {
                // 即使外壳页面尚未打开，也按需创建宿主并直接弹出小窗。
                if (TimerPage *page = ensurePage())
                    page->showMiniWindow();
                return;
            }

            const WUrlScheme *urlScheme =
                weBase ? weBase->getWEClass()->urlScheme() : nullptr;
            const QString scheme =
                urlScheme ? urlScheme->preferredScheme() : QString();
            if (scheme.isEmpty())
                return;

            QUrl target;
            target.setScheme(scheme);
            target.setHost(QStringLiteral("suite"));
            QUrlQuery query;
            query.addQueryItem(QStringLiteral("key"), QStringLiteral("timer"));
            target.setQuery(query);

            WEvent relay(QString::fromLatin1(Topics::Url));
            relay.msg.map.insert(QString::fromLatin1(Data::Url), target);
            widgetManager->publish(relay);
        };

        widgetManager->subscribe(
            QString::fromLatin1(Topics::Url), this,
            SubscribeFunc([handleUrl](const WEvent &event) {
                if (!event.msg.map.value(QString::fromLatin1(Data::Plugin))
                         .toString()
                         .isEmpty())
                    return;
                const QUrl url = qvariant_cast<QUrl>(
                    event.msg.map.value(QString::fromLatin1(Data::Url)));
                if (isTimerUrl(url))
                    handleUrl(url);
            }));

        widgetManager->subscribe(
            QString::fromLatin1(Topics::UrlRequest), this,
            SubscribeFunc([handleUrl, widgetManager](const WEvent &event) {
                if (!event.msg.map.value(QString::fromLatin1(Data::Plugin))
                         .toString()
                         .isEmpty())
                    return;
                const QUrl url = qvariant_cast<QUrl>(
                    event.msg.map.value(QString::fromLatin1(Data::Url)));
                if (!isTimerUrl(url))
                    return;

                const QString requestId =
                    event.msg.map.value(QString::fromLatin1(Data::RequestId))
                        .toString();
                handleUrl(url);

                WEvent reply(QString::fromLatin1(Topics::UrlResponse));
                reply.msg.map.insert(QString::fromLatin1(Data::RequestId),
                                     requestId);
                reply.msg.map.insert(
                    QString::fromLatin1(Data::Response),
                    QStringLiteral("{\"ok\":true,\"action\":\"show\"}"));
                widgetManager->publish(reply);
            }));
    }

    return true;
}

TimerPage *TimerPlugin::ensurePage() {
    if (!m_page)
        m_page = new TimerPage(m_dataDir);
    return m_page;
}

void TimerPlugin::showStandaloneWindow() {
    if (m_window)
        return;
    TimerPage *page = ensurePage();
    if (!page)
        return;

    m_window = new QMainWindow;
    m_window->setWindowTitle(QStringLiteral("Timerly"));
    m_window->resize(1180, 760);
    m_window->setCentralWidget(page);
    // 框架设置入口放在页面自己的“设置”页中，窗口不再单独提供菜单。
    m_window->show();
}

void TimerPlugin::recMsg(WMessage &msg) { Q_UNUSED(msg); }

bool TimerPlugin::deinit(WMessage &msg) {
    Q_UNUSED(msg);
    // 页面服务随 provider 销毁自动注销，无需再手动从注册表移除。
    if (m_window) {
        delete m_window;
        m_window = nullptr;
        m_page = nullptr;
    } else if (m_page) {
        delete m_page;
        m_page = nullptr;
    }
    return true;
}
