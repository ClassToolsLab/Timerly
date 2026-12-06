/**
 * @file timerstore.h
 * @brief Timer 插件设置存取（WECore WConfig，位于插件配置目录）。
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
#ifndef TIMERSTORE_H
#define TIMERSTORE_H

#include <QObject>
#include <QString>

namespace we::config {
class WConfig;
class WConfigTemplate;
} // namespace we::config

class TimerStore : public QObject {
    Q_OBJECT
public:
    TimerStore(const QString &dataDir, const QString &configDir,
               QObject *parent = nullptr);
    ~TimerStore() override;

    bool notifyOnFinish() const;
    void setNotifyOnFinish(bool enabled);

    QString dataDir() const { return m_dataDir; }
    /// 设置文件：插件配置目录下的 settings.json。
    QString filePath() const;

    we::config::WConfig *config() const { return m_config; }

private:
    QString m_dataDir;
    QString m_configDir;
    we::config::WConfigTemplate *m_template = nullptr;
    we::config::WConfig *m_config = nullptr;
};

#endif // TIMERSTORE_H
