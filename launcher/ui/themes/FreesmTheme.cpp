// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Prism Launcher - Minecraft Launcher
 *  Copyright (C) 2024 Tayou <git@tayou.org>
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * This file incorporates work covered by the following copyright and
 * permission notice:
 *
 *      Copyright 2024-2024 Freesm Launcher Contributors
 *
 *      Licensed under the Apache License, Version 2.0 (the "License");
 *      you may not use this file except in compliance with the License.
 *      You may obtain a copy of the License at
 *
 *          http://www.apache.org/licenses/LICENSE-2.0
 *
 *      Unless required by applicable law or agreed to in writing, software
 *      distributed under the License is distributed on an "AS IS" BASIS,
 *      WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *      See the License for the specific language governing permissions and
 *      limitations under the License.
 */
#include "FreesmTheme.h"

#include <QObject>

QString FreesmTheme::id()
{
    return "freesm";
}

QString FreesmTheme::name()
{
    return QObject::tr("Volcano Ember");
}

QPalette FreesmTheme::colorScheme()
{
    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(17, 21, 27));
    darkPalette.setColor(QPalette::WindowText, QColor(198, 207, 218));
    darkPalette.setColor(QPalette::Base, QColor(21, 26, 33));
    darkPalette.setColor(QPalette::AlternateBase, QColor(17, 21, 27));
    darkPalette.setColor(QPalette::ToolTipBase, QColor(239, 242, 246));
    darkPalette.setColor(QPalette::ToolTipText, QColor(239, 242, 246));
    darkPalette.setColor(QPalette::Text, QColor(232, 237, 243));
    darkPalette.setColor(QPalette::Button, QColor(37, 46, 57));
    darkPalette.setColor(QPalette::ButtonText, QColor(232, 237, 243));
    darkPalette.setColor(QPalette::BrightText, QColor(198, 207, 218));
    darkPalette.setColor(QPalette::Link, QColor(240, 113, 61));
    darkPalette.setColor(QPalette::Highlight, QColor(240, 113, 61));
    darkPalette.setColor(QPalette::HighlightedText, QColor(17, 21, 27));
    darkPalette.setColor(QPalette::PlaceholderText, Qt::darkGray);
    return fadeInactive(darkPalette, fadeAmount(), fadeColor());
}

double FreesmTheme::fadeAmount()
{
    return 0.5;
}

QColor FreesmTheme::fadeColor()
{
    return QColor(92, 105, 120);
}

bool FreesmTheme::hasStyleSheet()
{
    return true;
}

QString FreesmTheme::appStyleSheet()
{
    return QStringLiteral(R"VOLCANO(QFrame#volcanoHero{background:palette(base);border:0;border-bottom:1px solid palette(mid)} QLabel#volcanoBrandTitle{font-size:15pt;font-weight:800;letter-spacing:1px;color:palette(text)} QLabel#volcanoBrandSubtitle{font-size:9pt;color:palette(mid)} QLabel#volcanoBrandTag{color:#f0713d;background:rgba(240,113,61,0.12);border:1px solid rgba(240,113,61,0.35);border-radius:10px;padding:7px 12px;font-size:8pt;font-weight:700} QMainWindow,QDialog,QWizard,QDockWidget{background:#11151b} QWidget{color:#e8edf3;font-family:"Inter","Noto Sans","Segoe UI",sans-serif;font-size:10pt}
QMenuBar{background:#151a21;border-bottom:1px solid #2a323d;padding:5px 8px} QMenuBar::item{padding:7px 11px;border-radius:7px} QMenuBar::item:selected{background:#252d38;color:#ff9a62}
QMenu{background:#1a2029;border:1px solid #35404d;padding:6px;border-radius:10px} QMenu::item{padding:8px 28px 8px 12px;border-radius:6px} QMenu::item:selected{background:#303a47;color:#ff9a62}
QToolBar{background:#171d25;border:0;border-bottom:1px solid #2a323d;spacing:7px;padding:9px 12px} QToolBar::separator{background:#35404d;width:1px;height:22px;margin:4px 7px}
QToolButton{background:transparent;border:1px solid transparent;border-radius:8px;padding:8px 11px;color:#dce3eb} QToolButton:hover{background:#27313d;border-color:#394654} QToolButton:pressed,QToolButton:checked,QToolButton:on{background:#3a2a25;border-color:#8b4a31;color:#ffad7e}
QPushButton{background:#252e39;border:1px solid #3a4654;border-radius:8px;padding:8px 16px;color:#edf2f7} QPushButton:hover{background:#303c49;border-color:#ff8650} QPushButton:default{background:#f06a35;border-color:#ff8b54;color:#17191d;font-weight:700}
QLineEdit,QPlainTextEdit,QTextEdit,QSpinBox,QDoubleSpinBox,QComboBox,QDateEdit,QTimeEdit{background:#171d25;border:1px solid #35404d;border-radius:7px;padding:7px 9px;selection-background-color:#e96b39;selection-color:#11151b} QLineEdit:focus,QPlainTextEdit:focus,QTextEdit:focus,QSpinBox:focus,QComboBox:focus{border:1px solid #f17a45}
QGroupBox{border:1px solid #303a46;border-radius:10px;margin-top:18px;padding:14px 10px 10px;background:#171d25} QGroupBox::title{subcontrol-origin:margin;left:12px;padding:0 7px;color:#ff9a62;font-weight:700}
QTabWidget::pane{border:1px solid #303a46;border-radius:9px;background:#151a21} QTabBar::tab{background:#1b222b;border:1px solid #303a46;padding:9px 15px;margin-right:4px;border-top-left-radius:7px;border-top-right-radius:7px} QTabBar::tab:selected{background:#303a46;color:#ffad7e;border-bottom-color:#f07843}
QListView,QTreeView,QTableView{background:#151a21;alternate-background-color:#1a2029;border:1px solid #2c3540;border-radius:9px;outline:0;gridline-color:#2b3540} QListView::item,QTreeView::item,QTableView::item{padding:7px;border-radius:5px} QListView::item:hover,QTreeView::item:hover,QTableView::item:hover{background:#252f3b} QListView::item:selected,QTreeView::item:selected,QTableView::item:selected{background:#493126;color:#ffd0b5}
QHeaderView::section{background:#202832;color:#cbd4df;border:0;border-bottom:1px solid #3a4654;padding:8px;font-weight:700} QStatusBar{background:#151a21;border-top:1px solid #2a323d;color:#aab5c2} QProgressBar{background:#202832;border:1px solid #35404d;border-radius:6px;text-align:center;min-height:13px} QProgressBar::chunk{background:#ef713d;border-radius:5px}
QScrollBar:vertical{background:transparent;width:10px;margin:2px} QScrollBar::handle:vertical{background:#465361;border-radius:4px;min-height:28px} QScrollBar::handle:vertical:hover{background:#ef7945} QScrollBar::add-line:vertical,QScrollBar::sub-line:vertical{height:0}
QScrollBar:horizontal{background:transparent;height:10px;margin:2px} QScrollBar::handle:horizontal{background:#465361;border-radius:4px;min-width:28px} QScrollBar::handle:horizontal:hover{background:#ef7945} QScrollBar::add-line:horizontal,QScrollBar::sub-line:horizontal{width:0} QToolTip{background:#252e39;color:#f3f5f8;border:1px solid #465361;padding:6px;border-radius:5px})VOLCANO");
}
QString FreesmTheme::tooltip()
{
    return "";
}
