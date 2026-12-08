/* Copyright 2013-2021 MultiMC Contributors
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "PageDialog.h"

#include <QDialogButtonBox>
#include <QKeyEvent>
#include <QPushButton>
#include <QVBoxLayout>

#include "Application.h"
#include "settings/SettingsObject.h"

#include "ui/widgets/PageContainer.h"

PageDialog::PageDialog(BasePageProvider* pageProvider, QString defaultId, QWidget* parent) : QDialog(parent)
{
    setWindowTitle(pageProvider->dialogTitle());
    setObjectName(QStringLiteral("volcanoSettingsDialog"));
    setStyleSheet(QStringLiteral(R"(
        QDialog#volcanoSettingsDialog {
            color: #fff1f3;
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                stop:0 #160b12, stop:0.55 #24101a, stop:1 #390d1d);
        }
        QDialog#volcanoSettingsDialog QWidget {
            color: #fff1f3;
            background-color: transparent;
        }
        QDialog#volcanoSettingsDialog QFrame,
        QDialog#volcanoSettingsDialog QStackedWidget,
        QDialog#volcanoSettingsDialog QScrollArea,
        QDialog#volcanoSettingsDialog QScrollArea > QWidget > QWidget {
            background-color: transparent;
        }
        QDialog#volcanoSettingsDialog QGroupBox {
            background: rgba(255, 235, 240, 12);
            border: 1px solid rgba(255, 205, 215, 48);
            border-radius: 13px;
            margin-top: 12px;
            padding: 12px 9px 8px 9px;
            font-weight: 600;
        }
        QDialog#volcanoSettingsDialog QGroupBox::title {
            subcontrol-origin: margin; left: 12px; padding: 0 6px;
            color: #ffb7c4;
        }
        QDialog#volcanoSettingsDialog QLineEdit,
        QDialog#volcanoSettingsDialog QPlainTextEdit,
        QDialog#volcanoSettingsDialog QTextEdit,
        QDialog#volcanoSettingsDialog QComboBox,
        QDialog#volcanoSettingsDialog QSpinBox,
        QDialog#volcanoSettingsDialog QDoubleSpinBox {
            color: #fff4f5; background: rgba(8, 7, 12, 150);
            border: 1px solid rgba(255, 205, 215, 58);
            border-radius: 9px; padding: 6px 9px;
            selection-background-color: #b91c3b;
        }
        QDialog#volcanoSettingsDialog QLineEdit:focus,
        QDialog#volcanoSettingsDialog QPlainTextEdit:focus,
        QDialog#volcanoSettingsDialog QTextEdit:focus,
        QDialog#volcanoSettingsDialog QComboBox:focus,
        QDialog#volcanoSettingsDialog QSpinBox:focus,
        QDialog#volcanoSettingsDialog QDoubleSpinBox:focus {
            border: 1px solid rgba(255, 105, 130, 210);
            background: rgba(36, 10, 20, 220);
        }
        QDialog#volcanoSettingsDialog QPushButton,
        QDialog#volcanoSettingsDialog QToolButton {
            color: #fff4f5; background: rgba(255,255,255,17);
            border: 1px solid rgba(255,205,215,58);
            border-radius: 10px; padding: 7px 12px;
        }
        QDialog#volcanoSettingsDialog QPushButton:hover,
        QDialog#volcanoSettingsDialog QToolButton:hover {
            background: rgba(196, 24, 54, 125);
            border-color: rgba(255,220,228,155);
        }
        QDialog#volcanoSettingsDialog QPushButton:pressed,
        QDialog#volcanoSettingsDialog QToolButton:pressed {
            background: rgba(130, 13, 38, 190);
        }
        QDialog#volcanoSettingsDialog QTabWidget::pane {
            background: rgba(16, 8, 15, 105);
            border: 1px solid rgba(255,205,215,45);
            border-radius: 12px;
        }
        QDialog#volcanoSettingsDialog QTabBar::tab {
            color: #f7dfe4; background: rgba(255,255,255,13);
            border: 1px solid rgba(255,205,215,38);
            border-radius: 9px; padding: 7px 12px; margin: 3px;
        }
        QDialog#volcanoSettingsDialog QTabBar::tab:selected {
            color: white; background: rgba(185,24,59,145);
            border-color: rgba(255,210,220,130);
        }
        QDialog#volcanoSettingsDialog QTreeView,
        QDialog#volcanoSettingsDialog QTableView,
        QDialog#volcanoSettingsDialog QListView,
        QDialog#volcanoSettingsDialog QTreeWidget,
        QDialog#volcanoSettingsDialog QTableWidget,
        QDialog#volcanoSettingsDialog QListWidget {
            color: #fff1f3; background: rgba(8,7,12,105);
            alternate-background-color: rgba(255,255,255,9);
            border: 1px solid rgba(255,205,215,42);
            border-radius: 10px; selection-background-color: rgba(185,24,59,145);
            selection-color: white; outline: none;
        }
        QDialog#volcanoSettingsDialog QHeaderView::section {
            color: #ffc4ce; background: rgba(120,16,39,100);
            border: none; border-bottom: 1px solid rgba(255,205,215,45);
            padding: 6px;
        }
        QDialog#volcanoSettingsDialog QCheckBox,
        QDialog#volcanoSettingsDialog QRadioButton { spacing: 8px; }
        QDialog#volcanoSettingsDialog QCheckBox::indicator,
        QDialog#volcanoSettingsDialog QRadioButton::indicator {
            width: 15px; height: 15px;
        }
        QDialog#volcanoSettingsDialog QSlider::groove:horizontal {
            height: 5px; background: rgba(255,255,255,35); border-radius: 2px;
        }
        QDialog#volcanoSettingsDialog QSlider::sub-page:horizontal {
            background: #d52b50; border-radius: 2px;
        }
        QDialog#volcanoSettingsDialog QSlider::handle:horizontal {
            width: 14px; margin: -5px 0; border-radius: 7px;
            background: #ffe2e8; border: 2px solid #c51d43;
        }
        QDialog#volcanoSettingsDialog QScrollBar:vertical,
        QDialog#volcanoSettingsDialog QScrollBar:horizontal {
            background: transparent; width: 9px; height: 9px; margin: 2px;
        }
        QDialog#volcanoSettingsDialog QScrollBar::handle:vertical,
        QDialog#volcanoSettingsDialog QScrollBar::handle:horizontal {
            background: rgba(255,190,205,100); border-radius: 4px; min-height: 25px; min-width: 25px;
        }
        QDialog#volcanoSettingsDialog QScrollBar::add-line,
        QDialog#volcanoSettingsDialog QScrollBar::sub-line { width: 0; height: 0; }
        QDialog#volcanoSettingsDialog QComboBox QAbstractItemView {
            color: #fff4f5; background: #24101a;
            selection-background-color: #a91b3d;
            border: 1px solid rgba(255,205,215,80);
        }
        QDialog#volcanoSettingsDialog QDialogButtonBox QPushButton { min-width: 76px; }
    )"));
    m_container = new PageContainer(pageProvider, std::move(defaultId), this);

    auto* mainLayout = new QVBoxLayout(this);

    auto* focusStealer = new QPushButton(this);
    mainLayout->addWidget(focusStealer);
    focusStealer->setDefault(true);
    focusStealer->hide();

    mainLayout->addWidget(m_container);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    setLayout(mainLayout);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Help | QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText(tr("&OK"));
    buttons->button(QDialogButtonBox::Cancel)->setText(tr("&Cancel"));
    buttons->button(QDialogButtonBox::Help)->setText(tr("Help"));
    buttons->setContentsMargins(0, 0, 6, 6);
    m_container->addButtons(buttons);

    connect(buttons->button(QDialogButtonBox::Ok), &QPushButton::clicked, this, &PageDialog::accept);
    connect(buttons->button(QDialogButtonBox::Cancel), &QPushButton::clicked, this, &PageDialog::reject);
    connect(buttons->button(QDialogButtonBox::Help), &QPushButton::clicked, m_container, &PageContainer::help);

    restoreGeometry(QByteArray::fromBase64(APPLICATION->settings()->get("PagedGeometry").toString().toUtf8()));
}

void PageDialog::accept()
{
    if (handleClose())
        QDialog::accept();
}

void PageDialog::closeEvent(QCloseEvent* event)
{
    if (handleClose())
        QDialog::closeEvent(event);
}

bool PageDialog::handleClose()
{
    qDebug() << "Paged dialog close requested";
    if (!m_container->prepareToClose())
        return false;

    qDebug() << "Paged dialog close approved";
    APPLICATION->settings()->set("PagedGeometry", QString::fromUtf8(saveGeometry().toBase64()));
    qDebug() << "Paged dialog geometry saved";

    emit applied();
    return true;
}
