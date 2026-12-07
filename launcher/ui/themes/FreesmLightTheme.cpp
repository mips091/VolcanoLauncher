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
    return QStringLiteral(R"VOLCANO(QMainWindow,QDialog,QWizard,QDockWidget{background:rgba(238,226,231,242);color:#30212a}
QWidget#centralWidget{border-image:url(:/backgrounds/volcano-marbled) 0 0 0 0 stretch stretch}
QWidget#centralWidget QTreeView,QWidget#centralWidget QListView{background:rgba(255,247,249,125);border:0}
QWidget{color:#30212a;font-family:"Inter","Noto Sans","Segoe UI",sans-serif;font-size:8.5pt}
QFrame#volcanoHero{background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 rgba(255,255,255,225),stop:0.35 rgba(255,247,249,185),stop:1 rgba(224,190,202,165));border:1px solid rgba(255,255,255,245);border-top:1px solid #fff;border-radius:14px;margin:4px 6px 3px}
QLabel#volcanoBrandTitle{font-size:14pt;font-weight:800;letter-spacing:.6px;color:#3b202b}
QLabel#volcanoBrandSubtitle{font-size:8pt;color:#634b56}
QLabel#volcanoBrandTag{color:#a62e4b;background:rgba(240,65,105,22);border:1px solid rgba(195,57,87,75);border-radius:11px;padding:5px 10px;font-size:7pt;font-weight:700}
QMenuBar{background:rgba(255,248,250,220);border-bottom:1px solid rgba(255,255,255,225);padding:3px 7px}
QMenuBar::item{padding:6px 9px;border-radius:8px} QMenuBar::item:selected{background:rgba(220,45,85,20);color:#a62e4b}
QMenu{background:rgba(255,249,251,250);border:1px solid rgba(255,255,255,245);padding:5px;border-radius:12px}
QMenu::item{padding:7px 24px 7px 10px;border-radius:7px} QMenu::item:selected{background:rgba(220,45,85,22);color:#a62e4b}
QToolBar{background:rgba(247,237,241,198);border:0;border-bottom:1px solid rgba(130,88,105,48);spacing:3px;padding:2px 4px}
QToolBar::separator{background:rgba(100,65,78,45);width:1px;height:19px;margin:3px 5px}
QToolButton{background:rgba(255,255,255,132);border:1px solid rgba(255,255,255,210);border-top:1px solid #fff;border-radius:9px;padding:3px 6px;color:#38232d}
QToolButton:hover{background:#fff;border-color:#e99aac;color:#a62e4b}
QToolButton:pressed,QToolButton:checked,QToolButton:on{background:rgba(220,45,85,25);border-color:rgba(190,45,80,100);color:#a62e4b}
QPushButton{background:rgba(255,255,255,150);border:1px solid rgba(130,88,105,88);border-top:1px solid #fff;border-radius:9px;padding:4px 8px;color:#30212a}
QPushButton:hover{background:#fff;border-color:#df7892}
QPushButton:pressed{background:rgba(220,45,85,28);padding:5px 10px}
QPushButton:default{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #ff829c,stop:1 #d92950);border-color:#ffb5c5;color:#fff;font-weight:800}
QLineEdit,QPlainTextEdit,QTextEdit,QSpinBox,QDoubleSpinBox,QComboBox,QDateEdit,QTimeEdit{background:rgba(255,250,252,205);border:1px solid rgba(120,75,92,105);border-radius:9px;padding:4px 7px;selection-background-color:#c72d52;selection-color:#fff}
QLineEdit:focus,QPlainTextEdit:focus,QTextEdit:focus,QSpinBox:focus,QComboBox:focus{border:1px solid #d92950;background:#fff}
QGroupBox{border:1px solid rgba(120,75,92,95);border-radius:11px;margin-top:11px;padding:8px 7px 6px;background:rgba(255,255,255,105)}
QGroupBox::title{subcontrol-origin:margin;left:12px;padding:0 7px;color:#a62e4b;font-weight:700}
QTabWidget::pane{border:1px solid rgba(120,75,92,90);border-radius:10px;background:rgba(249,240,244,175);top:-1px}
QTabBar::tab{background:rgba(255,255,255,130);border:1px solid rgba(180,140,155,70);padding:6px 10px;margin-right:3px;border-top-left-radius:9px;border-top-right-radius:9px}
QTabBar::tab:selected{background:rgba(220,45,85,22);color:#a62e4b;border-bottom-color:#d92950}
QListView,QTreeView,QTableView{background:rgba(250,243,246,195);alternate-background-color:rgba(222,203,212,90);border:1px solid rgba(120,75,92,100);border-radius:10px;outline:0;gridline-color:rgba(120,75,92,40)}
QListView::item,QTreeView::item,QTableView::item{padding:4px;border-radius:7px}
QListView::item:hover,QTreeView::item:hover,QTableView::item:hover{background:rgba(220,45,85,16)}
QListView::item:selected,QTreeView::item:selected,QTableView::item:selected{background:rgba(220,45,85,28);color:#7e233c}
QHeaderView::section{background:rgba(255,255,255,175);color:#68404e;border:0;border-bottom:1px solid rgba(170,125,140,70);padding:7px;font-weight:700}
QStatusBar{background:rgba(242,230,235,205);border-top:1px solid rgba(120,75,92,55);color:#634b56}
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

QFrame#volcanoSidebar{background:rgba(255,247,251,205);border:1px solid rgba(255,255,255,230);border-top:1px solid #fff;border-radius:18px}
QFrame#volcanoDashboard{background:rgba(255,247,251,175);border:1px solid rgba(255,255,255,210);border-top:1px solid #fff;border-radius:18px}
QLabel#volcanoSideCaption{color:#986579;font-size:7pt;font-weight:800;letter-spacing:1.2px;padding:5px 4px}
QLabel#volcanoSideFooter{color:#9b7888;font-size:7pt;padding:8px 4px;border-top:1px solid rgba(110,60,85,30)}
QLabel#volcanoDashboardTitle{color:#402333;font-size:19pt;font-weight:800;letter-spacing:-.4px}
QLabel#volcanoDashboardSubtitle{color:#806274;font-size:8.5pt}
QToolButton[volcanoNavItem="true"]{text-align:left;background:transparent;border:1px solid transparent;border-radius:10px;padding:8px 9px;color:#553649}
QToolButton[volcanoNavItem="true"]:hover{background:rgba(205,62,102,18);border:1px solid rgba(175,78,110,45);color:#9b294e}
QToolButton[volcanoNavItem="true"][selected="true"],QToolButton[volcanoNavItem="true"]:checked{background:rgba(220,45,85,30);border:1px solid rgba(180,55,90,75);color:#9b294e}
QToolButton#volcanoQuickCard{background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 rgba(255,255,255,235),stop:1 rgba(245,218,230,170));border:1px solid rgba(255,255,255,245);border-top:1px solid #fff;border-radius:13px;padding:9px 12px;text-align:left;color:#543044;font-weight:700}
QToolButton#volcanoQuickCard:hover{background:#fff;border-color:#df9aae}
QToolButton#volcanoQuickCard:pressed{background:rgba(220,45,85,30)}
QPushButton#volcanoPrimaryButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #ff829f,stop:1 #d92d59);border:1px solid rgba(255,205,218,170);border-radius:10px;padding:7px 13px;color:#fff;font-weight:800}
QPushButton#volcanoPrimaryButton:hover{background:#ff9db4}
QWidget#volcanoInstanceLibrary{background:rgba(255,250,252,145);border:1px solid rgba(255,255,255,195);border-radius:13px}
QToolTip{background:rgba(255,250,251,248);color:#492d38;border:1px solid rgba(255,255,255,245);padding:6px;border-radius:8px}
QToolBar#volcanoTopBar{background:rgba(255,246,249,228);border:0;border-bottom:1px solid rgba(105,48,69,55);spacing:7px;padding:6px 12px}
QToolBar#volcanoTopBar QToolButton{background:rgba(255,255,255,165);border:1px solid rgba(130,65,88,65);border-radius:10px;padding:6px 10px;min-height:25px;color:#432334}
QToolBar#volcanoTopBar QToolButton:hover{background:#fff;border-color:#db8199}
QWidget#volcanoBrand{background:transparent}
QLabel#volcanoBrandName{font-size:13pt;font-weight:900;letter-spacing:1.4px;color:#432334}
QLabel#volcanoBrandTagline{font-size:7pt;font-weight:800;letter-spacing:1.5px;color:#bd365d;padding-top:5px}
QToolBar#instanceToolBar{background:rgba(255,246,249,232);border:0;border-top:1px solid rgba(105,48,69,55);spacing:6px;padding:6px 12px}
QToolBar#instanceToolBar QToolButton{background:rgba(255,255,255,175);border:1px solid rgba(130,65,88,70);border-radius:9px;padding:5px 10px;min-height:26px;color:#432334}
QFrame#volcanoDashboard{background:rgba(255,247,250,185);border:1px solid rgba(255,255,255,235);border-top:1px solid #fff;border-radius:22px}
QLabel#volcanoEyebrow{font-size:7pt;font-weight:900;letter-spacing:2px;color:#bd365d}
QLabel#volcanoDashboardTitle{font-size:23pt;font-weight:900;letter-spacing:-.7px;color:#432334}
QLabel#volcanoDashboardSubtitle{font-size:9pt;color:#806174}
QLabel#volcanoSectionTitle{font-size:8pt;font-weight:900;letter-spacing:1.5px;color:#a62e4b}
QLabel#volcanoSectionHint{font-size:8pt;color:#8d7180}
QToolButton#volcanoQuickCard{background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 rgba(255,255,255,240),stop:1 rgba(243,218,228,185));border:1px solid rgba(255,255,255,245);border-top:1px solid #fff;border-radius:14px;padding:10px 15px;text-align:left;color:#543044;font-size:9pt;font-weight:800}
QPushButton#volcanoPrimaryButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #ff91aa,stop:1 #d82b56);border:1px solid rgba(255,255,255,220);border-radius:12px;padding:8px 16px;color:#fff;font-size:9pt;font-weight:900}
QWidget#volcanoInstanceLibrary{background:rgba(255,250,252,145);border:1px solid rgba(130,65,88,45);border-radius:15px}
QStatusBar{background:rgba(255,246,249,232);border-top:1px solid rgba(105,48,69,55)}

QWidget#centralWidget{border-image:url(:/backgrounds/volcano-marbled) 0 0 0 0 stretch stretch}
QFrame#volcanoGlassShell{background:rgba(250,239,255,180);border:1px solid rgba(255,255,255,220);border-top:1px solid #fff;border-radius:24px}
QFrame#volcanoGlassSidebar,QFrame#volcanoGlassTools{background:rgba(245,229,252,175);border:0}
QFrame#volcanoGlassSidebar{border-top-left-radius:23px;border-bottom-left-radius:23px;border-right:1px solid rgba(100,58,120,55)}
QFrame#volcanoGlassTools{border-top-right-radius:23px;border-bottom-right-radius:23px;border-left:1px solid rgba(100,58,120,55)}
QWidget#volcanoGlassCenter{background:rgba(255,250,255,75)}
QLabel#volcanoGlassBrand{font-size:22pt;font-weight:900;letter-spacing:1.2px;color:#43234f}
QLabel#volcanoGlassCaption{font-size:7pt;font-weight:800;letter-spacing:1.6px;color:#885a9d}
QLabel#volcanoGlassSection{font-size:7pt;font-weight:900;letter-spacing:1.6px;color:#885a9d;padding:8px 3px 3px}
QToolButton#volcanoGlassNavItem{background:transparent;border:1px solid transparent;border-radius:11px;padding:9px 10px;text-align:left;color:#563e63;font-size:9pt}
QToolButton#volcanoGlassNavItem:hover{background:rgba(255,255,255,160);border-color:rgba(125,74,145,75)}
QToolButton#volcanoGlassNavActive{background:rgba(255,255,255,185);border:1px solid rgba(125,74,145,90);border-radius:11px;padding:9px 10px;text-align:left;color:#45244f;font-weight:800}
QFrame#volcanoGlassDivider{background:rgba(100,58,120,55);max-height:1px;border:0}
QLabel#volcanoGlassEyebrow{font-size:7pt;font-weight:900;letter-spacing:2px;color:#985ba9}
QLabel#volcanoGlassTitle{font-size:23pt;font-weight:900;letter-spacing:-.7px;color:#40204c}
QLabel#volcanoGlassSubtitle{font-size:9pt;color:#795f85}
QLabel#volcanoGlassSectionTitle{font-size:8pt;font-weight:900;letter-spacing:1.4px;color:#704183}
QLabel#volcanoGlassHint{font-size:8pt;color:#806d89}
QToolButton#volcanoGlassFeature{background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 rgba(255,255,255,230),stop:.45 rgba(255,255,255,130),stop:1 rgba(207,171,224,150));border:1px solid rgba(255,255,255,235);border-top:1px solid #fff;border-radius:15px;padding:12px 14px;text-align:left;color:#4b2b58;font-size:9pt;font-weight:800}
QToolButton#volcanoGlassFeature:hover{background:rgba(255,255,255,245);border-color:#fff}
QToolButton#volcanoGlassAction{background:rgba(255,255,255,130);border:1px solid rgba(120,75,140,65);border-radius:11px;padding:8px 9px;text-align:left;color:#50315d;font-size:8.5pt}
QToolButton#volcanoGlassAction:hover{background:rgba(255,255,255,220);border-color:#b98acb}
QPushButton#volcanoGlassPrimary{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #d79ae9,stop:1 #9c5ab7);border:1px solid rgba(255,255,255,230);border-radius:12px;padding:8px 15px;color:#fff;font-weight:900}
QWidget#volcanoGlassInstanceView{background:rgba(255,255,255,95);border:1px solid rgba(120,75,140,45);border-radius:15px}
QWidget#volcanoGlassInstanceView QListView,QWidget#volcanoGlassInstanceView QTreeView{background:transparent;border:0}
QFrame#volcanoGlassDock{background:rgba(246,235,252,185);border:0;border-top:1px solid rgba(100,58,120,55);border-bottom-left-radius:23px;border-bottom-right-radius:23px}
QLabel#volcanoGlassDockTitle{font-size:9pt;font-weight:900;color:#482653}
QToolButton#volcanoGlassDockButton{background:rgba(255,255,255,135);border:1px solid rgba(120,75,140,70);border-radius:12px;color:#482653}
QToolButton#volcanoGlassDockButton:hover{background:#fff;border-color:#b98acb}
)VOLCANO");
}
QString FreesmLightTheme::tooltip()
{
    return "";
}
