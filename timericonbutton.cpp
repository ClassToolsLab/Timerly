/**
 * @file timericonbutton.cpp
 * @brief 圆形图标按钮实现：扁平、无阴影，随统一主题色绘制。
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
#include "timericonbutton.h"

#include "timerstyle.h"

#include <QPainter>
#include <QPolygonF>

TimerIconButton::TimerIconButton(QWidget *parent) : QAbstractButton(parent) {
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::NoFocus);
    setDiameter(36);
}

void TimerIconButton::setGlyph(Glyph glyph) {
    if (m_glyph == glyph)
        return;
    m_glyph = glyph;
    update();
}

void TimerIconButton::setLook(Look look) {
    if (m_look == look)
        return;
    m_look = look;
    update();
}

void TimerIconButton::setDiameter(int diameter) {
    setFixedSize(diameter, diameter);
    update();
}

void TimerIconButton::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const qreal d = qMin(width(), height());
    const QRectF circle((width() - d) / 2.0 + 1.0, (height() - d) / 2.0 + 1.0,
                        d - 2.0, d - 2.0);

    const bool filled = m_look == Look::Filled;
    const QColor accent = timerstyle::accent();

    QColor background;
    QColor border;
    QColor glyph;
    if (!isEnabled()) {
        background = palette().color(QPalette::Button);
        border = palette().color(QPalette::Mid);
        glyph = palette().color(QPalette::Mid);
    } else if (filled) {
        background = isDown() ? accent.darker(115) : accent;
        border = background;
        glyph = Qt::white;
    } else {
        background = isDown() ? accent.lighter(190)
                              : palette().color(QPalette::Base);
        border = accent.lighter(150);
        glyph = accent;
    }

    painter.setPen(QPen(border, 1.0));
    painter.setBrush(background);
    painter.drawEllipse(circle);

    painter.setPen(Qt::NoPen);
    painter.setBrush(isEnabled() ? glyph : palette().color(QPalette::Mid));
    const QPointF center = circle.center();
    const qreal s = d * 0.30;

    switch (m_glyph) {
    case Glyph::Play: {
        QPolygonF triangle;
        triangle << QPointF(center.x() - s * 0.55, center.y() - s * 0.75)
                 << QPointF(center.x() - s * 0.55, center.y() + s * 0.75)
                 << QPointF(center.x() + s * 0.85, center.y());
        painter.drawPolygon(triangle);
        break;
    }
    case Glyph::Pause: {
        const qreal barW = d * 0.09;
        const qreal barH = s * 1.5;
        painter.drawRoundedRect(
            QRectF(center.x() - s * 0.45 - barW / 2, center.y() - barH / 2, barW,
                   barH),
            barW / 4, barW / 4);
        painter.drawRoundedRect(
            QRectF(center.x() + s * 0.45 - barW / 2, center.y() - barH / 2, barW,
                   barH),
            barW / 4, barW / 4);
        break;
    }
    case Glyph::Reset: {
        const QRectF arc(center.x() - s * 0.75, center.y() - s * 0.75, s * 1.5,
                         s * 1.5);
        QPen pen(glyph, qMax<qreal>(1.6, d * 0.055));
        pen.setCapStyle(Qt::RoundCap);
        painter.setPen(pen);
        painter.setBrush(Qt::NoBrush);
        painter.drawArc(arc, 50 * 16, 285 * 16);

        QPolygonF arrow;
        arrow << QPointF(arc.right() - s * 0.02, arc.top() + s * 0.28)
              << QPointF(arc.right() - s * 0.02, arc.top() - s * 0.22)
              << QPointF(arc.right() - s * 0.52, arc.top() + s * 0.03);
        painter.setPen(Qt::NoPen);
        painter.setBrush(glyph);
        painter.drawPolygon(arrow);
        break;
    }
    }
}
