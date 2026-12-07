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
#include "FreesmLightTheme.h"

#include <QObject>

QString FreesmLightTheme::id()
{
    return "freesm-light";
}

QString FreesmLightTheme::name()
{
    return QObject::tr("Volcano Light");
}

QPalette FreesmLightTheme::colorScheme()
{
    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(243, 245, 247));
    darkPalette.setColor(QPalette::WindowText, QColor(32, 40, 50));
    darkPalette.setColor(QPalette::Base, QColor(243, 245, 247));
    darkPalette.setColor(QPalette::AlternateBase, QColor(243, 245, 247));
    darkPalette.setColor(QPalette::ToolTipBase, QColor(83, 96, 110));
    darkPalette.setColor(QPalette::ToolTipText, QColor(83, 96, 110));
    darkPalette.setColor(QPalette::Text, QColor(32, 40, 50));
    darkPalette.setColor(QPalette::Button, QColor(233, 101, 50));
    darkPalette.setColor(QPalette::ButtonText, QColor(32, 40, 50));
    darkPalette.setColor(QPalette::BrightText, QColor(32, 40, 50));
    darkPalette.setColor(QPalette::Link, QColor(233, 101, 50));
    darkPalette.setColor(QPalette::Highlight, QColor(233, 101, 50));
    darkPalette.setColor(QPalette::HighlightedText, QColor(110, 122, 134));
    darkPalette.setColor(QPalette::PlaceholderText, QColor(110, 122, 134));
    return fadeInactive(darkPalette, fadeAmount(), fadeColor());
}

double FreesmLightTheme::fadeAmount()
{
    return 0.5;
}

QColor FreesmLightTheme::fadeColor()
{
    return QColor(255, 255, 255);
}

bool FreesmLightTheme::hasStyleSheet()
{
    return true;
}

