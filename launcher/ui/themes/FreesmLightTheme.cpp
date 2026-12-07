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
    return QStringLiteral(R"VOLCANO(QFrame#volcanoHero{background:palette(base);border:0;border-bottom:1px solid palette(mid)} QLabel#volcanoBrandTitle{font-size:15pt;font-weight:800;letter-spacing:1px;color:palette(text)} QLabel#volcanoBrandSubtitle{font-size:9pt;color:palette(mid)} QLabel#volcanoBrandTag{color:#f0713d;background:rgba(240,113,61,0.12);border:1px solid rgba(240,113,61,0.35);border-radius:10px;padding:7px 12px;font-size:8pt;font-weight:700} QMainWindow,QDialog,QWizard,QDockWidget{background:#f3f5f7} QWidget{color:#202832;font-family:"Inter","Noto Sans","Segoe UI",sans-serif;font-size:10pt}
QMenuBar{background:#ffffff;border-bottom:1px solid #dce2e8;padding:5px 8px} QMenuBar::item{padding:7px 11px;border-radius:7px} QMenuBar::item:selected{background:#fff0e8;color:#bd4e24}
QMenu{background:#f8fafb;border:1px solid #d4dce4;padding:6px;border-radius:10px} QMenu::item{padding:8px 28px 8px 12px;border-radius:6px} QMenu::item:selected{background:#ffede3;color:#bd4e24}
QToolBar{background:#ffffff;border:0;border-bottom:1px solid #dce2e8;spacing:7px;padding:9px 12px} QToolBar::separator{background:#d4dce4;width:1px;height:22px;margin:4px 7px}
QToolButton{background:transparent;border:1px solid transparent;border-radius:8px;padding:8px 11px;color:#303b47} QToolButton:hover{background:#f0f3f6;border-color:#d7dfe7} QToolButton:pressed,QToolButton:checked,QToolButton:on{background:#3a2a25;border-color:#8b4a31;color:#a93f1b}
QPushButton{background:#ffffff;border:1px solid #d4dce4;border-radius:8px;padding:8px 16px;color:#26313d} QPushButton:hover{background:#303c49;border-color:#e9784a} QPushButton:default{background:#e96532;border-color:#d95220;color:#17191d;font-weight:700}
QLineEdit,QPlainTextEdit,QTextEdit,QSpinBox,QDoubleSpinBox,QComboBox,QDateEdit,QTimeEdit{background:#ffffff;border:1px solid #d4dce4;border-radius:7px;padding:7px 9px;selection-background-color:#e96532;selection-color:#f3f5f7} QLineEdit:focus,QPlainTextEdit:focus,QTextEdit:focus,QSpinBox:focus,QComboBox:focus{border:1px solid #e96532}
QGroupBox{border:1px solid #dce2e8;border-radius:10px;margin-top:18px;padding:14px 10px 10px;background:#ffffff} QGroupBox::title{subcontrol-origin:margin;left:12px;padding:0 7px;color:#bd4e24;font-weight:700}
QTabWidget::pane{border:1px solid #dce2e8;border-radius:9px;background:#ffffff} QTabBar::tab{background:#f1f3f5;border:1px solid #dce2e8;padding:9px 15px;margin-right:4px;border-top-left-radius:7px;border-top-right-radius:7px} QTabBar::tab:selected{background:#dce2e8;color:#a93f1b;border-bottom-color:#e96532}
QListView,QTreeView,QTableView{background:#ffffff;alternate-background-color:#f8fafb;border:1px solid #2c3540;border-radius:9px;outline:0;gridline-color:#2b3540} QListView::item,QTreeView::item,QTableView::item{padding:7px;border-radius:5px} QListView::item:hover,QTreeView::item:hover,QTableView::item:hover{background:#252f3b} QListView::item:selected,QTreeView::item:selected,QTableView::item:selected{background:#ffede3;color:#8f3517}
QHeaderView::section{background:#f1f3f5;color:#4a5663;border:0;border-bottom:1px solid #d4dce4;padding:8px;font-weight:700} QStatusBar{background:#ffffff;border-top:1px solid #dce2e8;color:#66727e} QProgressBar{background:#f1f3f5;border:1px solid #d4dce4;border-radius:6px;text-align:center;min-height:13px} QProgressBar::chunk{background:#e96532;border-radius:5px}
QScrollBar:vertical{background:transparent;width:10px;margin:2px} QScrollBar::handle:vertical{background:#c3cbd4;border-radius:4px;min-height:28px} QScrollBar::handle:vertical:hover{background:#e96532} QScrollBar::add-line:vertical,QScrollBar::sub-line:vertical{height:0}
QScrollBar:horizontal{background:transparent;height:10px;margin:2px} QScrollBar::handle:horizontal{background:#c3cbd4;border-radius:4px;min-width:28px} QScrollBar::handle:horizontal:hover{background:#e96532} QScrollBar::add-line:horizontal,QScrollBar::sub-line:horizontal{width:0} QToolTip{background:#ffffff;color:#f3f5f8;border:1px solid #c3cbd4;padding:6px;border-radius:5px})VOLCANO");
}
QString FreesmLightTheme::tooltip()
{
    return "";
}
