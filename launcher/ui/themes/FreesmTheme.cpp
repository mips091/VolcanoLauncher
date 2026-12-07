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
    return QStringLiteral(R"VOLCANO(QMainWindow,QDialog,QWizard,QDockWidget{background:rgba(17,9,17,232);color:#f8edf1}
QWidget#centralWidget{border-image:url(:/backgrounds/volcano-marbled) 0 0 0 0 stretch stretch}
QWidget#centralWidget QTreeView,QWidget#centralWidget QListView{background:rgba(15,10,17,105);border:0}
QWidget{color:#f5edf1;font-family:"Inter","Noto Sans","Segoe UI",sans-serif;font-size:8.5pt}
QFrame#volcanoHero{background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 rgba(255,255,255,42),stop:0.25 rgba(255,255,255,12),stop:0.62 rgba(42,12,25,125),stop:1 rgba(105,20,39,112));border:1px solid rgba(255,255,255,78);border-top:1px solid rgba(255,255,255,130);border-radius:14px;margin:4px 6px 3px}
QLabel#volcanoBrandTitle{font-size:14pt;font-weight:800;letter-spacing:.6px;color:#fff5f6}
QLabel#volcanoBrandSubtitle{font-size:8pt;color:#e2c8d0}
QLabel#volcanoBrandTag{color:#ffd8df;background:rgba(255,72,105,35);border:1px solid rgba(255,190,202,105);border-radius:11px;padding:5px 10px;font-size:7pt;font-weight:700}
QMenuBar{background:rgba(24,13,22,205);border-bottom:1px solid rgba(255,255,255,35);padding:3px 7px}
QMenuBar::item{padding:6px 9px;border-radius:8px} QMenuBar::item:selected{background:rgba(255,255,255,24);color:#ffb7c5}
QMenu{background:rgba(34,18,30,248);border:1px solid rgba(255,255,255,70);padding:5px;border-radius:12px}
QMenu::item{padding:7px 24px 7px 10px;border-radius:7px} QMenu::item:selected{background:rgba(255,73,108,48);color:#ffd7df}
QToolBar{background:rgba(26,13,24,150);border:0;border-bottom:1px solid rgba(255,255,255,35);spacing:3px;padding:2px 4px}
QToolBar::separator{background:rgba(255,255,255,45);width:1px;height:19px;margin:3px 5px}
QToolButton{background:rgba(255,255,255,18);border:1px solid rgba(255,255,255,48);border-top:1px solid rgba(255,255,255,90);border-radius:9px;padding:3px 6px;color:#f8edf1}
QToolButton:hover{background:rgba(255,255,255,52);border-color:rgba(255,170,190,170);color:#fff}
QToolButton:pressed,QToolButton:checked,QToolButton:on{background:rgba(255,65,105,75);border-color:rgba(255,170,190,160);color:#ffe0e6}
QPushButton{background:rgba(255,255,255,20);border:1px solid rgba(255,255,255,65);border-top:1px solid rgba(255,255,255,105);border-radius:9px;padding:4px 8px;color:#fff3f6}
QPushButton:hover{background:rgba(255,255,255,58);border-color:rgba(255,170,190,180)}
QPushButton:pressed{background:rgba(255,65,105,80);padding:5px 10px}
QPushButton:default{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #ff829c,stop:1 #d92950);border-color:#ffb5c5;color:#260b14;font-weight:800}
QLineEdit,QPlainTextEdit,QTextEdit,QSpinBox,QDoubleSpinBox,QComboBox,QDateEdit,QTimeEdit{background:rgba(15,9,17,165);border:1px solid rgba(255,255,255,48);border-radius:9px;padding:4px 7px;selection-background-color:#e83d64;selection-color:#fff}
QLineEdit:focus,QPlainTextEdit:focus,QTextEdit:focus,QSpinBox:focus,QComboBox:focus{border:1px solid #ff829c;background:rgba(34,13,25,225)}
QGroupBox{border:1px solid rgba(255,255,255,40);border-radius:11px;margin-top:11px;padding:8px 7px 6px;background:rgba(255,255,255,10)}
QGroupBox::title{subcontrol-origin:margin;left:12px;padding:0 7px;color:#ffb7c5;font-weight:700}
QTabWidget::pane{border:1px solid rgba(255,255,255,42);border-radius:10px;background:rgba(18,10,18,125);top:-1px}
QTabBar::tab{background:rgba(255,255,255,10);border:1px solid rgba(255,255,255,32);padding:6px 10px;margin-right:3px;border-top-left-radius:9px;border-top-right-radius:9px}
QTabBar::tab:selected{background:rgba(255,65,105,45);color:#ffd7df;border-bottom-color:#ff7894}
QListView,QTreeView,QTableView{background:rgba(15,10,18,125);alternate-background-color:rgba(255,255,255,8);border:1px solid rgba(255,255,255,45);border-radius:10px;outline:0;gridline-color:rgba(255,255,255,18)}
QListView::item,QTreeView::item,QTableView::item{padding:4px;border-radius:7px}
QListView::item:hover,QTreeView::item:hover,QTableView::item:hover{background:rgba(255,255,255,22)}
QListView::item:selected,QTreeView::item:selected,QTableView::item:selected{background:rgba(255,65,105,65);color:#ffe6eb}
QHeaderView::section{background:rgba(255,255,255,14);color:#e9d6dd;border:0;border-bottom:1px solid rgba(255,255,255,42);padding:7px;font-weight:700}
QStatusBar{background:rgba(24,13,22,165);border-top:1px solid rgba(255,255,255,28);color:#d4bdc7}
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

QFrame#volcanoSidebar{background:rgba(27,13,31,178);border:1px solid rgba(255,255,255,65);border-top:1px solid rgba(255,255,255,105);border-radius:18px}
QFrame#volcanoDashboard{background:rgba(28,14,31,150);border:1px solid rgba(255,255,255,55);border-top:1px solid rgba(255,255,255,100);border-radius:18px}
QLabel#volcanoSideCaption{color:#c89fb8;font-size:7pt;font-weight:800;letter-spacing:1.2px;padding:5px 4px}
QLabel#volcanoSideFooter{color:#b58da5;font-size:7pt;padding:8px 4px;border-top:1px solid rgba(255,255,255,28)}
QLabel#volcanoDashboardTitle{color:#fff5fa;font-size:19pt;font-weight:800;letter-spacing:-.4px}
QLabel#volcanoDashboardSubtitle{color:#d0b8c8;font-size:8.5pt}
QToolButton[volcanoNavItem="true"]{text-align:left;background:transparent;border:1px solid transparent;border-radius:10px;padding:8px 9px;color:#eadbe6}
QToolButton[volcanoNavItem="true"]:hover{background:rgba(255,255,255,35);border:1px solid rgba(255,255,255,55);color:#fff}
QToolButton[volcanoNavItem="true"][selected="true"],QToolButton[volcanoNavItem="true"]:checked{background:rgba(239,58,105,75);border:1px solid rgba(255,170,194,100);color:#fff}
QToolButton#volcanoQuickCard{background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 rgba(255,255,255,48),stop:1 rgba(255,255,255,12));border:1px solid rgba(255,255,255,65);border-top:1px solid rgba(255,255,255,115);border-radius:13px;padding:9px 12px;text-align:left;color:#fff0f5;font-weight:700}
QToolButton#volcanoQuickCard:hover{background:rgba(255,255,255,65);border-color:rgba(255,170,194,150)}
QToolButton#volcanoQuickCard:pressed{background:rgba(239,58,105,85)}
QPushButton#volcanoPrimaryButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #ff829f,stop:1 #d92d59);border:1px solid rgba(255,205,218,170);border-radius:10px;padding:7px 13px;color:#2b0d1b;font-weight:800}
QPushButton#volcanoPrimaryButton:hover{background:#ff9db4}
QWidget#volcanoInstanceLibrary{background:rgba(18,9,20,92);border:1px solid rgba(255,255,255,38);border-radius:13px}
QToolTip{background:rgba(35,17,29,248);color:#fff4f6;border:1px solid rgba(255,255,255,75);padding:6px;border-radius:8px}
QToolBar#volcanoTopBar{background:rgba(18,10,19,218);border:0;border-bottom:1px solid rgba(255,255,255,48);spacing:7px;padding:6px 12px}
QToolBar#volcanoTopBar QToolButton{background:rgba(255,255,255,15);border:1px solid rgba(255,255,255,38);border-radius:10px;padding:6px 10px;min-height:25px;color:#f9edf2}
QToolBar#volcanoTopBar QToolButton:hover{background:rgba(255,255,255,40);border-color:rgba(255,154,180,135)}
QWidget#volcanoBrand{background:transparent}
QLabel#volcanoBrandName{font-size:13pt;font-weight:900;letter-spacing:1.4px;color:#fff4f7}
QLabel#volcanoBrandTagline{font-size:7pt;font-weight:800;letter-spacing:1.5px;color:#ff8da8;padding-top:5px}
QToolBar#instanceToolBar{background:rgba(17,9,18,225);border:0;border-top:1px solid rgba(255,255,255,45);spacing:6px;padding:6px 12px}
QToolBar#instanceToolBar QToolButton{background:rgba(255,255,255,14);border:1px solid rgba(255,255,255,38);border-radius:9px;padding:5px 10px;min-height:26px;color:#f6eaf0}
QToolBar#instanceToolBar QToolButton:hover{background:rgba(255,255,255,40);border-color:rgba(255,145,170,140)}
QFrame#volcanoDashboard{background:rgba(25,10,23,160);border:1px solid rgba(255,255,255,70);border-top:1px solid rgba(255,255,255,125);border-radius:22px}
QLabel#volcanoEyebrow{font-size:7pt;font-weight:900;letter-spacing:2px;color:#ff91aa}
QLabel#volcanoDashboardTitle{font-size:23pt;font-weight:900;letter-spacing:-.7px;color:#fff7fa}
QLabel#volcanoDashboardSubtitle{font-size:9pt;color:#d7b9c7}
QLabel#volcanoSectionTitle{font-size:8pt;font-weight:900;letter-spacing:1.5px;color:#ffc0cf}
QLabel#volcanoSectionHint{font-size:8pt;color:#c6a5b5}
QToolButton#volcanoQuickCard{background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 rgba(255,255,255,48),stop:1 rgba(255,255,255,13));border:1px solid rgba(255,255,255,68);border-top:1px solid rgba(255,255,255,130);border-radius:14px;padding:10px 15px;text-align:left;color:#fff4f7;font-size:9pt;font-weight:800}
QToolButton#volcanoQuickCard:hover{background:rgba(255,255,255,62);border-color:rgba(255,170,190,175)}
QPushButton#volcanoPrimaryButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #ff91aa,stop:1 #d82b56);border:1px solid rgba(255,220,230,190);border-radius:12px;padding:8px 16px;color:#2b0b17;font-size:9pt;font-weight:900}
QWidget#volcanoInstanceLibrary{background:rgba(12,7,14,65);border:1px solid rgba(255,255,255,35);border-radius:15px}
QStatusBar{background:rgba(17,9,18,225);border-top:1px solid rgba(255,255,255,38)}

QWidget#centralWidget{border-image:url(:/backgrounds/volcano-marbled) 0 0 0 0 stretch stretch}
QFrame#volcanoGlassShell{background:rgba(28,17,39,178);border:1px solid rgba(255,255,255,105);border-top:1px solid rgba(255,255,255,175);border-radius:24px}
QFrame#volcanoGlassSidebar,QFrame#volcanoGlassTools{background:rgba(23,14,36,155);border:0}
QFrame#volcanoGlassSidebar{border-top-left-radius:23px;border-bottom-left-radius:23px;border-right:1px solid rgba(255,255,255,55)}
QFrame#volcanoGlassTools{border-top-right-radius:23px;border-bottom-right-radius:23px;border-left:1px solid rgba(255,255,255,55)}
QWidget#volcanoGlassCenter{background:rgba(44,24,56,75)}
QLabel#volcanoGlassBrand{font-size:22pt;font-weight:900;letter-spacing:1.2px;color:#fff5ff}
QLabel#volcanoGlassCaption{font-size:7pt;font-weight:800;letter-spacing:1.6px;color:#d9a8df}
QLabel#volcanoGlassSection{font-size:7pt;font-weight:900;letter-spacing:1.6px;color:#c99bd7;padding:8px 3px 3px}
QToolButton#volcanoGlassNavItem{background:transparent;border:1px solid transparent;border-radius:11px;padding:9px 10px;text-align:left;color:#eee1f3;font-size:9pt}
QToolButton#volcanoGlassNavItem:hover{background:rgba(255,255,255,40);border-color:rgba(255,255,255,65)}
QToolButton#volcanoGlassNavActive{background:rgba(255,255,255,52);border:1px solid rgba(255,255,255,90);border-radius:11px;padding:9px 10px;text-align:left;color:#fff;font-weight:800}
QFrame#volcanoGlassDivider{background:rgba(255,255,255,55);max-height:1px;border:0}
QLabel#volcanoGlassEyebrow{font-size:7pt;font-weight:900;letter-spacing:2px;color:#e3a5e3}
QLabel#volcanoGlassTitle{font-size:23pt;font-weight:900;letter-spacing:-.7px;color:#fff7ff}
QLabel#volcanoGlassSubtitle{font-size:9pt;color:#d8c0df}
QLabel#volcanoGlassSectionTitle{font-size:8pt;font-weight:900;letter-spacing:1.4px;color:#f0d7f4}
QLabel#volcanoGlassHint{font-size:8pt;color:#c9b2d2}
QToolButton#volcanoGlassFeature{background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 rgba(255,255,255,75),stop:.45 rgba(255,255,255,28),stop:1 rgba(120,58,145,90));border:1px solid rgba(255,255,255,90);border-top:1px solid rgba(255,255,255,155);border-radius:15px;padding:12px 14px;text-align:left;color:#fff7ff;font-size:9pt;font-weight:800}
QToolButton#volcanoGlassFeature:hover{background:rgba(255,255,255,82);border-color:rgba(255,255,255,175)}
QToolButton#volcanoGlassAction{background:rgba(255,255,255,24);border:1px solid rgba(255,255,255,60);border-radius:11px;padding:8px 9px;text-align:left;color:#f9efff;font-size:8.5pt}
QToolButton#volcanoGlassAction:hover{background:rgba(255,255,255,65);border-color:rgba(255,255,255,135)}
QPushButton#volcanoGlassPrimary{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #f5a5e8,stop:1 #9e4eb8);border:1px solid rgba(255,255,255,185);border-radius:12px;padding:8px 15px;color:#28102e;font-weight:900}
QPushButton#volcanoGlassPrimary:hover{background:#ffc1f0}
QWidget#volcanoGlassInstanceView{background:rgba(15,8,24,70);border:1px solid rgba(255,255,255,48);border-radius:15px}
QWidget#volcanoGlassInstanceView QListView,QWidget#volcanoGlassInstanceView QTreeView{background:transparent;border:0}
QFrame#volcanoGlassDock{background:rgba(12,8,20,145);border:0;border-top:1px solid rgba(255,255,255,65);border-bottom-left-radius:23px;border-bottom-right-radius:23px}
QLabel#volcanoGlassDockTitle{font-size:9pt;font-weight:900;color:#fff4ff}
QToolButton#volcanoGlassDockButton{background:rgba(255,255,255,25);border:1px solid rgba(255,255,255,65);border-radius:12px;color:#fff}
QToolButton#volcanoGlassDockButton:hover{background:rgba(255,255,255,72);border-color:rgba(255,255,255,145)}
)VOLCANO");
}
QString FreesmTheme::tooltip()
{
    return "";
}