QString FreesmLightTheme::appStyleSheet()
{
    return QStringLiteral(R"VOLCANO(QMainWindow,QDialog,QWizard,QDockWidget{background:qradialgradient(cx:0.78,cy:0.08,radius:1.25,fx:0.78,fy:0.08,stop:0 #ffd0c0,stop:0.25 #e9a49b,stop:0.58 #e9d5d2,stop:1 #edf0f4)}\nQWidget#centralWidget{background:qradialgradient(cx:0.78,cy:0.08,radius:1.25,fx:0.78,fy:0.08,stop:0 #e98b7d,stop:0.26 #bd6563,stop:0.58 #63323d,stop:1 #26232d)}\nQWidget#centralWidget QTreeView,QWidget#centralWidget QListView{background:transparent;border:0}
QWidget{color:#263443;font-family:"Inter","Noto Sans","Segoe UI",sans-serif;font-size:10pt}
QFrame#volcanoHero{background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 rgba(255,255,255,245),stop:0.5 rgba(255,255,255,175),stop:1 rgba(255,218,201,205));border:1px solid rgba(255,255,255,245);border-top:1px solid #fff;border-radius:20px;margin:12px 14px 8px}
QLabel#volcanoBrandTitle{font-size:15pt;font-weight:800;letter-spacing:1px;color:#263443}
QLabel#volcanoBrandSubtitle{font-size:9pt;color:#69798a}
QLabel#volcanoBrandTag{color:#b94d25;background:rgba(240,113,61,24);border:1px solid rgba(220,103,54,65);border-radius:12px;padding:8px 13px;font-size:8pt;font-weight:700}
QMenuBar{background:rgba(255,255,255,225);border-bottom:1px solid rgba(255,255,255,180);padding:6px 10px}
QMenuBar::item{padding:8px 12px;border-radius:9px} QMenuBar::item:selected{background:rgba(230,101,50,22);color:#a94420}
QMenu{background:rgba(250,252,255,248);border:1px solid rgba(255,255,255,220);padding:7px;border-radius:13px}
QMenu::item{padding:9px 28px 9px 13px;border-radius:8px} QMenu::item:selected{background:rgba(230,101,50,25);color:#a94420}
QToolBar{background:rgba(255,255,255,220);border:0;border-bottom:1px solid rgba(255,255,255,190);spacing:8px;padding:10px 14px}
QToolBar::separator{background:rgba(75,91,108,45);width:1px;height:22px;margin:4px 8px}
QToolButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 rgba(255,255,255,220),stop:1 rgba(255,255,255,105));border:1px solid rgba(255,255,255,210);border-top:1px solid #fff;border-radius:13px;padding:9px 12px;color:#344454}
QToolButton:hover{background:rgba(255,255,255,220);border-color:#e8a07c;color:#a94420}
QToolButton:pressed,QToolButton:checked,QToolButton:on{background:rgba(230,101,50,32);border-color:rgba(210,91,43,100);color:#a94420}
QPushButton{background:rgba(255,255,255,205);border:1px solid rgba(165,180,195,110);border-radius:11px;padding:9px 17px;color:#263443}
QPushButton:hover{background:#fff;border-color:#e9784a}
QPushButton:pressed{background:rgba(230,101,50,30);padding-top:10px;padding-bottom:8px}
QPushButton:default{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #ff9a65,stop:1 #e85f2e);border-color:#ffb184;color:#211710;font-weight:800}
QLineEdit,QPlainTextEdit,QTextEdit,QSpinBox,QDoubleSpinBox,QComboBox,QDateEdit,QTimeEdit{background:rgba(255,255,255,220);border:1px solid rgba(165,180,195,115);border-radius:10px;padding:8px 10px;selection-background-color:#e96532;selection-color:#fff}
QLineEdit:focus,QPlainTextEdit:focus,QTextEdit:focus,QSpinBox:focus,QComboBox:focus{border:1px solid #e96532;background:#fff}
QGroupBox{border:1px solid rgba(165,180,195,100);border-radius:14px;margin-top:18px;padding:15px 11px 11px;background:rgba(255,255,255,135)}
QGroupBox::title{subcontrol-origin:margin;left:13px;padding:0 8px;color:#b94d25;font-weight:700}
QTabWidget::pane{border:1px solid rgba(165,180,195,100);border-radius:12px;background:rgba(255,255,255,165)}
QTabBar::tab{background:rgba(255,255,255,125);border:1px solid rgba(165,180,195,65);padding:10px 16px;margin-right:4px;border-top-left-radius:9px;border-top-right-radius:9px}
QTabBar::tab:selected{background:rgba(230,101,50,25);color:#a94420;border-bottom-color:#e96532}
QListView,QTreeView,QTableView{background:rgba(255,255,255,168);alternate-background-color:rgba(255,255,255,105);border:1px solid rgba(255,255,255,220);border-top:1px solid #fff;border-radius:15px;outline:0;gridline-color:rgba(120,140,160,45)}
QListView::item,QTreeView::item,QTableView::item{padding:8px;border-radius:7px}
QListView::item:hover,QTreeView::item:hover,QTableView::item:hover{background:rgba(230,101,50,18)}
QListView::item:selected,QTreeView::item:selected,QTableView::item:selected{background:rgba(230,101,50,32);color:#873b1d}
QHeaderView::section{background:rgba(238,243,248,220);color:#4a5968;border:0;border-bottom:1px solid rgba(165,180,195,90);padding:9px;font-weight:700}
QStatusBar{background:rgba(255,255,255,220);border-top:1px solid rgba(255,255,255,180);color:#66727e}
QProgressBar{background:rgba(255,255,255,150);border:1px solid rgba(165,180,195,100);border-radius:7px;text-align:center;min-height:14px}
QProgressBar::chunk{background:#e96532;border-radius:6px}
QScrollBar:vertical{background:transparent;width:10px;margin:2px}
QScrollBar::handle:vertical{background:rgba(100,120,140,90);border-radius:5px;min-height:28px}
QScrollBar::handle:vertical:hover{background:#e96532}
QScrollBar::add-line:vertical,QScrollBar::sub-line:vertical{height:0}
QScrollBar:horizontal{background:transparent;height:10px;margin:2px}
QScrollBar::handle:horizontal{background:rgba(100,120,140,90);border-radius:5px;min-width:28px}
QScrollBar::handle:horizontal:hover{background:#e96532}
QScrollBar::add-line:horizontal,QScrollBar::sub-line:horizontal{width:0}
QToolTip{background:rgba(255,255,255,245);color:#344454;border:1px solid rgba(165,180,195,125);padding:7px;border-radius:8px})VOLCANO");
}
QString FreesmLightTheme::tooltip()
{
    return "";
}
