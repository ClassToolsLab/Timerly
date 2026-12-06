/**
 * @file timercard.h
 * @brief 单个计时器卡片：Windows 时钟风格（标题 / 细圆环 / 紧凑圆形按钮）。
 *
 * 同一个 TimerItem 可以同时被主页面和小窗的卡片引用，两处显示保持同步。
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
#ifndef TIMERCARD_H
#define TIMERCARD_H

#include <QFrame>

class QLabel;
class QPushButton;
class RingDial;
class TimerIconButton;
class TimerItem;

class TimerCard : public QFrame {
    Q_OBJECT
public:
    explicit TimerCard(TimerItem *item, QWidget *parent = nullptr);

    TimerItem *item() const { return m_item; }

    /// 卡片序号（从 1 开始），显示在标题中。
    void setIndex(int index);
    bool isSelected() const { return m_selected; }
    void setSelected(bool selected);
    /// 只剩一个计时器时隐藏删除按钮。
    void setRemovable(bool removable);

signals:
    void selected(TimerCard *card);
    void removeRequested(TimerCard *card);

protected:
    void mousePressEvent(QMouseEvent *event) override;

private:
    void refresh();
    void updateStyle();

    TimerItem *m_item = nullptr;
    RingDial *m_dial = nullptr;
    QLabel *m_title = nullptr;
    TimerIconButton *m_startButton = nullptr;
    TimerIconButton *m_resetButton = nullptr;
    QPushButton *m_minusButton = nullptr;
    QPushButton *m_plusButton = nullptr;
    QPushButton *m_removeButton = nullptr;
    int m_index = 1;
    bool m_selected = false;
};

#endif // TIMERCARD_H
