/**
 * @file ringdial.cpp
 * @brief 圆环显示控件实现。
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
#include "ringdial.h"

#include <QFont>
#include <QPainter>
#include <QPaintEvent>

RingDial::RingDial(QWidget *parent) : QWidget(parent) {}

void RingDial::setProgress(qreal progress) {
    m_progress = qBound<qreal>(0.0, progress, 1.0);
    update();
}

void RingDial::setPrimaryText(const QString &text) {
    if (m_primaryText == text)
        return;
    m_primaryText = text;
    update();
}

void RingDial::setSecondaryText(const QString &text) {
    if (m_secondaryText == text)
        return;
    m_secondaryText = text;
    update();
}

void RingDial::setAccentColor(const QColor &color) {
    if (m_accent == color)
        return;
    m_accent = color;
    update();
}

QSize RingDial::sizeHint() const { return QSize(240, 240); }

void RingDial::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::TextAntialiasing, true);

    const qreal side = qMin(width(), height()) - 8.0;
    const QRectF ringRect((width() - side) / 2.0, (height() - side) / 2.0, side,
                          side);
    const qreal thickness = qMax<qreal>(8.0, side * 0.045);
    const QRectF arcRect = ringRect.adjusted(thickness / 2, thickness / 2,
                                             -thickness / 2, -thickness / 2);

    QPen trackPen(m_track, thickness);
    trackPen.setCapStyle(Qt::FlatCap);
    painter.setPen(trackPen);
    painter.drawEllipse(arcRect);

    if (m_progress > 0.0) {
        QPen arcPen(m_accent, thickness);
        arcPen.setCapStyle(Qt::RoundCap);
        painter.setPen(arcPen);
        // 从 90 度（正上方）开始，顺时针绘制；span 为负值。
        painter.drawArc(arcRect, 90 * 16,
                        static_cast<int>(-m_progress * 360.0 * 16.0));
    }

    QFont primaryFont = font();
    // 大屏上圆环会放大，数字同步放大；上限避免超大屏上比例失衡。
    primaryFont.setPointSizeF(qBound<qreal>(12.0, side * 0.12, 64.0));
    primaryFont.setBold(true);
    painter.setFont(primaryFont);
    // 跟随主题：深色主题下卡片底色较暗，固定深色文字会不可读。
    painter.setPen(palette().color(QPalette::Text));

    const QRectF textRect = ringRect.adjusted(side * 0.16, side * 0.16,
                                              -side * 0.16, -side * 0.16);
    if (m_secondaryText.isEmpty()) {
        painter.drawText(textRect, Qt::AlignCenter, m_primaryText);
    } else {
        const QRectF primaryRect(textRect.left(), textRect.top(),
                                 textRect.width(), textRect.height() * 0.6);
        const QRectF secondaryRect(textRect.left(),
                                   textRect.top() + textRect.height() * 0.6,
                                   textRect.width(), textRect.height() * 0.4);
        painter.drawText(primaryRect, Qt::AlignHCenter | Qt::AlignBottom,
                         m_primaryText);

        QFont secondaryFont = font();
        secondaryFont.setPointSizeF(10.0);
        painter.setFont(secondaryFont);
        QColor secondaryColor = palette().color(QPalette::Text);
        secondaryColor.setAlpha(150);
        painter.setPen(secondaryColor);
        painter.drawText(secondaryRect, Qt::AlignHCenter | Qt::AlignTop,
                         m_secondaryText);
    }
}
