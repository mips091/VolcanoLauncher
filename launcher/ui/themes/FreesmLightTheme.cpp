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
    return QStringLiteral(R"VOLCANO(QMainWindow,QDialog,QWizard,QDockWidget{background:rgba(255,242,245,242);color:#38232b}
QWidget#centralWidget{border-image:url(:/backgrounds/volcano-wave) 0 0 0 0 stretch stretch}
QWidget#centralWidget QTreeView,QWidget#centralWidget QListView{background:rgba(255,247,249,125);border:0}
QWidget{color:#38232b;font-family:"Inter","Noto Sans","Segoe UI",sans-serif;font-size:9pt}
QFrame#volcanoHero{background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 rgba(255,255,255,238),stop:0.35 rgba(255,255,255,180),stop:1 rgba(255,219,228,175));border:1px solid rgba(255,255,255,245);border-top:1px solid #fff;border-radius:17px;margin:5px 7px 4px}
QLabel#volcanoBrandTitle{font-size:14pt;font-weight:800;letter-spacing:.6px;color:#49212e}
QLabel#volcanoBrandSubtitle{font-size:8pt;color:#805d69}
QLabel#volcanoBrandTag{color:#a62e4b;background:rgba(240,65,105,22);border:1px solid rgba(195,57,87,75);border-radius:11px;padding:5px 10px;font-size:7pt;font-weight:700}
QMenuBar{background:rgba(255,248,250,220);border-bottom:1px solid rgba(255,255,255,225);padding:3px 7px}
QMenuBar::item{padding:6px 9px;border-radius:8px} QMenuBar::item:selected{background:rgba(220,45,85,20);color:#a62e4b}
QMenu{background:rgba(255,249,251,250);border:1px solid rgba(255,255,255,245);padding:5px;border-radius:12px}
QMenu::item{padding:7px 24px 7px 10px;border-radius:7px} QMenu::item:selected{background:rgba(220,45,85,22);color:#a62e4b}
QToolBar{background:rgba(255,248,250,215);border:0;border-bottom:1px solid rgba(255,255,255,220);spacing:4px;padding:3px 5px}
QToolBar::separator{background:rgba(100,65,78,45);width:1px;height:19px;margin:3px 5px}
QToolButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 rgba(255,255,255,245),stop:1 rgba(255,255,255,125));border:1px solid rgba(255,255,255,235);border-top:1px solid #fff;border-radius:10px;padding:4px 7px;color:#492d38}
QToolButton:hover{background:#fff;border-color:#e99aac;color:#a62e4b}
QToolButton:pressed,QToolButton:checked,QToolButton:on{background:rgba(220,45,85,25);border-color:rgba(190,45,80,100);color:#a62e4b}
QPushButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 rgba(255,255,255,245),stop:1 rgba(255,255,255,150));border:1px solid rgba(185,150,162,100);border-top:1px solid #fff;border-radius:10px;padding:5px 10px;color:#492d38}
QPushButton:hover{background:#fff;border-color:#df7892}
QPushButton:pressed{background:rgba(220,45,85,28);padding:5px 10px}
QPushButton:default{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #ff829c,stop:1 #d92950);border-color:#ffb5c5;color:#fff;font-weight:800}
QLineEdit,QPlainTextEdit,QTextEdit,QSpinBox,QDoubleSpinBox,QComboBox,QDateEdit,QTimeEdit{background:rgba(255,255,255,220);border:1px solid rgba(160,115,130,95);border-top:1px solid #fff;border-radius:10px;padding:5px 8px;selection-background-color:#d92950;selection-color:#fff}
QLineEdit:focus,QPlainTextEdit:focus,QTextEdit:focus,QSpinBox:focus,QComboBox:focus{border:1px solid #d92950;background:#fff}
QGroupBox{border:1px solid rgba(255,255,255,230);border-top:1px solid #fff;border-radius:13px;margin-top:12px;padding:9px 8px 7px;background:rgba(255,255,255,120)}
QGroupBox::title{subcontrol-origin:margin;left:12px;padding:0 7px;color:#a62e4b;font-weight:700}
QTabWidget::pane{border:1px solid rgba(255,255,255,235);border-radius:12px;background:rgba(255,250,251,185);top:-1px}
QTabBar::tab{background:rgba(255,255,255,130);border:1px solid rgba(180,140,155,70);padding:6px 10px;margin-right:3px;border-top-left-radius:9px;border-top-right-radius:9px}
QTabBar::tab:selected{background:rgba(220,45,85,22);color:#a62e4b;border-bottom-color:#d92950}
QListView,QTreeView,QTableView{background:rgba(255,250,251,190);alternate-background-color:rgba(255,255,255,115);border:1px solid rgba(255,255,255,235);border-top:1px solid #fff;border-radius:12px;outline:0;gridline-color:rgba(120,75,90,35)}
QListView::item,QTreeView::item,QTableView::item{padding:4px;border-radius:7px}
QListView::item:hover,QTreeView::item:hover,QTableView::item:hover{background:rgba(220,45,85,16)}
QListView::item:selected,QTreeView::item:selected,QTableView::item:selected{background:rgba(220,45,85,28);color:#7e233c}
QHeaderView::section{background:rgba(255,255,255,175);color:#68404e;border:0;border-bottom:1px solid rgba(170,125,140,70);padding:7px;font-weight:700}
QStatusBar{background:rgba(255,248,250,220);border-top:1px solid rgba(255,255,255,225);color:#805d69}
QProgressBar{background:rgba(255,255,255,145);border:1px solid rgba(180,140,155,90);border-radius:7px;text-align:center;min-height:12px}
QProgressBar::chunk{background:#d92950;border-radius:6px}
QScrollBar:vertical{background:transparent;width:8px;margin:2px}
QScrollBar::handle:vertical{background:rgba(130,85,100,95);border-radius:4px;min-height:26px}
QScrollBar::handle:vertical:hover{background:#d92950}
QScrollBar::add-line:vertical,QScrollBar::sub-line:vertical{height:0}
QScrollBar:horizontal{background:transparent;height:8px;margin:2px}
QScrollBar::handle:horizontal{background:rgba(130,85,100,95);border-radius:4px;min-width:26px}
QScrollBar::handle:horizontal:hover{background:#d92950}
QScrollBar::add-line:horizontal,QScrollBar::sub-line:horizontal{width:0}
QToolTip{background:rgba(255,250,251,248);color:#492d38;border:1px solid rgba(255,255,255,245);padding:6px;border-radius:8px})VOLCANO");
}
QString FreesmLightTheme::tooltip()
{
    return "";
}
