/**
 * @file timerformat.h
 * @brief 计时显示的格式化工具（页头内联，避免额外编译单元）。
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
#ifndef TIMERFORMAT_H
#define TIMERFORMAT_H

#include <QString>

namespace timerfmt {

/// 倒计时显示：不足一小时为 MM:SS，否则为 H:MM:SS。
inline QString countdown(qint64 ms, bool showHours) {
    if (ms < 0)
        ms = 0;
    const qint64 totalSeconds = ms / 1000;
    const int hours = static_cast<int>(totalSeconds / 3600);
    const int minutes = static_cast<int>((totalSeconds / 60) % 60);
    const int seconds = static_cast<int>(totalSeconds % 60);
    if (showHours)
        return QStringLiteral("%1:%2:%3")
            .arg(hours, 1, 10, QLatin1Char('0'))
            .arg(minutes, 2, 10, QLatin1Char('0'))
            .arg(seconds, 2, 10, QLatin1Char('0'));
    return QStringLiteral("%1:%2")
        .arg(minutes + hours * 60, 2, 10, QLatin1Char('0'))
        .arg(seconds, 2, 10, QLatin1Char('0'));
}

/// 秒表显示：HH:MM:SS.cc（百分之一秒）。
inline QString stopwatch(qint64 ms) {
    if (ms < 0)
        ms = 0;
    const qint64 totalCentis = ms / 10;
    const int hours = static_cast<int>(totalCentis / 360000);
    const int minutes = static_cast<int>((totalCentis / 6000) % 60);
    const int seconds = static_cast<int>((totalCentis / 100) % 60);
    const int centis = static_cast<int>(totalCentis % 100);
    return QStringLiteral("%1:%2:%3.%4")
        .arg(hours, 2, 10, QLatin1Char('0'))
        .arg(minutes, 2, 10, QLatin1Char('0'))
        .arg(seconds, 2, 10, QLatin1Char('0'))
        .arg(centis, 2, 10, QLatin1Char('0'));
}

} // namespace timerfmt

#endif // TIMERFORMAT_H
