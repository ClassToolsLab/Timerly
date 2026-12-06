/**
 * @file ringdial.h
 * @brief Windows 时钟风格的圆环显示控件：环形进度 + 居中时间文本。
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
#ifndef RINGDIAL_H
#define RINGDIAL_H

#include <QColor>
#include <QString>
#include <QWidget>

class RingDial : public QWidget {
public:
    explicit RingDial(QWidget *parent = nullptr);

    /// 进度 0..1，从 12 点方向顺时针绘制。
    void setProgress(qreal progress);
    void setPrimaryText(const QString &text);
    void setSecondaryText(const QString &text);
    void setAccentColor(const QColor &color);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    qreal m_progress = 1.0;
    QString m_primaryText;
    QString m_secondaryText;
    QColor m_accent = QColor(0x00, 0x78, 0xD4);
    QColor m_track = QColor(0xE6, 0xE6, 0xE6);
};

#endif // RINGDIAL_H
