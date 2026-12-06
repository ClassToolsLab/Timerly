/**
 * @file timerstore.cpp
 * @brief Timer 插件设置存取实现。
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
#include "timerstore.h"

#include "WECore/config/WConfig.h"
#include "WECore/config/WConfigItemInfo.h"
#include "WECore/config/WConfigTemplate.h"
#include "WECore/config/WCoreSettings.h"
#include "WECore/plugin/wplugin.h"
#include "WECore/plugin/wplugindata.h"
#include "WECore/style/wstyle.h"

#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUrl>

namespace {
constexpr auto kFileName = "timer.json";
constexpr auto kSettingsFileName = "settings.json";
constexpr auto kNotifyOnFinish = "notifyOnFinish";
constexpr auto kOpenDataDir = "openDataDir";
} // namespace

TimerStore::TimerStore(const QString &dataDir, const QString &configDir,
                       QObject *parent)
    : QObject(parent), m_dataDir(dataDir),
      m_configDir(configDir.isEmpty() ? dataDir : configDir) {
    QDir().mkpath(m_dataDir);
    QDir().mkpath(m_configDir);

    using namespace we::config;

    m_template = new WConfigTemplate;
    m_template->addBool(
        QString(), QString::fromLatin1(kNotifyOnFinish),
        WConfigItemInfo().defaultValue(true).displayName(
            QStringLiteral("计时结束时弹出提醒")));
    // 动作项：打开插件数据目录（回调捕获目录字符串，避免依赖本对象生命周期）。
    const QString dataDirPath = m_dataDir;
    m_template->addAction(
        QString(), QString::fromLatin1(kOpenDataDir),
        WConfigItemInfo()
            .displayName(QStringLiteral("打开数据目录"))
            .callback([dataDirPath]() {
                QDesktopServices::openUrl(QUrl::fromLocalFile(dataDirPath));
            }));

    // 作为 Active main widget（独立应用）时，把 WECore 基础设置与样式模板一并
    // 构建进本插件的设置模板，设置页因此同时显示三者；在 ClassSuite 中只显示
    // 本插件自己的设置。
    if (PPlugin &&
        (PPlugin->isActiveMainWidget() ||
         PPlugin->initArg() == QStringLiteral("start"))) {
        WCoreSettings::buildTemplate(*m_template);
        we::style::WStyle::buildTemplate(
            *m_template, QString::fromLatin1(we::Consts::Config::Style));
    }

    const QString settingsPath = filePath();

    // 「关于」页：容器型 display 项，具体内容由设置控件填装。
    m_template->addCustom("About", "Content", QStringLiteral("display"));
    m_template->setViewerMeta("About", QStringLiteral("关于"),
                              QStringLiteral("版本、作者与项目主页"));

    m_config = new WConfig(this);
    m_config->initialize(settingsPath, m_template);
    // 首次运行尚无 settings.json：按模板默认值落盘一次，避免每次启动都读失败。
    if (!QFileInfo::exists(settingsPath))
        m_config->save();
}

TimerStore::~TimerStore() {
    delete m_config;
    m_config = nullptr;
    delete m_template;
    m_template = nullptr;
}

QString TimerStore::filePath() const {
    return QDir(m_configDir).filePath(QString::fromLatin1(kSettingsFileName));
}

bool TimerStore::notifyOnFinish() const {
    if (!m_config)
        return true;
    return m_config->valueAs<bool>(QString::fromLatin1(kNotifyOnFinish), true);
}

void TimerStore::setNotifyOnFinish(bool enabled) {
    if (!m_config || notifyOnFinish() == enabled)
        return;
    m_config->setValue(QString::fromLatin1(kNotifyOnFinish), enabled);
    m_config->save();
}

