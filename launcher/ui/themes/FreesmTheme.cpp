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
    return QStringLiteral(R"VOLCANO(QMainWindow,QDialog,QWizard,QDockWidget{background:rgba(17,10,17,242);color:#f5edf1}
QWidget#centralWidget{border-image:url(:/backgrounds/volcano-wave) 0 0 0 0 stretch stretch}
QWidget#centralWidget QTreeView,QWidget#centralWidget QListView{background:rgba(15,10,17,105);border:0}
QWidget{color:#f5edf1;font-family:"Inter","Noto Sans","Segoe UI",sans-serif;font-size:9pt}
QFrame#volcanoHero{background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 rgba(255,255,255,56),stop:0.18 rgba(255,255,255,20),stop:0.55 rgba(45,12,26,165),stop:1 rgba(115,18,39,145));border:1px solid rgba(255,255,255,105);border-top:1px solid rgba(255,255,255,170);border-radius:17px;margin:5px 7px 4px}
QLabel#volcanoBrandTitle{font-size:14pt;font-weight:800;letter-spacing:.6px;color:#fff5f6}
QLabel#volcanoBrandSubtitle{font-size:8pt;color:#e2c8d0}
QLabel#volcanoBrandTag{color:#ffd8df;background:rgba(255,72,105,35);border:1px solid rgba(255,190,202,105);border-radius:11px;padding:5px 10px;font-size:7pt;font-weight:700}
QMenuBar{background:rgba(24,13,22,205);border-bottom:1px solid rgba(255,255,255,35);padding:3px 7px}
QMenuBar::item{padding:6px 9px;border-radius:8px} QMenuBar::item:selected{background:rgba(255,255,255,24);color:#ffb7c5}
QMenu{background:rgba(34,18,30,248);border:1px solid rgba(255,255,255,70);padding:5px;border-radius:12px}
QMenu::item{padding:7px 24px 7px 10px;border-radius:7px} QMenu::item:selected{background:rgba(255,73,108,48);color:#ffd7df}
QToolBar{background:rgba(27,14,25,176);border:0;border-bottom:1px solid rgba(255,255,255,45);spacing:4px;padding:3px 5px}
QToolBar::separator{background:rgba(255,255,255,45);width:1px;height:19px;margin:3px 5px}
QToolButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 rgba(255,255,255,38),stop:1 rgba(255,255,255,8));border:1px solid rgba(255,255,255,55);border-top:1px solid rgba(255,255,255,110);border-radius:10px;padding:4px 7px;color:#f8edf1}
QToolButton:hover{background:rgba(255,255,255,52);border-color:rgba(255,170,190,170);color:#fff}
QToolButton:pressed,QToolButton:checked,QToolButton:on{background:rgba(255,65,105,75);border-color:rgba(255,170,190,160);color:#ffe0e6}
QPushButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 rgba(255,255,255,48),stop:1 rgba(255,255,255,12));border:1px solid rgba(255,255,255,78);border-top:1px solid rgba(255,255,255,130);border-radius:10px;padding:5px 10px;color:#fff4f6}
QPushButton:hover{background:rgba(255,255,255,58);border-color:rgba(255,170,190,180)}
QPushButton:pressed{background:rgba(255,65,105,80);padding:5px 10px}
QPushButton:default{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #ff829c,stop:1 #d92950);border-color:#ffb5c5;color:#260b14;font-weight:800}
QLineEdit,QPlainTextEdit,QTextEdit,QSpinBox,QDoubleSpinBox,QComboBox,QDateEdit,QTimeEdit{background:rgba(17,10,19,185);border:1px solid rgba(255,255,255,55);border-top:1px solid rgba(255,255,255,95);border-radius:10px;padding:5px 8px;selection-background-color:#e83d64;selection-color:#fff}
QLineEdit:focus,QPlainTextEdit:focus,QTextEdit:focus,QSpinBox:focus,QComboBox:focus{border:1px solid #ff829c;background:rgba(34,13,25,225)}
QGroupBox{border:1px solid rgba(255,255,255,48);border-top:1px solid rgba(255,255,255,90);border-radius:13px;margin-top:12px;padding:9px 8px 7px;background:rgba(255,255,255,13)}
QGroupBox::title{subcontrol-origin:margin;left:12px;padding:0 7px;color:#ffb7c5;font-weight:700}
QTabWidget::pane{border:1px solid rgba(255,255,255,52);border-radius:12px;background:rgba(20,11,20,155);top:-1px}
QTabBar::tab{background:rgba(255,255,255,10);border:1px solid rgba(255,255,255,32);padding:6px 10px;margin-right:3px;border-top-left-radius:9px;border-top-right-radius:9px}
QTabBar::tab:selected{background:rgba(255,65,105,45);color:#ffd7df;border-bottom-color:#ff7894}
QListView,QTreeView,QTableView{background:rgba(15,10,18,155);alternate-background-color:rgba(255,255,255,10);border:1px solid rgba(255,255,255,55);border-top:1px solid rgba(255,255,255,95);border-radius:12px;outline:0;gridline-color:rgba(255,255,255,22)}
QListView::item,QTreeView::item,QTableView::item{padding:4px;border-radius:7px}
QListView::item:hover,QTreeView::item:hover,QTableView::item:hover{background:rgba(255,255,255,22)}
QListView::item:selected,QTreeView::item:selected,QTableView::item:selected{background:rgba(255,65,105,65);color:#ffe6eb}
QHeaderView::section{background:rgba(255,255,255,14);color:#e9d6dd;border:0;border-bottom:1px solid rgba(255,255,255,42);padding:7px;font-weight:700}
QStatusBar{background:rgba(24,13,22,205);border-top:1px solid rgba(255,255,255,32);color:#d4bdc7}
QProgressBar{background:rgba(255,255,255,13);border:1px solid rgba(255,255,255,48);border-radius:7px;text-align:center;min-height:12px}
QProgressBar::chunk{background:#f04469;border-radius:6px}
QScrollBar:vertical{background:transparent;width:8px;margin:2px}
QScrollBar::handle:vertical{background:rgba(235,198,211,115);border-radius:4px;min-height:26px}
QScrollBar::handle:vertical:hover{background:#ff7894}
QScrollBar::add-line:vertical,QScrollBar::sub-line:vertical{height:0}
QScrollBar:horizontal{background:transparent;height:8px;margin:2px}
QScrollBar::handle:horizontal{background:rgba(235,198,211,115);border-radius:4px;min-width:26px}
QScrollBar::handle:horizontal:hover{background:#ff7894}
QScrollBar::add-line:horizontal,QScrollBar::sub-line:horizontal{width:0}
QToolTip{background:rgba(35,17,29,248);color:#fff4f6;border:1px solid rgba(255,255,255,75);padding:6px;border-radius:8px})VOLCANO");
}
QString FreesmTheme::tooltip()
{
    return "";
}
