/**
 * @file timerstyle.h
 * @brief Timer 插件的统一配色：页面、卡片、小窗共用同一个主题强调色。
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
#ifndef TIMERSTYLE_H
#define TIMERSTYLE_H

#include <QColor>
#include <QString>

namespace timerstyle {

/// 主题强调色（与外壳主题的蓝色一致）。
inline QColor accent() { return QColor(0x00, 0x78, 0xD4); }
inline QString accentHex() { return QStringLiteral("#0078D4"); }

inline QColor finished() { return QColor(0xD1, 0x34, 0x38); }
inline QColor muted() { return QColor(0x8A, 0x8A, 0x8A); }

/// 卡片/次级容器边框与底色，使用调色板角色以兼容深浅主题。
inline QString cardStyle() {
    return QStringLiteral("background:palette(alternate-base);"
                          "border:1px solid palette(mid);");
}

} // namespace timerstyle

#endif // TIMERSTYLE_H
