// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Prism Launcher - Minecraft Launcher
 *  Copyright (c) 2022 Jamie Mansfield <jmansfield@cadixdev.org>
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
 *      Copyright 2013-2021 MultiMC Contributors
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

#include "CustomPage.h"
#include "ui_CustomPage.h"

#include <QTabBar>
#include <QScrollArea>
#include <QAbstractItemView>
#include <QFrame>

#include "Application.h"
#include "Filter.h"
#include "Version.h"
#include "meta/Index.h"
#include "meta/VersionList.h"
#include "minecraft/VanillaInstanceCreationTask.h"
#include "ui/dialogs/NewInstanceDialog.h"

CustomPage::CustomPage(NewInstanceDialog* dialog, QWidget* parent) : QWidget(parent), dialog(dialog), ui(new Ui::CustomPage)
{
    ui->setupUi(this);
    setObjectName(QStringLiteral("volcanoCustomInstancePage"));
    setStyleSheet(QStringLiteral(R"(
        QWidget#volcanoCustomInstancePage {
            color: #fff1f3;
            background: qlineargradient(x1:0, y1:0, x2:0.9, y2:1,
                stop:0 rgba(15, 9, 16, 174),
                stop:0.12 rgba(24, 8, 17, 184),
                stop:0.38 rgba(32, 7, 17, 174),
                stop:0.72 rgba(92, 8, 28, 158),
                stop:1 rgba(9, 4, 10, 190));
            border: 1px solid rgba(255, 215, 222, 65);
            border-radius: 16px;
        }
        QWidget#volcanoCustomInstancePage QWidget#content,
        QWidget#volcanoCustomInstancePage QScrollArea#scrollArea,
        QWidget#volcanoCustomInstancePage QScrollArea#scrollArea > QWidget,
        QWidget#volcanoCustomInstancePage QScrollArea#scrollArea > QWidget > QWidget {
            color: #fff1f3;
            background: transparent;
            border: none;
        }
        QWidget#volcanoCustomInstancePage VersionSelectWidget {
            color: #fff1f3;
            background: transparent;
            border: none;
        }
        QWidget#volcanoCustomInstancePage VersionSelectWidget QAbstractItemView,
        QWidget#volcanoCustomInstancePage VersionSelectWidget QListView,
        QWidget#volcanoCustomInstancePage VersionSelectWidget QTreeView,
        QWidget#volcanoCustomInstancePage VersionSelectWidget QTableView {
            color: #fff1f3;
            background: rgba(18, 9, 16, 150);
            alternate-background-color: rgba(255, 235, 240, 10);
            selection-background-color: rgba(190, 30, 65, 185);
            selection-color: #ffffff;
            border: 1px solid rgba(255, 205, 215, 48);
            border-radius: 10px;
        }
        QWidget#volcanoCustomInstancePage QFrame,
        QWidget#volcanoCustomInstancePage QAbstractScrollArea {
            background: transparent;
            border-color: rgba(255, 205, 215, 42);
        }
        QWidget#volcanoCustomInstancePage QGroupBox {
            color: #fff1f3; background: rgba(255,235,240,13);
            border: 1px solid rgba(255,205,215,52);
            border-radius: 13px; margin-top: 12px; padding: 12px 9px 8px;
            font-weight: 600;
        }
        QWidget#volcanoCustomInstancePage QGroupBox::title {
            subcontrol-origin: margin; left: 12px; padding: 0 6px; color: #ffb7c4;
        }
        QWidget#volcanoCustomInstancePage QLabel { color: #ffe8ed; }
        QWidget#volcanoCustomInstancePage QLineEdit,
        QWidget#volcanoCustomInstancePage QComboBox,
        QWidget#volcanoCustomInstancePage QSpinBox {
            color: #fff4f5; background: rgba(8,7,12,150);
            border: 1px solid rgba(255,205,215,65);
            border-radius: 9px; padding: 6px 9px;
        }
        QWidget#volcanoCustomInstancePage QLineEdit:focus,
        QWidget#volcanoCustomInstancePage QComboBox:focus {
            border: 1px solid rgba(255,105,130,210);
        }
        QWidget#volcanoCustomInstancePage QPushButton,
        QWidget#volcanoCustomInstancePage QToolButton {
            color: #fff4f5; background: rgba(255,255,255,18);
            border: 1px solid rgba(255,205,215,62);
            border-radius: 9px; padding: 6px 11px;
        }
        QWidget#volcanoCustomInstancePage QPushButton:hover,
        QWidget#volcanoCustomInstancePage QToolButton:hover {
            background: rgba(196,24,54,125); border-color: rgba(255,220,228,150);
        }
        QWidget#volcanoCustomInstancePage QRadioButton,
        QWidget#volcanoCustomInstancePage QCheckBox { color: #ffe8ed; spacing: 7px; }
        QWidget#volcanoCustomInstancePage QTabWidget::pane {
            background: rgba(10,7,13,95); border: 1px solid rgba(255,205,215,45); border-radius: 11px;
        }
        QWidget#volcanoCustomInstancePage QScrollArea,
        QWidget#volcanoCustomInstancePage QAbstractScrollArea {
            background: rgba(8,7,12,95); border: 1px solid rgba(255,205,215,42); border-radius: 11px;
        }
        QWidget#volcanoCustomInstancePage QListView,
        QWidget#volcanoCustomInstancePage QTreeView {
            color: #fff1f3; background: rgba(8,7,12,110);
            border: 1px solid rgba(255,205,215,45); border-radius: 10px;
            selection-background-color: rgba(185,24,59,150); selection-color: white;
        }
        QWidget#volcanoCustomInstancePage QScrollBar:vertical {
            width: 8px; background: transparent;
        }
        QWidget#volcanoCustomInstancePage QScrollBar::handle:vertical {
            background: rgba(255,190,205,105); border-radius: 4px; min-height: 24px;
        }
    )"));

    // Qt's scroll-area viewport and the embedded version widgets paint their
    // own platform palette unless explicitly made transparent.
    ui->scrollArea->setFrameShape(QFrame::NoFrame);
    ui->scrollArea->setAutoFillBackground(false);
    ui->scrollArea->setStyleSheet(QStringLiteral("QScrollArea#scrollArea { background: transparent; border: none; }"));
    ui->scrollArea->viewport()->setAutoFillBackground(false);
    ui->scrollArea->viewport()->setAttribute(Qt::WA_TranslucentBackground, true);
    ui->scrollArea->viewport()->setStyleSheet(QStringLiteral("background: transparent; border: none;"));
    if (auto* content = ui->scrollArea->widget()) {
        content->setAutoFillBackground(false);
        content->setAttribute(Qt::WA_TranslucentBackground, true);
        content->setStyleSheet(QStringLiteral("background: transparent; border: none;"));
    }
    for (auto* versionWidget : {ui->versionList, ui->loaderVersionList}) {
        versionWidget->setAutoFillBackground(false);
        versionWidget->setAttribute(Qt::WA_TranslucentBackground, true);
        versionWidget->setStyleSheet(QStringLiteral(R"(
            VersionSelectWidget { color: #fff1f3; background: transparent; border: none; }
            QWidget { color: #fff1f3; background: transparent; }
            QAbstractItemView {
                color: #fff1f3; background: rgba(18,9,16,150);
                alternate-background-color: rgba(255,235,240,10);
                selection-background-color: rgba(190,30,65,185);
                selection-color: white; border: 1px solid rgba(255,205,215,48);
                border-radius: 10px;
            }
            QHeaderView::section {
                color: #ffdce4; background: rgba(80,18,37,170);
                border: none; padding: 6px;
            }
        )"));
    }

    connect(ui->versionList, &VersionSelectWidget::selectedVersionChanged, this, &CustomPage::setSelectedVersion);
    filterChanged();
    connect(ui->alphaFilter, &QCheckBox::stateChanged, this, &CustomPage::filterChanged);
    connect(ui->betaFilter, &QCheckBox::stateChanged, this, &CustomPage::filterChanged);
    connect(ui->snapshotFilter, &QCheckBox::stateChanged, this, &CustomPage::filterChanged);
    connect(ui->releaseFilter, &QCheckBox::stateChanged, this, &CustomPage::filterChanged);
    connect(ui->experimentsFilter, &QCheckBox::stateChanged, this, &CustomPage::filterChanged);
    connect(ui->refreshBtn, &QPushButton::clicked, this, &CustomPage::refresh);

    connect(ui->loaderVersionList, &VersionSelectWidget::selectedVersionChanged, this, &CustomPage::setSelectedLoaderVersion);
    connect(ui->noneFilter, &QRadioButton::toggled, this, &CustomPage::loaderFilterChanged);
    connect(ui->forgeFilter, &QRadioButton::toggled, this, &CustomPage::loaderFilterChanged);
    connect(ui->fabricFilter, &QRadioButton::toggled, this, &CustomPage::loaderFilterChanged);
    connect(ui->quiltFilter, &QRadioButton::toggled, this, &CustomPage::loaderFilterChanged);
    connect(ui->liteLoaderFilter, &QRadioButton::toggled, this, &CustomPage::loaderFilterChanged);
    connect(ui->loaderRefreshBtn, &QPushButton::clicked, this, &CustomPage::loaderRefresh);
}

void CustomPage::openedImpl()
{
    if (!initialized) {
        auto vlist = APPLICATION->metadataIndex()->get("net.minecraft");
        ui->versionList->initialize(vlist.get());
        initialized = true;
    } else {
        suggestCurrent();
    }
}

void CustomPage::refresh()
{
    ui->versionList->loadList(true);
}

void CustomPage::loaderRefresh()
{
    if (ui->noneFilter->isChecked())
        return;
    ui->loaderVersionList->loadList(true);
}

void CustomPage::filterChanged()
{
    QStringList out;
    if (ui->alphaFilter->isChecked())
        out << "(alpha)";
    if (ui->betaFilter->isChecked())
        out << "(beta)";
    if (ui->snapshotFilter->isChecked())
        out << "(snapshot)";
    if (ui->releaseFilter->isChecked())
        out << "(release)";
    if (ui->experimentsFilter->isChecked())
        out << "(experiment)";
    auto regexp = out.join('|');
    ui->versionList->setFilter(BaseVersionList::TypeRole, Filters::regexp(QRegularExpression(regexp)));
}

void CustomPage::loaderFilterChanged()
{
    QString minecraftVersion;
    if (m_selectedVersion) {
        minecraftVersion = m_selectedVersion->descriptor();
    } else {
        ui->loaderVersionList->setExactFilter(BaseVersionList::ParentVersionRole, "AAA");  // empty list
        ui->loaderVersionList->setEmptyString(tr("No Minecraft version is selected."));
        ui->loaderVersionList->setEmptyMode(VersionListView::String);
        return;
    }
    if (ui->noneFilter->isChecked()) {
        ui->loaderVersionList->setExactFilter(BaseVersionList::ParentVersionRole, "AAA");  // empty list
        ui->loaderVersionList->setEmptyString(tr("No mod loader is selected."));
        ui->loaderVersionList->setEmptyMode(VersionListView::String);
        return;
    } else if (ui->neoForgeFilter->isChecked()) {
        ui->loaderVersionList->setExactFilter(BaseVersionList::ParentVersionRole, minecraftVersion);
        m_selectedLoader = "net.neoforged";
    } else if (ui->forgeFilter->isChecked()) {
        ui->loaderVersionList->setExactFilter(BaseVersionList::ParentVersionRole, minecraftVersion);
        m_selectedLoader = "net.minecraftforge";
    } else if (ui->fabricFilter->isChecked()) {
        // FIXME: dirty hack because the launcher is unaware of Fabric's dependencies
        if (Version(minecraftVersion) >= Version("1.14"))  // Fabric/Quilt supported
            ui->loaderVersionList->setExactFilter(BaseVersionList::ParentVersionRole, "");
        else                                                                                   // Fabric/Quilt unsupported
            ui->loaderVersionList->setExactFilter(BaseVersionList::ParentVersionRole, "AAA");  // clear list
        m_selectedLoader = "net.fabricmc.fabric-loader";
    } else if (ui->quiltFilter->isChecked()) {
        // FIXME: dirty hack because the launcher is unaware of Quilt's dependencies (same as Fabric)
        if (Version(minecraftVersion) >= Version("1.14"))  // Fabric/Quilt supported
            ui->loaderVersionList->setExactFilter(BaseVersionList::ParentVersionRole, "");
        else                                                                                   // Fabric/Quilt unsupported
            ui->loaderVersionList->setExactFilter(BaseVersionList::ParentVersionRole, "AAA");  // clear list
        m_selectedLoader = "org.quiltmc.quilt-loader";
    } else if (ui->liteLoaderFilter->isChecked()) {
        ui->loaderVersionList->setExactFilter(BaseVersionList::ParentVersionRole, minecraftVersion);
        m_selectedLoader = "com.mumfrey.liteloader";
    }

    auto vlist = APPLICATION->metadataIndex()->get(m_selectedLoader);
    ui->loaderVersionList->initialize(vlist.get());
    ui->loaderVersionList->selectRecommended();
    ui->loaderVersionList->setEmptyString(tr("No versions are currently available for Minecraft %1").arg(minecraftVersion));
}

CustomPage::~CustomPage()
{
    delete ui;
}

bool CustomPage::shouldDisplay() const
{
    return true;
}

void CustomPage::retranslate()
{
    ui->retranslateUi(this);
}

BaseVersion::Ptr CustomPage::selectedVersion() const
{
    return m_selectedVersion;
}

BaseVersion::Ptr CustomPage::selectedLoaderVersion() const
{
    return m_selectedLoaderVersion;
}

QString CustomPage::selectedLoader() const
{
    return m_selectedLoader;
}

void CustomPage::suggestCurrent()
{
    if (!isOpened) {
        return;
    }

    if (!m_selectedVersion) {
        dialog->setSuggestedPack();
        return;
    }

    // There isn't a selected version if the version list is empty
    if (ui->loaderVersionList->selectedVersion() == nullptr)
        dialog->setSuggestedPack(m_selectedVersion->descriptor(), new VanillaCreationTask(m_selectedVersion));
    else {
        dialog->setSuggestedPack(m_selectedVersion->descriptor(),
                                 new VanillaCreationTask(m_selectedVersion, m_selectedLoader, m_selectedLoaderVersion));
    }
    dialog->setSuggestedIcon("default");
}

void CustomPage::setSelectedVersion(BaseVersion::Ptr version)
{
    m_selectedVersion = version;
    suggestCurrent();
    loaderFilterChanged();
}

void CustomPage::setSelectedLoaderVersion(BaseVersion::Ptr version)
{
    m_selectedLoaderVersion = version;
    suggestCurrent();
}
