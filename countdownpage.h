/**
 * @file countdownpage.h
 * @brief 计时器页：最多 4 个独立倒计时以 2x2 卡片网格呈现。
 *
 * 页面只负责展示与时长设置；计时状态由 TimerManager/TimerItem 维护，
 * 因此同一个小窗视图可以与页面共享同一组计时器。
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
#ifndef COUNTDOWNPAGE_H
#define COUNTDOWNPAGE_H

#include <QList>
#include <QWidget>

class QGridLayout;
class QLabel;
class QLineEdit;
class QPushButton;
class TimerCard;
class TimerItem;
class TimerManager;
class TimerStore;

class CountdownPage : public QWidget {
    Q_OBJECT
public:
    CountdownPage(TimerManager *manager, TimerStore *store,
                  QWidget *parent = nullptr);

signals:
    /// 请求宿主（TimerPage）打开小窗模式。
    void miniWindowRequested();
    /// 请求宿主（TimerPage）打开全屏投屏模式。
    void projectionRequested();

private:
    void rebuildCards();
    void selectCard(TimerCard *card);
    TimerCard *selectedCard() const;
    TimerItem *selectedItem() const;
    void applyDuration(qint64 totalMs);
    void addTimer();
    void updateAddButton();
    qint64 customDurationMs() const;
    void notifyFinished(TimerItem *item);

    TimerManager *m_manager = nullptr;
    TimerStore *m_store = nullptr;
    QWidget *m_gridHost = nullptr;
    QGridLayout *m_grid = nullptr;
    QList<TimerCard *> m_cards;
    QLabel *m_hint = nullptr;
    QPushButton *m_addButton = nullptr;
    QLineEdit *m_hourTens = nullptr;
    QLineEdit *m_hourOnes = nullptr;
    QLineEdit *m_minuteTens = nullptr;
    QLineEdit *m_minuteOnes = nullptr;
    QLineEdit *m_secondTens = nullptr;
    QLineEdit *m_secondOnes = nullptr;
};

#endif // COUNTDOWNPAGE_H
