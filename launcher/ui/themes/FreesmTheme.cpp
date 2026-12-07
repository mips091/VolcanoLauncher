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
    return QStringLiteral(R"VOLCANO(QMainWindow,QDialog,QWizard,QDockWidget{background:qradialgradient(cx:0.82,cy:0.12,radius:1.15,fx:0.82,fy:0.12,stop:0 rgba(119,35,24,235),stop:0.34 rgba(43,25,29,245),stop:0.72 #151923,stop:1 #0b1018)}\nQWidget#centralWidget{background:qradialgradient(cx:0.78,cy:0.08,radius:1.25,fx:0.78,fy:0.08,stop:0 #7d201b,stop:0.24 #4a171c,stop:0.58 #24151d,stop:1 #10131b)}\nQWidget#centralWidget QTreeView,QWidget#centralWidget QListView{background:transparent;border:0}
QWidget{color:#eaf0f7;font-family:"Inter","Noto Sans","Segoe UI",sans-serif;font-size:10pt}
QFrame#volcanoHero{background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 rgba(255,255,255,34),stop:0.22 rgba(67,79,96,125),stop:0.58 rgba(35,42,55,145),stop:1 rgba(113,43,31,115));border:1px solid rgba(255,255,255,78);border-top:1px solid rgba(255,255,255,125);border-radius:20px;margin:12px 14px 8px}
QLabel#volcanoBrandTitle{font-size:15pt;font-weight:800;letter-spacing:1px;color:#fff4ec}
QLabel#volcanoBrandSubtitle{font-size:9pt;color:#bdc9d8}
QLabel#volcanoBrandTag{color:#ffb184;background:rgba(240,113,61,34);border:1px solid rgba(255,157,105,90);border-radius:12px;padding:8px 13px;font-size:8pt;font-weight:700}
QMenuBar{background:rgba(24,31,41,225);border-bottom:1px solid rgba(255,255,255,24);padding:6px 10px}
QMenuBar::item{padding:8px 12px;border-radius:9px} QMenuBar::item:selected{background:rgba(255,255,255,22);color:#ffad7e}
QMenu{background:rgba(29,38,50,248);border:1px solid rgba(255,255,255,45);padding:7px;border-radius:13px} QMenu::item{padding:9px 28px 9px 13px;border-radius:8px} QMenu::item:selected{background:rgba(240,113,61,45);color:#ffc09e}
QToolBar{background:rgba(25,30,41,168);border:0;border-bottom:1px solid rgba(255,255,255,42);spacing:8px;padding:10px 14px}
QToolBar::separator{background:rgba(255,255,255,42);width:1px;height:22px;margin:4px 8px}
QToolButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 rgba(255,255,255,30),stop:1 rgba(255,255,255,8));border:1px solid rgba(255,255,255,42);border-top:1px solid rgba(255,255,255,82);border-radius:13px;padding:9px 12px;color:#e6edf5}
QToolButton:hover{background:rgba(255,255,255,48);border-color:rgba(255,170,130,155);color:#fff}
QToolButton:pressed,QToolButton:checked,QToolButton:on{background:rgba(240,113,61,55);border-color:rgba(255,155,105,125);color:#ffc09e}
QPushButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 rgba(255,255,255,42),stop:1 rgba(55,65,81,155));border:1px solid rgba(255,255,255,72);border-top:1px solid rgba(255,255,255,115);border-radius:13px;padding:9px 17px;color:#f1f5f9}
QPushButton:hover{background:rgba(255,255,255,30);border-color:rgba(255,155,105,145)}
QPushButton:pressed{background:rgba(240,113,61,75);padding-top:10px;padding-bottom:8px}
QPushButton:default{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #ff9a65,stop:1 #e85f2e);border-color:#ffb184;color:#211710;font-weight:800}
QLineEdit,QPlainTextEdit,QTextEdit,QSpinBox,QDoubleSpinBox,QComboBox,QDateEdit,QTimeEdit{background:rgba(13,19,27,190);border:1px solid rgba(255,255,255,42);border-radius:10px;padding:8px 10px;selection-background-color:#e96b39;selection-color:#11151b}
QLineEdit:focus,QPlainTextEdit:focus,QTextEdit:focus,QSpinBox:focus,QComboBox:focus{border:1px solid #ff9564;background:rgba(20,27,37,235)}
QGroupBox{border:1px solid rgba(255,255,255,35);border-radius:14px;margin-top:18px;padding:15px 11px 11px;background:rgba(32,42,55,125)}
QGroupBox::title{subcontrol-origin:margin;left:13px;padding:0 8px;color:#ffad7e;font-weight:700}
QTabWidget::pane{border:1px solid rgba(255,255,255,35);border-radius:12px;background:rgba(24,32,43,170)}
QTabBar::tab{background:rgba(255,255,255,8);border:1px solid rgba(255,255,255,20);padding:10px 16px;margin-right:4px;border-top-left-radius:9px;border-top-right-radius:9px}
QTabBar::tab:selected{background:rgba(240,113,61,38);color:#ffc09e;border-bottom-color:#f07843}
QListView,QTreeView,QTableView{background:rgba(15,20,29,158);alternate-background-color:rgba(255,255,255,9);border:1px solid rgba(255,255,255,48);border-top:1px solid rgba(255,255,255,75);border-radius:15px;outline:0;gridline-color:rgba(255,255,255,20)}
QListView::item,QTreeView::item,QTableView::item{padding:8px;border-radius:7px}
QListView::item:hover,QTreeView::item:hover,QTableView::item:hover{background:rgba(255,255,255,18)}
QListView::item:selected,QTreeView::item:selected,QTableView::item:selected{background:rgba(240,113,61,58);color:#ffe0ce}
QHeaderView::section{background:rgba(255,255,255,12);color:#d5deea;border:0;border-bottom:1px solid rgba(255,255,255,35);padding:9px;font-weight:700}
QStatusBar{background:rgba(24,32,43,225);border-top:1px solid rgba(255,255,255,25);color:#aebdce}
QProgressBar{background:rgba(255,255,255,12);border:1px solid rgba(255,255,255,35);border-radius:7px;text-align:center;min-height:14px}
QProgressBar::chunk{background:#ef713d;border-radius:6px}
QScrollBar:vertical{background:transparent;width:10px;margin:2px}
QScrollBar::handle:vertical{background:rgba(190,205,222,105);border-radius:5px;min-height:28px}
QScrollBar::handle:vertical:hover{background:#ef7945}
QScrollBar::add-line:vertical,QScrollBar::sub-line:vertical{height:0}
QScrollBar:horizontal{background:transparent;height:10px;margin:2px}
QScrollBar::handle:horizontal{background:rgba(190,205,222,105);border-radius:5px;min-width:28px}
QScrollBar::handle:horizontal:hover{background:#ef7945}
QScrollBar::add-line:horizontal,QScrollBar::sub-line:horizontal{width:0}
QToolTip{background:rgba(35,45,59,245);color:#f3f5f8;border:1px solid rgba(255,255,255,55);padding:7px;border-radius:8px})VOLCANO");
}
QString FreesmTheme::tooltip()
{
    return "";
}
