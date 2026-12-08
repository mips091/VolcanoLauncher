// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Prism Launcher - Minecraft Launcher
 *  Copyright (C) 2022 Sefa Eyeoglu <contact@scrumplex.net>
 *  Copyright (C) 2023 TheKodeToad <TheKodeToad@proton.me>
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
 *      Authors: Andrew Okin
 *               Peterix
 *               Orochimarufan <orochimarufan.x3@gmail.com>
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

#include "Application.h"
#include "BuildConfig.h"
#include "FileSystem.h"

#include "MainWindow.h"
#include "ui_MainWindow.h"

#include <QDir>
#include <QEvent>
#include <QEasingCurve>
#include <QGraphicsEffect>
#include <QPainter>
#include <QVariantAnimation>
#include <QPropertyAnimation>
#include <QSequentialAnimationGroup>
#include <QFileInfo>
#include <QUrl>
#include <QUrlQuery>
#include <QVariant>

#include <QAction>
#include <QActionGroup>
#include <QApplication>
#include <QButtonGroup>
#include <QFileDialog>
#include <QFrame>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QScroller>
#include <QScrollerProperties>
#include <QLineEdit>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QKeyEvent>
#include <QLabel>
#include <QMainWindow>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QProgressDialog>
#include <QShortcut>
#include <QStatusBar>
#include <QToolBar>
#include <QToolButton>
#include <QWidget>
#include <QWidgetAction>
#include <QDialog>
#include <QDesktopServices>
#include <QListWidget>
#include <QPushButton>
#include <QSlider>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QSoundEffect>
#include <QAbstractButton>
#include <QAbstractSlider>
#include <QAbstractSpinBox>
#include <QComboBox>
#include <QTabBar>
#include <QGraphicsDropShadowEffect>
#include <QtMath>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QWebEngineView>
#include <QWebEnginePage>
#include <QWebEngineProfile>
#include <QWebEngineUrlRequestInterceptor>
#include <QStandardPaths>
#include <QCursor>
#include <QFile>
#include <QDir>
#include <QHttpMultiPart>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTimer>
#include <QElapsedTimer>
#include <cmath>
#include <functional>
#include <QPixmap>
#include <QImageReader>
#include <memory>

namespace {
class VolcanoHoverAnimator final : public QObject {
public:
    explicit VolcanoHoverAnimator(QToolButton* button) : QObject(button), m_button(button), m_base(button->iconSize())
    {
        button->setAttribute(Qt::WA_Hover, true);
        button->setMouseTracking(true);
        button->installEventFilter(this);
    }
protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (watched != m_button) return QObject::eventFilter(watched, event);
        if (event->type() != QEvent::Enter && event->type() != QEvent::Leave &&
            event->type() != QEvent::HoverEnter && event->type() != QEvent::HoverLeave)
            return QObject::eventFilter(watched, event);
        const bool active = event->type() == QEvent::Enter || event->type() == QEvent::HoverEnter;
        auto animation = new QPropertyAnimation(m_button, "iconSize", m_button);
        animation->setDuration(210);
        animation->setEasingCurve(active ? QEasingCurve::OutBack : QEasingCurve::OutCubic);
        animation->setStartValue(m_button->iconSize());
        animation->setEndValue(active ? QSize(m_base.width() + 5, m_base.height() + 5) : m_base);
        QObject::connect(animation, &QPropertyAnimation::finished, animation, &QObject::deleteLater);
        animation->start();
        return false;
    }
private:
    QToolButton* m_button;
    QSize m_base;
};

class VolcanoSnowOverlay final : public QWidget {
public:
    explicit VolcanoSnowOverlay(QWidget* parent) : QWidget(parent)
    {
        setAttribute(Qt::WA_TransparentForMouseEvents, true);
        setAttribute(Qt::WA_TranslucentBackground, true);
        setAttribute(Qt::WA_NoSystemBackground, true);
        if (parent) {
            setGeometry(parent->rect());
            parent->installEventFilter(this);
        }
        m_clock.start();
        m_timer = new QTimer(this);
        // Keep ambient motion inexpensive on older dual/quad-core systems.
        m_timer->setInterval(100);
        connect(m_timer, &QTimer::timeout, this, [this] {
            const QWidget* host = qobject_cast<const QWidget*>(this->parent());
            if (!host || !host->isVisible() || host->window()->isMinimized()) {
                m_timer->stop();
                return;
            }
            update();
        });
        connect(qApp, &QGuiApplication::applicationStateChanged, this, [this](Qt::ApplicationState state) {
            if (state == Qt::ApplicationActive && isVisible() && APPLICATION->updatesAreAllowed())
                m_timer->start();
            else
                m_timer->stop();
        });
        // Pause all decorative repainting while Minecraft is launching or running.
        connect(APPLICATION, &Application::updateAllowedChanged, this, [this](bool allowed) {
            if (allowed && isVisible() && QGuiApplication::applicationState() == Qt::ApplicationActive)
                m_timer->start();
            else
                m_timer->stop();
        });
    }

protected:
    bool event(QEvent* event) override
    {
        if (event->type() == QEvent::Show) {
            if (QGuiApplication::applicationState() == Qt::ApplicationActive && APPLICATION->updatesAreAllowed())
                m_timer->start();
        } else if (event->type() == QEvent::Hide) {
            m_timer->stop();
        }
        return QWidget::event(event);
    }

    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (watched == parent() && event->type() == QEvent::Resize)
            setGeometry(static_cast<QWidget*>(parent())->rect());
        return QWidget::eventFilter(watched, event);
    }

    void paintEvent(QPaintEvent*) override
    {
        if (width() < 2 || height() < 2) return;
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        const qreal elapsed = m_clock.elapsed() / 1000.0;
        const qreal w = width();
        const qreal h = height();
        // Fine snowfall plus softly rising glass bubbles restore the ambient motion.
        for (int i = 0; i < 3; ++i) {
            const qreal seed = i * 0.61803398875;
            const qreal xBase = std::fmod(seed * w * 1.73, w);
            const qreal speed = 13.0 + (i % 5) * 4.0;
            const qreal y = std::fmod(seed * h + elapsed * speed, h);
            const qreal drift = qSin(elapsed * 0.55 + seed * 18.0) * (8.0 + (i % 4) * 3.0);
            const qreal radius = 0.8 + (i % 3) * 0.38;
            const int alpha = 32 + (i % 4) * 12;
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(255, 248, 250, alpha));
            painter.drawEllipse(QPointF(xBase + drift, y), radius, radius);
        }
        for (int i = 0; i < 4; ++i) {
            const qreal seed = i * 0.754877666;
            const qreal xBase = std::fmod(seed * w * 2.13 + 31.0, w);
            const qreal speed = 10.0 + (i % 5) * 3.2;
            const qreal y = h - std::fmod(seed * h + elapsed * speed, h);
            const qreal drift = qSin(elapsed * 0.42 + seed * 15.0) * (12.0 + (i % 4) * 4.0);
            const qreal radius = 2.4 + (i % 4) * 1.35;
            const QPointF center(xBase + drift, y);
            painter.setPen(QPen(QColor(255, 235, 242, 62 + (i % 3) * 16), 0.9));
            painter.setBrush(QColor(255, 225, 235, 9 + (i % 3) * 4));
            painter.drawEllipse(center, radius, radius);
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(255, 255, 255, 72));
            painter.drawEllipse(center + QPointF(-radius * 0.32, -radius * 0.34),
                                qMax<qreal>(0.7, radius * 0.19), qMax<qreal>(0.7, radius * 0.19));
        }
    }

private:
    QElapsedTimer m_clock;
    QTimer* m_timer = nullptr;
};

class VolcanoWallpaperLayer final : public QWidget {
public:
    explicit VolcanoWallpaperLayer(QWidget* parent) : QWidget(parent)
    {
        setAttribute(Qt::WA_TransparentForMouseEvents, true);
        setAttribute(Qt::WA_NoSystemBackground, true);
        setAttribute(Qt::WA_TranslucentBackground, true);
        if (parent) {
            setGeometry(parent->rect());
            parent->installEventFilter(this);
        }
        lower();
    }

    void setWallpaper(const QString& path)
    {
        m_wallpaper = path.isEmpty() ? QPixmap() : QPixmap(path);
        updateScaledWallpaper();
        update();
    }

protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (watched == parent() && event->type() == QEvent::Resize) {
            setGeometry(static_cast<QWidget*>(parent())->rect());
            updateScaledWallpaper();
            update();
        }
        return QWidget::eventFilter(watched, event);
    }

    void paintEvent(QPaintEvent*) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::SmoothPixmapTransform);
        if (m_wallpaper.isNull()) {
            QLinearGradient fallback(0, 0, width(), height());
            fallback.setColorAt(0.0, QColor("#3a1019"));
            fallback.setColorAt(0.48, QColor("#170d13"));
            fallback.setColorAt(1.0, QColor("#090a10"));
            painter.fillRect(rect(), fallback);
            return;
        }
        const int x = qMax(0, (m_scaledWallpaper.width() - width()) / 2);
        const int y = qMax(0, (m_scaledWallpaper.height() - height()) / 2);
        painter.drawPixmap(rect(), m_scaledWallpaper, QRect(x, y, width(), height()));
    }

private:
    void updateScaledWallpaper()
    {
        if (m_wallpaper.isNull() || width() < 1 || height() < 1) {
            m_scaledWallpaper = QPixmap();
            return;
        }
        m_scaledWallpaper = m_wallpaper.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::FastTransformation);
    }

    QPixmap m_wallpaper;
    QPixmap m_scaledWallpaper;
};

class VolcanoClickSound final : public QObject {
public:
    explicit VolcanoClickSound(QObject* parent = nullptr) : QObject(parent), m_sound(new QSoundEffect(this))
    {
        const QString directory = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/sounds";
        QDir().mkpath(directory);
        const QString path = directory + "/ui-click.wav";
        if (!QFileInfo::exists(path)) {
            constexpr quint32 sampleRate = 22050;
            constexpr quint32 sampleCount = 1323; // 60 ms
            QByteArray pcm;
            pcm.reserve(sampleCount * 2);
            for (quint32 i = 0; i < sampleCount; ++i) {
                const qreal t = qreal(i) / sampleCount;
                const qreal envelope = (1.0 - t) * (1.0 - t);
                const qreal frequency = 1180.0 - 420.0 * t;
                const qreal sample = qSin(2.0 * 3.14159265358979323846 * frequency * qreal(i) / sampleRate) * envelope * 5200.0;
                const qint16 value = qint16(sample);
                pcm.append(char(value & 0xff));
                pcm.append(char((quint16(value) >> 8) & 0xff));
            }
            QByteArray wav("RIFF", 4);
            auto put16 = [&wav](quint16 v) { wav.append(char(v & 0xff)); wav.append(char((v >> 8) & 0xff)); };
            auto put32 = [&wav](quint32 v) {
                wav.append(char(v & 0xff)); wav.append(char((v >> 8) & 0xff));
                wav.append(char((v >> 16) & 0xff)); wav.append(char((v >> 24) & 0xff));
            };
            put32(36 + quint32(pcm.size()));
            wav.append("WAVEfmt ", 8);
            put32(16); put16(1); put16(1); put32(sampleRate); put32(sampleRate * 2); put16(2); put16(16);
            wav.append("data", 4); put32(quint32(pcm.size())); wav.append(pcm);
            QFile output(path);
            if (output.open(QIODevice::WriteOnly)) output.write(wav);
        }
        m_sound->setSource(QUrl::fromLocalFile(path));
        m_sound->setLoopCount(1);
        m_sound->setVolume(0.22f);
    }

protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        // Avoid audio wakeups and UI sound work while a game is active.
        if (!APPLICATION->updatesAreAllowed())
            return QObject::eventFilter(watched, event);
        if (event->type() == QEvent::MouseButtonPress) {
            if (auto* button = qobject_cast<QAbstractButton*>(watched); button && button->isEnabled())
                m_sound->play();
        }
        return QObject::eventFilter(watched, event);
    }

private:
    QSoundEffect* m_sound;
};

class VolcanoAdFilter final : public QWebEngineUrlRequestInterceptor {
public:
    using QWebEngineUrlRequestInterceptor::QWebEngineUrlRequestInterceptor;
    void interceptRequest(QWebEngineUrlRequestInfo& info) override
    {
        const QString host = info.requestUrl().host().toLower();
        static const QStringList blocked = {
            "doubleclick.net", "googlesyndication.com", "googleadservices.com",
            "adservice.google.com", "pagead2.googlesyndication.com",
            "securepubads.g.doubleclick.net", "ads.youtube.com",
            "imasdk.googleapis.com"
        };
        for (const auto& domain : blocked) {
            if (host == domain || host.endsWith("." + domain)) {
                info.block(true);
                return;
            }
        }
        // Filter known YouTube ad endpoints without blocking its player API.
        const QString path = info.requestUrl().path().toLower();
        if ((host == "youtube.com" || host.endsWith(".youtube.com")) &&
            (path.startsWith("/pagead/") || path.startsWith("/api/stats/ads") ||
             path.startsWith("/ptracking"))) {
            info.block(true);
        }
    }
};
}

#include <BaseInstance.h>
#include <BuildConfig.h>
#include <DesktopServices.h>
#include <InstanceList.h>
#include <MMCZip.h>
#include <icons/IconList.h>
#include <java/JavaInstallList.h>
#include <java/JavaUtils.h>
#include <launch/LaunchTask.h>
#include <minecraft/MinecraftInstance.h>
#include <minecraft/auth/AccountList.h>
#include <net/ApiDownload.h>
#include <net/NetJob.h>
#include <news/NewsChecker.h>
#include <tools/BaseProfiler.h>
#include <updater/ExternalUpdater.h>
#include "InstanceWindow.h"

#include "ui/GuiUtil.h"
#include "ui/ViewLogWindow.h"
#include "ui/dialogs/AboutDialog.h"
#include "ui/dialogs/CopyInstanceDialog.h"
#include "ui/dialogs/CreateShortcutDialog.h"
#include "ui/dialogs/CustomMessageBox.h"
#include "ui/dialogs/ExportInstanceDialog.h"
#include "ui/dialogs/ExportPackDialog.h"
#include "ui/dialogs/IconPickerDialog.h"
#include "ui/dialogs/ImportResourceDialog.h"
#include "ui/dialogs/NewInstanceDialog.h"
#include "ui/dialogs/NewsDialog.h"
#include "ui/dialogs/ProgressDialog.h"
#include "ui/instanceview/InstanceDelegate.h"
#include "ui/instanceview/InstanceProxyModel.h"
#include "ui/instanceview/InstanceView.h"
#include "ui/themes/ITheme.h"
#include "ui/themes/ThemeManager.h"
#include "ui/widgets/LabeledToolButton.h"

#include "minecraft/PackProfile.h"
#include "minecraft/VersionFile.h"
#include "minecraft/WorldList.h"
#include "minecraft/mod/ModFolderModel.h"
#include "minecraft/mod/ResourcePackFolderModel.h"
#include "minecraft/mod/ShaderPackFolderModel.h"
#include "minecraft/mod/TexturePackFolderModel.h"
#include "minecraft/mod/tasks/LocalResourceParse.h"

#include "modplatform/ModIndex.h"
#include "modplatform/flame/FlameAPI.h"
#include "modplatform/flame/FlameModIndex.h"

#include "KonamiCode.h"

#include "InstanceCopyTask.h"
#include "InstanceDirUpdate.h"

#include "Json.h"

#include "MMCTime.h"

class VolcanoWobbleEffect final : public QGraphicsEffect
{
public:
    explicit VolcanoWobbleEffect(QWidget* target) : QGraphicsEffect(), m_animation(this)
    {
        target->setAttribute(Qt::WA_Hover, true);
        target->setMouseTracking(true);
        target->installEventFilter(this);
        target->setGraphicsEffect(this);
        m_animation.setDuration(520);
        m_animation.setStartValue(0.0);
        m_animation.setKeyValueAt(0.18, 5.2);
        m_animation.setKeyValueAt(0.38, -4.0);
        m_animation.setKeyValueAt(0.58, 2.8);
        m_animation.setKeyValueAt(0.78, -1.3);
        m_animation.setEndValue(0.0);
        m_animation.setEasingCurve(QEasingCurve::OutCubic);
        connect(&m_animation, &QVariantAnimation::valueChanged, this, [this](const QVariant& value) {
            m_angle = value.toReal();
            m_scale = (m_hovered ? 1.13 : 1.0) + (qAbs(m_angle) / 5.2) * 0.055;
            update();
        });
        connect(&m_animation, &QVariantAnimation::finished, this, [this] {
            m_angle = 0.0;
            m_scale = m_hovered ? 1.13 : 1.0;
            update();
        });
    }

public:
    void wobble()
    {
        m_animation.stop();
        m_animation.start();
    }

protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (event->type() == QEvent::Enter || event->type() == QEvent::HoverEnter) {
            m_hovered = true;
            wobble();
        } else if (event->type() == QEvent::Leave || event->type() == QEvent::HoverLeave) {
            m_hovered = false;
            m_animation.stop();
            m_angle = 0.0;
            m_scale = 1.0;
            update();
        }
        return QGraphicsEffect::eventFilter(watched, event);
    }

    QRectF boundingRectFor(const QRectF& rect) const override
    {
        return rect.adjusted(-9.0, -9.0, 9.0, 9.0);
    }

    void draw(QPainter* painter) override
    {
        const QRectF bounds = sourceBoundingRect(Qt::LogicalCoordinates);
        painter->save();
        painter->translate(bounds.center());
        painter->rotate(m_angle);
        painter->scale(m_scale, m_scale);
        painter->translate(-bounds.center());
        drawSource(painter);
        painter->restore();
    }

private:
    QVariantAnimation m_animation;
    qreal m_angle = 0.0;
    qreal m_scale = 1.0;
    bool m_hovered = false;
};


// Apply the same elastic response across the launcher's interactive controls,
// including controls created later inside settings and other dialogs.
class VolcanoGlobalWobbleFilter final : public QObject
{
public:
    explicit VolcanoGlobalWobbleFilter(QObject* parent = nullptr) : QObject(parent) {}

protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (event->type() != QEvent::Enter && event->type() != QEvent::HoverEnter)
            return QObject::eventFilter(watched, event);

        auto* widget = qobject_cast<QWidget*>(watched);
        if (!widget || !widget->isEnabled())
            return QObject::eventFilter(watched, event);

        const bool interactive =
            qobject_cast<QAbstractButton*>(widget) ||
            qobject_cast<QComboBox*>(widget) ||
            qobject_cast<QAbstractSlider*>(widget) ||
            qobject_cast<QAbstractSpinBox*>(widget) ||
            qobject_cast<QLineEdit*>(widget) ||
            qobject_cast<QTabBar*>(widget);

        if (!interactive)
            return QObject::eventFilter(watched, event);

        // Reuse our effect on every hover. The old guard skipped widgets once
        // an effect had been attached, so controls only animated on first entry.
        if (auto* effect = dynamic_cast<VolcanoWobbleEffect*>(widget->graphicsEffect())) {
            effect->wobble();
        } else if (!widget->graphicsEffect()) {
            auto* newEffect = new VolcanoWobbleEffect(widget);
            newEffect->wobble();
        }
        return QObject::eventFilter(watched, event);
    }
};

namespace {
QString profileInUseFilter(const QString& profile, bool used)
{
    if (used) {
        return QObject::tr("%1 (in use)").arg(profile);
    } else {
        return profile;
    }
}
}  // namespace

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Keep elastic effects scoped to the custom navigation dock. Installing a
    // graphics effect on every settings control forces extra off-screen painting
    // and wastes CPU on low-end systems. Native hover styles remain lightweight.

    // Keep every popup menu visually consistent with Volcano's rounded red glass UI.
    const QString volcanoMenuStyle = QStringLiteral(
        "QMenu {"
        " background-color: rgba(29, 14, 22, 248);"
        " color: #f7e9ed;"
        " border: 1px solid rgba(255, 112, 139, 105);"
        " border-radius: 14px;"
        " padding: 7px;"
        "}"
        "QMenu::item {"
        " color: #f7e9ed;"
        " background: transparent;"
        " padding: 8px 28px 8px 14px;"
        " margin: 2px 3px;"
        " border-radius: 8px;"
        "}"
        "QMenu::item:selected {"
        " color: #ffffff;"
        " background-color: rgba(190, 42, 78, 205);"
        "}"
        "QMenu::item:disabled {"
        " color: rgba(235, 205, 214, 145);"
        "}"
        "QMenu::separator {"
        " height: 1px;"
        " background: rgba(255, 130, 154, 75);"
        " margin: 5px 8px;"
        "}"
        "QDialog {"
        " background-color: #1d0e16;"
        " color: #f7e9ed;"
        " border: 1px solid rgba(255, 112, 139, 105);"
        " border-radius: 16px;"
        "}"
        "QMessageBox, QFileDialog {"
        " background-color: #1d0e16;"
        " color: #f7e9ed;"
        "}"
        "QDialog QLabel, QMessageBox QLabel {"
        " color: #f7e9ed;"
        "}"
        "QDialog QTabWidget::pane {"
        " border: 1px solid rgba(255, 112, 139, 75);"
        " border-radius: 10px;"
        " background: rgba(38, 17, 27, 220);"
        "}"
        "QDialog QTabBar::tab {"
        " background: rgba(52, 24, 36, 220);"
        " color: #e9cbd3;"
        " padding: 7px 13px;"
        " margin: 2px;"
        " border-radius: 7px;"
        "}"
        "QDialog QTabBar::tab:selected {"
        " background: rgba(190, 42, 78, 205);"
        " color: white;"
        "}"
    );
    qApp->setStyleSheet(qApp->styleSheet() + volcanoMenuStyle);
    for (auto* menu : findChildren<QMenu*>()) {
        menu->setAttribute(Qt::WA_TranslucentBackground, true);
    }
    // A short, quiet synthesized click sound for buttons throughout the launcher.
    auto* clickSound = new VolcanoClickSound(this);
    qApp->installEventFilter(clickSound);

    // Render the wallpaper on a dedicated bottom layer so later central-widget
    // stylesheets cannot replace or hide the selected image.
    auto* wallpaperLayer = new VolcanoWallpaperLayer(ui->centralWidget);
    auto setVolcanoWallpaper = [wallpaperLayer](const QString& path) {
        wallpaperLayer->setWallpaper(path.isEmpty() || !QFileInfo::exists(path) ? QString() : path);
    };

    setWindowIcon(APPLICATION->logo());
    setWindowTitle(APPLICATION->applicationDisplayName());
#ifndef QT_NO_ACCESSIBILITY
    setAccessibleName(BuildConfig.LAUNCHER_DISPLAYNAME);
#endif

    // instance toolbar stuff
    {
        // Qt doesn't like vertical moving toolbars, so we have to force them...
        // See https://github.com/PolyMC/PolyMC/issues/493
        // Orientation is selected by the Volcano workspace layout below.

        // if you try to add a widget to a toolbar in a .ui file
        // qt designer will delete it when you save the file >:(
        changeIconButton = new LabeledToolButton(this);
        changeIconButton->setObjectName(QStringLiteral("changeIconButton"));
        changeIconButton->setIcon(QIcon::fromTheme("news"));
        changeIconButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        connect(changeIconButton, &QToolButton::clicked, this, &MainWindow::on_actionChangeInstIcon_triggered);
        ui->instanceToolBar->insertWidgetBefore(ui->actionLaunchInstance, changeIconButton);

        renameButton = new LabeledToolButton(this);
        renameButton->setObjectName(QStringLiteral("renameButton"));
        renameButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        connect(renameButton, &QToolButton::clicked, this, &MainWindow::on_actionRenameInstance_triggered);
        ui->instanceToolBar->insertWidgetBefore(ui->actionLaunchInstance, renameButton);

        ui->instanceToolBar->insertSeparator(ui->actionLaunchInstance);

        // restore the instance toolbar settings
        auto const setting_name = QString("WideBarVisibility_%1").arg(ui->instanceToolBar->objectName());
        instanceToolbarSetting = APPLICATION->settings()->getOrRegisterSetting(setting_name);

        ui->instanceToolBar->setVisibilityState(QByteArray::fromBase64(instanceToolbarSetting->get().toString().toUtf8()));

        ui->instanceToolBar->addContextMenuAction(ui->newsToolBar->toggleViewAction());
        ui->instanceToolBar->addContextMenuAction(ui->instanceToolBar->toggleViewAction());
        ui->instanceToolBar->addContextMenuAction(ui->actionToggleStatusBar);
        ui->instanceToolBar->addContextMenuAction(ui->actionLockToolbars);
    }

    // set the menu for the folders help, accounts, and export tool buttons
    {
        auto foldersMenuButton = dynamic_cast<QToolButton*>(ui->mainToolBar->widgetForAction(ui->actionFoldersButton));
        ui->actionFoldersButton->setMenu(ui->foldersMenu);
        foldersMenuButton->setPopupMode(QToolButton::InstantPopup);

        helpMenuButton = dynamic_cast<QToolButton*>(ui->mainToolBar->widgetForAction(ui->actionHelpButton));
        ui->actionHelpButton->setMenu(new QMenu(this));
        ui->actionHelpButton->menu()->addActions(ui->helpMenu->actions());
        ui->actionHelpButton->menu()->removeAction(ui->actionCheckUpdate);
        helpMenuButton->setPopupMode(QToolButton::InstantPopup);

        auto accountMenuButton = dynamic_cast<QToolButton*>(ui->mainToolBar->widgetForAction(ui->actionAccountsButton));
        accountMenuButton->setPopupMode(QToolButton::InstantPopup);

        // A dedicated top-toolbar Play control: the main button launches the
        // selected instance directly, while its arrow keeps the launch-options menu.
        ui->actionLaunchInstance->setText(tr("Play"));
        ui->actionLaunchInstance->setIcon(QIcon::fromTheme(QStringLiteral("media-playback-start")));
        ui->mainToolBar->insertAction(ui->actionFoldersButton, ui->actionLaunchInstance);
        if (auto* playButton = qobject_cast<QToolButton*>(ui->mainToolBar->widgetForAction(ui->actionLaunchInstance))) {
            playButton->setObjectName(QStringLiteral("volcanoTopPlayButton"));
            playButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
            playButton->setPopupMode(QToolButton::MenuButtonPopup);
            playButton->setIconSize(QSize(19, 19));
            playButton->setMinimumHeight(36);
            playButton->setCursor(Qt::PointingHandCursor);
            playButton->setStyleSheet(QStringLiteral(R"(
                QToolButton#volcanoTopPlayButton {
                    color: #fff8fa;
                    font-weight: 700;
                    letter-spacing: 0.4px;
                    padding: 7px 17px;
                    border: 1px solid rgba(255, 190, 205, 150);
                    border-radius: 12px;
                    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                        stop:0 #e94b68, stop:1 #a90e35);
                }
                QToolButton#volcanoTopPlayButton:hover {
                    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                        stop:0 #ff6680, stop:1 #c51b46);
                    border-color: rgba(255, 225, 232, 220);
                }
                QToolButton#volcanoTopPlayButton:pressed {
                    background: #850b2b;
                    padding-top: 8px;
                    padding-bottom: 6px;
                }
                QToolButton#volcanoTopPlayButton:disabled {
                    color: rgba(255, 235, 239, 105);
                    background: rgba(90, 35, 49, 110);
                    border-color: rgba(255, 190, 205, 45);
                }
                QToolButton#volcanoTopPlayButton::menu-button {
                    width: 20px;
                    border-left: 1px solid rgba(255, 220, 228, 85);
                    border-top-right-radius: 11px;
                    border-bottom-right-radius: 11px;
                }
            )"));
        }

        auto exportInstanceMenu = new QMenu(this);
        exportInstanceMenu->addAction(ui->actionExportInstanceZip);
        exportInstanceMenu->addAction(ui->actionExportInstanceMrPack);
        exportInstanceMenu->addAction(ui->actionExportInstanceFlamePack);
        ui->actionExportInstance->setMenu(exportInstanceMenu);
    }

    // hide, disable and show stuff
    {
        ui->actionReportBug->setVisible(!BuildConfig.BUG_TRACKER_URL.isEmpty());
        ui->actionTELEGRAM->setVisible(!BuildConfig.TELEGRAM_URL.isEmpty());
        ui->actionDISCORD->setVisible(!BuildConfig.DISCORD_URL.isEmpty());
        ui->actionREDDIT->setVisible(!BuildConfig.SUBREDDIT_URL.isEmpty());

        ui->actionCheckUpdate->setVisible(APPLICATION->updaterEnabled());

#ifndef Q_OS_MAC
        ui->actionAddToPATH->setVisible(false);
#endif

        // disabled until we have an instance selected
        ui->instanceToolBar->setEnabled(false);
        setInstanceActionsEnabled(false);

        // add a close button at the end of the main toolbar when running on gamescope / steam deck
        // this is only needed on gamescope because it defaults to an X11/XWayland session and
        // does not implement decorations
        if (qgetenv("XDG_CURRENT_DESKTOP") == "gamescope") {
            ui->mainToolBar->addAction(ui->actionCloseWindow);
        }

        ui->actionViewJavaFolder->setEnabled(BuildConfig.JAVA_DOWNLOADER_ENABLED);
    }

    {  // logs viewing
        connect(ui->actionViewLog, &QAction::triggered, this, [] { APPLICATION->showLogWindow(); });
    }

    // add the toolbar toggles to the view menu
    ui->viewMenu->addAction(ui->instanceToolBar->toggleViewAction());
    ui->viewMenu->addAction(ui->newsToolBar->toggleViewAction());

    updateThemeMenu();
    updateMainToolBar();
    // OSX magic.
    setUnifiedTitleAndToolBarOnMac(true);

    // Global shortcuts
    {
        // you can't set QKeySequence::StandardKey shortcuts in qt designer >:(
        ui->actionAddInstance->setShortcut(QKeySequence::New);
        ui->actionSettings->setShortcut(QKeySequence::Preferences);
        ui->actionUndoTrashInstance->setShortcut(QKeySequence::Undo);
        ui->actionDeleteInstance->setShortcuts({ QKeySequence(tr("Backspace")), QKeySequence::Delete });
        ui->actionCloseWindow->setShortcut(QKeySequence::Close);
        connect(ui->actionCloseWindow, &QAction::triggered, APPLICATION, &Application::closeCurrentWindow);

        // FIXME: This is kinda weird. and bad. We need some kind of managed shutdown.
        auto q = new QShortcut(QKeySequence::Quit, this);
        connect(q, &QShortcut::activated, APPLICATION, &Application::quit);
    }

    // Konami Code
    {
        secretEventFilter = new KonamiCode(this);
        connect(secretEventFilter, &KonamiCode::triggered, this, &MainWindow::konamiTriggered);
    }

    // Volcano skin studio and embedded music services.
    {
        auto skinAction = new QAction(QIcon::fromTheme("user-identity"), tr("Skins"), this);
        skinAction->setObjectName(QStringLiteral("volcanoSkinAction"));
        skinAction->setToolTip(tr("Preview and change your Minecraft skin"));
        ui->mainToolBar->addAction(skinAction);
        connect(skinAction, &QAction::triggered, this, [this] {
            auto account = APPLICATION->accounts()->defaultAccount();
            auto dialog = new QDialog(this);
            dialog->setAttribute(Qt::WA_DeleteOnClose);
            dialog->setWindowTitle(tr("Volcano Skin Studio"));
            dialog->setMinimumSize(560, 440);
            auto root = new QVBoxLayout(dialog);
            root->setContentsMargins(10, 10, 10, 10);
            root->setSpacing(6);

            auto heading = new QLabel(tr("SKIN STUDIO  /  BROWSE & APPLY"), dialog);
            heading->setStyleSheet("font-size:15px;font-weight:800;letter-spacing:1px;color:#ff777f;");
            root->addWidget(heading);
            auto accountLabel = new QLabel(tr("Browse skins, import PNG files, and keep a local skin library. Microsoft upload is optional."), dialog);
            root->addWidget(accountLabel);
            auto skinButtons = new QHBoxLayout();
            auto localSkinButton = new QPushButton(tr("Import local PNG"), dialog);
            auto openSkinFolder = new QPushButton(tr("Local skin folder"), dialog);
            skinButtons->addWidget(localSkinButton);
            skinButtons->addWidget(openSkinFolder);
            root->addLayout(skinButtons);
            QObject::connect(openSkinFolder, &QPushButton::clicked, dialog, [dialog] {
                const QString directory = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/skins";
                QDir().mkpath(directory);
                QDesktopServices::openUrl(QUrl::fromLocalFile(directory));
            });
            QObject::connect(localSkinButton, &QPushButton::clicked, dialog, [dialog, accountLabel] {
                // Include uppercase extensions too: Linux file pickers may treat
                // the original lowercase-only filter as case-sensitive.
                QFileDialog picker(dialog);
                picker.setWindowTitle(QObject::tr("Import Minecraft skin"));
                picker.setDirectory(QDir::homePath());
                picker.setFileMode(QFileDialog::ExistingFile);
                picker.setAcceptMode(QFileDialog::AcceptOpen);
                picker.setNameFilters({
                    QObject::tr("PNG skin images (*.png *.PNG *.Png)"),
                    QObject::tr("All files (*)")
                });
                const QStringList selectedFiles = picker.exec() == QDialog::Accepted
                    ? picker.selectedFiles() : QStringList{};
                if (selectedFiles.isEmpty()) return;
                const QString file = selectedFiles.first();

                // Validate the image data instead of its filename extension.
                // Some Linux file dialogs return paths whose suffix differs
                // from the selected filter even when the file is a valid PNG.
                QImageReader imageReader(file);
                imageReader.setDecideFormatFromContent(true);
                const QImage skinImage = imageReader.read();
                if (skinImage.isNull() || imageReader.format().toLower() != QByteArrayLiteral("png")) {
                    QMessageBox::warning(dialog, QObject::tr("Unsupported image"),
                        QObject::tr("The selected file could not be read as a PNG image."));
                    return;
                }
                QPixmap texture = QPixmap::fromImage(skinImage);
                if (texture.isNull() || !((texture.width() == 64 && (texture.height() == 64 || texture.height() == 32)) ||
                                          (texture.width() == 128 && texture.height() == 128))) {
                    QMessageBox::warning(dialog, QObject::tr("Invalid skin"),
                        QObject::tr("Choose a valid 64×64, 64×32, or 128×128 PNG skin texture."));
                    return;
                }
                const QString directory = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/skins";
                QDir().mkpath(directory);
                const QString target = directory + "/" + QFileInfo(file).completeBaseName() + ".png";
                if (!QFile::copy(file, target) && QFileInfo(file).absoluteFilePath() != QFileInfo(target).absoluteFilePath()) {
                    QFile::remove(target);
                    if (!QFile::copy(file, target)) {
                        QMessageBox::warning(dialog, QObject::tr("Import failed"), QObject::tr("Could not copy skin into the local skin library."));
                        return;
                    }
                }
                accountLabel->setText(QObject::tr("Saved locally: %1. Offline game use requires a client-side skin loader mod; vanilla offline mode cannot upload a profile skin.").arg(QFileInfo(target).fileName()));
            });
            auto currentSkin = new QLabel(dialog);
            currentSkin->setAlignment(Qt::AlignCenter);
            currentSkin->setMinimumHeight(112);
            currentSkin->setMaximumHeight(126);
            currentSkin->setText(account && account->hasProfile()
                ? tr("Loading current skin preview…")
                : tr("Current skin preview appears here after sign-in."));
            root->addWidget(currentSkin);

            auto search = new QLineEdit(dialog);
            search->setPlaceholderText(tr("Search skins: hoodie, anime, creeper…"));
            root->addWidget(search);
            auto scroll = new QScrollArea(dialog);
            scroll->setWidgetResizable(true);
            auto gridHost = new QWidget(scroll);
            auto grid = new QGridLayout(gridHost);
            grid->setContentsMargins(4, 4, 4, 4);
            grid->setSpacing(7);
            scroll->setWidget(gridHost);
            root->addWidget(scroll, 1);
            auto attribution = new QLabel(tr("Skin catalogue by Mosaicary · Select a skin to preview and apply"), dialog);
            attribution->setStyleSheet("color:rgba(235,225,230,170);font-size:10px;");
            root->addWidget(attribution);

            auto network = new QNetworkAccessManager(dialog);
            if (account && account->hasProfile()) {
                const QUrl currentUrl(QString("https://crafatar.com/renders/body/%1?overlay").arg(account->profileId()));
                auto currentReply = network->get(QNetworkRequest(currentUrl));
                connect(currentReply, &QNetworkReply::finished, dialog, [currentReply, currentSkin] {
                    QPixmap image;
                    if (image.loadFromData(currentReply->readAll()))
                        currentSkin->setPixmap(image.scaled(92, 118, Qt::KeepAspectRatio, Qt::SmoothTransformation));
                    else
                        currentSkin->setText(QObject::tr("Current skin preview unavailable."));
                    currentReply->deleteLater();
                });
            }
            auto debounce = new QTimer(dialog);
            debounce->setSingleShot(true);
            debounce->setInterval(350);
            auto loadSkins = std::make_shared<std::function<void(QString)>>();
            *loadSkins = [network, grid, gridHost, dialog, account](QString query) {
                while (auto item = grid->takeAt(0)) {
                    if (item->widget()) item->widget()->deleteLater();
                    delete item;
                }
                auto loading = new QLabel(QObject::tr("Loading skin catalogue…"), gridHost);
                loading->setAlignment(Qt::AlignCenter);
                grid->addWidget(loading, 0, 0, 1, 3);
                QUrl url("https://mosaicary.com/api/skins");
                QUrlQuery params;
                params.addQueryItem("size", "64");
                params.addQueryItem("per", "36");
                params.addQueryItem("sort", "popular");
                if (!query.trimmed().isEmpty()) params.addQueryItem("q", query.trimmed());
                url.setQuery(params);
                auto reply = network->get(QNetworkRequest(url));
                QObject::connect(reply, &QNetworkReply::finished, dialog,
                    [reply, grid, gridHost, network, dialog, account] {
                        while (auto item = grid->takeAt(0)) {
                            if (item->widget()) item->widget()->deleteLater();
                            delete item;
                        }
                        if (reply->error() != QNetworkReply::NoError) {
                            auto error = new QLabel(QObject::tr("Could not load skins. Check your connection and try again."), gridHost);
                            error->setAlignment(Qt::AlignCenter);
                            grid->addWidget(error, 0, 0, 1, 3);
                            reply->deleteLater();
                            return;
                        }
                        const auto document = QJsonDocument::fromJson(reply->readAll());
                        const auto skins = document.object().value("skins").toArray();
                        reply->deleteLater();
                        if (skins.isEmpty()) {
                            auto empty = new QLabel(QObject::tr("No skins found. Try another search."), gridHost);
                            empty->setAlignment(Qt::AlignCenter);
                            grid->addWidget(empty, 0, 0, 1, 3);
                            return;
                        }
                        int index = 0;
                        for (const auto& value : skins) {
                            const auto skin = value.toObject();
                            const QString name = skin.value("name").toString(QObject::tr("Unnamed skin"));
                            const QString author = skin.value("by").toString();
                            const QString picture = skin.value("picture").toString();
                            const QString png = skin.value("png").toString();
                            const QString variant = skin.value("arms").toString() == "slim" ? "slim" : "classic";
                            auto card = new QToolButton(gridHost);
                            card->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
                            card->setText(author.isEmpty() ? name : name + "\n" + author);
                            card->setIconSize(QSize(92, 92));
                            card->setMinimumSize(122, 142);
                            card->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
                            card->setToolTip(name);
                            grid->addWidget(card, index / 3, index % 3);
                            ++index;
                            auto imageReply = network->get(QNetworkRequest(QUrl(picture)));
                            QObject::connect(imageReply, &QNetworkReply::finished, card, [imageReply, card] {
                                QPixmap pixmap;
                                if (pixmap.loadFromData(imageReply->readAll()))
                                    card->setIcon(QIcon(pixmap));
                                imageReply->deleteLater();
                            });
                            QObject::connect(card, &QToolButton::clicked, dialog,
                                [network, dialog, account, png, variant, name] {
                                    if (!account || account->accountType() != AccountType::MSA ||
                                        !account->ownsMinecraft() || account->accessToken().isEmpty()) {
                                        auto download = network->get(QNetworkRequest(QUrl(png)));
                                        QObject::connect(download, &QNetworkReply::finished, dialog,
                                            [download, dialog, name] {
                                                const QByteArray bytes = download->readAll();
                                                if (download->error() != QNetworkReply::NoError || bytes.isEmpty()) {
                                                    QMessageBox::warning(dialog, QObject::tr("Skin unavailable"), QObject::tr("Could not download this skin."));
                                                    download->deleteLater();
                                                    return;
                                                }
                                                const QString directory = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/skins";
                                                QDir().mkpath(directory);
                                                const QString target = directory + "/" + name;
                                                QFile output(target);
                                                if (!output.open(QIODevice::WriteOnly) || output.write(bytes) != bytes.size()) {
                                                    QMessageBox::warning(dialog, QObject::tr("Save failed"), QObject::tr("Could not save this skin locally."));
                                                } else {
                                                    QMessageBox::information(dialog, QObject::tr("Saved to local library"),
                                                        QObject::tr("%1 was saved locally. To display it in an offline Minecraft session, install a client-side skin loader mod.").arg(name));
                                                }
                                                download->deleteLater();
                                            });
                                        return;
                                    }
                                    auto download = network->get(QNetworkRequest(QUrl(png)));
                                    QObject::connect(download, &QNetworkReply::finished, dialog,
                                        [download, network, dialog, account, variant, name] {
                                            const QByteArray skinBytes = download->readAll();
                                            if (download->error() != QNetworkReply::NoError || skinBytes.isEmpty()) {
                                                QMessageBox::warning(dialog, QObject::tr("Skin unavailable"),
                                                    QObject::tr("The selected skin could not be downloaded."));
                                                download->deleteLater();
                                                return;
                                            }
                                            download->deleteLater();
                                            auto multipart = new QHttpMultiPart(QHttpMultiPart::FormDataType);
                                            QHttpPart filePart;
                                            filePart.setHeader(QNetworkRequest::ContentTypeHeader, "image/png");
                                            filePart.setHeader(QNetworkRequest::ContentDispositionHeader,
                                                QVariant("form-data; name=\"file\"; filename=\"volcano-skin.png\""));
                                            filePart.setBody(skinBytes);
                                            QHttpPart variantPart;
                                            variantPart.setHeader(QNetworkRequest::ContentDispositionHeader,
                                                QVariant("form-data; name=\"variant\""));
                                            variantPart.setBody(variant.toUtf8());
                                            multipart->append(filePart);
                                            multipart->append(variantPart);
                                            QNetworkRequest request(QUrl("https://api.minecraftservices.com/minecraft/profile/skins"));
                                            request.setRawHeader("Authorization", QByteArray("Bearer ") + account->accessToken().toUtf8());
                                            auto upload = network->post(request, multipart);
                                            multipart->setParent(upload);
                                            QObject::connect(upload, &QNetworkReply::finished, dialog, [upload, dialog, name] {
                                                if (upload->error() == QNetworkReply::NoError)
                                                    QMessageBox::information(dialog, QObject::tr("Skin applied"),
                                                        QObject::tr("%1 is now your active Minecraft skin.").arg(name));
                                                else
                                                    QMessageBox::warning(dialog, QObject::tr("Could not apply skin"),
                                                        QObject::tr("Minecraft rejected the skin upload. Your account may need to be refreshed.\n%1")
                                                            .arg(upload->errorString()));
                                                upload->deleteLater();
                                            });
                                        });
                                });
                        }
                        gridHost->adjustSize();
                    });
            };
            connect(search, &QLineEdit::textChanged, dialog, [debounce, loadSkins](const QString&) {
                debounce->start();
            });
            connect(debounce, &QTimer::timeout, dialog, [search, loadSkins] { (*loadSkins)(search->text()); });
            (*loadSkins)(QString());
            dialog->show();
        });

        auto wallpaperAction = new QAction(QIcon::fromTheme("preferences-desktop-wallpaper"), tr("Wallpaper"), this);
        wallpaperAction->setObjectName(QStringLiteral("volcanoWallpaperAction"));
        wallpaperAction->setToolTip(tr("Browse wallpapers and choose one without leaving Volcano"));
        ui->mainToolBar->addAction(wallpaperAction);
        auto wallpaperSetting = APPLICATION->settings()->getOrRegisterSetting("VolcanoWallpaper");
        auto applyWallpaper = [wallpaperSetting, setVolcanoWallpaper](const QString& path) {
            const QString savedPath = path.isEmpty() ? QString() : QFileInfo(path).absoluteFilePath();
            wallpaperSetting->set(savedPath);
            setVolcanoWallpaper(savedPath);
        };
        connect(wallpaperAction, &QAction::triggered, this, [this, applyWallpaper] {
            auto* dialog = new QDialog(this);
            dialog->setAttribute(Qt::WA_DeleteOnClose);
            dialog->setWindowTitle(tr("Volcano Wallpaper Gallery"));
            dialog->resize(820, 610);
            auto* root = new QVBoxLayout(dialog);
            root->setContentsMargins(18, 18, 18, 18);
            root->setSpacing(12);

            auto* heading = new QLabel(tr("Choose your atmosphere"), dialog);
            heading->setStyleSheet("font-size:22px;font-weight:900;color:#fff4fb;");
            auto* subtitle = new QLabel(tr("Layered red paper-cut art, 4K previews, and instant apply."), dialog);
            subtitle->setStyleSheet("color:rgba(255,240,250,175);");
            root->addWidget(heading);
            root->addWidget(subtitle);

            auto* toolbar = new QHBoxLayout();
            auto* localButton = new QPushButton(tr("Import image…"), dialog);
            auto* resetButton = new QPushButton(tr("Use default wallpaper"), dialog);
            toolbar->addWidget(localButton);
            toolbar->addWidget(resetButton);
            toolbar->addStretch(1);
            root->addLayout(toolbar);

            auto* scroll = new QScrollArea(dialog);
            scroll->setWidgetResizable(true);
            scroll->setFrameShape(QFrame::NoFrame);
            auto* gallery = new QWidget(scroll);
            auto* grid = new QGridLayout(gallery);
            grid->setContentsMargins(6, 6, 6, 6);
            grid->setHorizontalSpacing(14);
            grid->setVerticalSpacing(14);
            scroll->setWidget(gallery);
            root->addWidget(scroll, 1);

            dialog->setStyleSheet(R"(
                QDialog { background:#19090e; color:#fff4f2; }
                QPushButton { color:white; background:rgba(255,255,255,20);
                    border:1px solid rgba(255,255,255,65); border-radius:12px;
                    padding:9px 15px; font-weight:700; }
                QPushButton:hover { background:rgba(226,35,57,125); border-color:rgba(255,255,255,150); }
                QScrollArea { background:transparent; }
                QScrollBar:vertical { width:8px; background:transparent; }
                QScrollBar::handle:vertical { background:rgba(255,255,255,90); border-radius:4px; min-height:28px; }
            )");

            auto* network = new QNetworkAccessManager(dialog);
            auto saveAndApply = [this, dialog, applyWallpaper](const QByteArray& bytes, const QString& name) {
                QPixmap image;
                if (!image.loadFromData(bytes)) {
                    QMessageBox::warning(dialog, tr("Wallpaper"), tr("The selected image could not be decoded."));
                    return;
                }
                const QString directory = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/wallpapers";
                if (!QDir().mkpath(directory)) {
                    QMessageBox::warning(dialog, tr("Wallpaper"), tr("Could not create the wallpaper folder."));
                    return;
                }
                const QString path = directory + "/" + name + ".jpg";
                QFile output(path);
                if (!output.open(QIODevice::WriteOnly) || output.write(bytes) != bytes.size()) {
                    QMessageBox::warning(dialog, tr("Wallpaper"), tr("Could not save this wallpaper locally."));
                    return;
                }
                applyWallpaper(path);
                dialog->accept();
            };
            connect(localButton, &QPushButton::clicked, dialog, [this, dialog, applyWallpaper] {
                const QString file = QFileDialog::getOpenFileName(dialog, tr("Choose launcher wallpaper"), QDir::homePath(),
                    tr("Images (*.png *.jpg *.jpeg *.webp *.bmp)"));
                if (file.isEmpty()) return;
                if (QPixmap(file).isNull()) {
                    QMessageBox::warning(dialog, tr("Wallpaper"), tr("The selected image could not be loaded."));
                    return;
                }
                applyWallpaper(QFileInfo(file).absoluteFilePath());
                dialog->accept();
            });
            connect(resetButton, &QPushButton::clicked, dialog, [network, dialog, saveAndApply] {
                const QUrl defaultUrl(QStringLiteral(
                    "https://images.screenpaper.studio/dl/red-abstract-paper-cut-waves-wallpaper-desktop-4k.jpg"));
                auto* download = network->get(QNetworkRequest(defaultUrl));
                connect(download, &QNetworkReply::finished, dialog, [download, dialog, saveAndApply] {
                    const QByteArray bytes = download->readAll();
                    if (download->error() != QNetworkReply::NoError || bytes.isEmpty()) {
                        QMessageBox::warning(dialog, QObject::tr("Wallpaper"),
                                             QObject::tr("Could not download the default wallpaper."));
                    } else {
                        saveAndApply(bytes, QStringLiteral("volcano-default-red-papercut"));
                    }
                    download->deleteLater();
                });
            });

            // Curated red paper-cut wallpapers from Screenpaper (free for personal use).
            const QStringList names = {
                QStringLiteral("Red Paper Waves"), QStringLiteral("Red Paper Arcs"),
                QStringLiteral("Dark Crimson Layers"), QStringLiteral("Torn Paper Japan")
            };
            const QStringList urls = {
                QStringLiteral("https://images.screenpaper.studio/dl/red-abstract-paper-cut-waves-wallpaper-desktop-4k.jpg"),
                QStringLiteral("https://images.screenpaper.studio/dl/red-3d-paper-cut-abstract-arcs-wallpaper-desktop-4k.jpg"),
                QStringLiteral("https://images.screenpaper.studio/dl/dark-red-abstract-vector-folded-layers-wallpaper-desktop-4k.jpg"),
                QStringLiteral("https://images.screenpaper.studio/dl/dark-red-abstract-japan-collage-in-torn-paper-texture-wallpaper-desktop-4k.jpg")
            };
            for (int i = 0; i < names.size(); ++i) {
                auto* card = new QToolButton(gallery);
                card->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
                card->setText(names.at(i));
                card->setIconSize(QSize(236, 132));
                card->setFixedSize(254, 174);
                card->setCursor(Qt::PointingHandCursor);
                card->setStyleSheet("QToolButton{color:white;font-weight:800;background:rgba(255,255,255,24);border:1px solid rgba(255,255,255,95);border-top:1px solid rgba(255,255,255,205);border-radius:16px;padding:7px;} QToolButton:hover{background:rgba(220,35,55,110);border:1px solid rgba(255,255,255,210);}");
                grid->addWidget(card, i / 3, i % 3);
                const QUrl imageUrl(urls.at(i));
                auto* previewReply = network->get(QNetworkRequest(imageUrl));
                connect(previewReply, &QNetworkReply::finished, card, [previewReply, card] {
                    QPixmap preview;
                    if (previewReply->error() == QNetworkReply::NoError && preview.loadFromData(previewReply->readAll()))
                        card->setIcon(QIcon(preview.scaled(QSize(236, 132), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation)));
                    previewReply->deleteLater();
                });
                connect(card, &QToolButton::clicked, dialog, [network, imageUrl, i, dialog, card, saveAndApply] {
                    // Give the selected preview a quick, tactile zoom before applying it.
                    auto* zoomIn = new QPropertyAnimation(card, "iconSize", card);
                    zoomIn->setDuration(150);
                    zoomIn->setStartValue(QSize(236, 132));
                    zoomIn->setEndValue(QSize(246, 138));
                    zoomIn->setEasingCurve(QEasingCurve::OutBack);
                    auto* zoomOut = new QPropertyAnimation(card, "iconSize", card);
                    zoomOut->setDuration(110);
                    zoomOut->setStartValue(QSize(246, 138));
                    zoomOut->setEndValue(QSize(236, 132));
                    zoomOut->setEasingCurve(QEasingCurve::OutCubic);
                    auto* sequence = new QSequentialAnimationGroup(card);
                    sequence->addAnimation(zoomIn);
                    sequence->addAnimation(zoomOut);
                    connect(sequence, &QSequentialAnimationGroup::finished, card, [network, imageUrl, i, dialog, saveAndApply] {
                        auto* download = network->get(QNetworkRequest(imageUrl));
                        QObject::connect(download, &QNetworkReply::finished, dialog, [download, dialog, saveAndApply, i] {
                            const QByteArray bytes = download->readAll();
                            if (download->error() != QNetworkReply::NoError || bytes.isEmpty()) {
                                QMessageBox::warning(dialog, QObject::tr("Wallpaper"), QObject::tr("Could not download this wallpaper."));
                            } else {
                                saveAndApply(bytes, QStringLiteral("volcano-") + QString::number(i + 1));
                            }
                            download->deleteLater();
                        });
                    });
                    sequence->start(QAbstractAnimation::DeleteWhenStopped);
                });
            }
            grid->setColumnStretch(3, 1);
            dialog->show();
        });
        const QString savedWallpaper = wallpaperSetting->get().toString();
        setVolcanoWallpaper(savedWallpaper);

        auto musicAction = new QAction(QIcon::fromTheme("audio-headphones"), tr("Music"), this);
        musicAction->setObjectName(QStringLiteral("volcanoMusicAction"));
        musicAction->setToolTip(tr("Listen to Spotify and YouTube Music inside Volcano"));
        ui->mainToolBar->addAction(musicAction);
        connect(musicAction, &QAction::triggered, this, [this] {
            auto dialog = new QDialog(this);
            dialog->setAttribute(Qt::WA_DeleteOnClose);
            dialog->setWindowTitle(tr("Volcano Music"));
            dialog->resize(760, 520);
            auto layout = new QVBoxLayout(dialog);
            layout->setContentsMargins(10, 10, 10, 10);
            layout->setSpacing(8);
            auto tabs = new QTabWidget(dialog);
            const QString webData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/web-profile";
            QDir().mkpath(webData);
            auto profile = new QWebEngineProfile(QStringLiteral("VolcanoWeb"), dialog);
            profile->setPersistentStoragePath(webData);
            profile->setCachePath(webData + "/cache");
            profile->setHttpCacheType(QWebEngineProfile::DiskHttpCache);
            profile->setPersistentCookiesPolicy(QWebEngineProfile::AllowPersistentCookies);
            auto adFilter = new VolcanoAdFilter(profile);
            profile->setUrlRequestInterceptor(adFilter);
            auto makeWebPage = [profile](QWidget* host, QVBoxLayout* box, const QUrl& url) {
                auto view = new QWebEngineView(host);
                view->setPage(new QWebEnginePage(profile, view));
                view->setUrl(url);
                box->addWidget(view);
                return view;
            };
            auto spotifyPage = new QWidget(tabs);
            auto spotifyLayout = new QVBoxLayout(spotifyPage);
            spotifyLayout->setContentsMargins(0, 0, 0, 0);
            tabs->addTab(spotifyPage, tr("Spotify"));
            auto youtubeMusicPage = new QWidget(tabs);
            auto youtubeMusicLayout = new QVBoxLayout(youtubeMusicPage);
            youtubeMusicLayout->setContentsMargins(0, 0, 0, 0);
            tabs->addTab(youtubeMusicPage, tr("YT Music"));
            auto youtubePage = new QWidget(tabs);
            auto youtubeLayout = new QVBoxLayout(youtubePage);
            youtubeLayout->setContentsMargins(0, 0, 0, 0);
            auto youtubeBar = new QHBoxLayout();
            auto youtubeAddress = new QLineEdit(youtubePage);
            youtubeAddress->setPlaceholderText(tr("Search YouTube tutorials or paste a video URL…"));
            auto youtubeGo = new QPushButton(tr("Go"), youtubePage);
            youtubeBar->addWidget(youtubeAddress, 1);
            youtubeBar->addWidget(youtubeGo);
            youtubeLayout->addLayout(youtubeBar);
            tabs->addTab(youtubePage, tr("YouTube"));
            // Browsers are created on demand to keep idle memory use low.
            connect(tabs, &QTabWidget::currentChanged, dialog,
                [=](int index) {
                    if (index == 0 && !spotifyPage->property("webLoaded").toBool()) {
                        makeWebPage(spotifyPage, spotifyLayout, QUrl("https://open.spotify.com/"));
                        spotifyPage->setProperty("webLoaded", true);
                    } else if (index == 1 && !youtubeMusicPage->property("webLoaded").toBool()) {
                        makeWebPage(youtubeMusicPage, youtubeMusicLayout, QUrl("https://music.youtube.com/"));
                        youtubeMusicPage->setProperty("webLoaded", true);
                    } else if (index == 2 && !youtubePage->property("webLoaded").toBool()) {
                        auto view = makeWebPage(youtubePage, youtubeLayout, QUrl("https://www.youtube.com/"));
                        youtubePage->setProperty("webLoaded", true);
                        auto navigate = [view, youtubeAddress] {
                            const QString text = youtubeAddress->text().trimmed();
                            if (text.isEmpty()) return;
                            QUrl url(text);
                            if (url.scheme().isEmpty() && text.contains('.')) {
                                url = QUrl("https://" + text);
                            } else if (!url.isValid() || url.scheme().isEmpty()) {
                                QUrlQuery query;
                                query.addQueryItem("search_query", text);
                                url = QUrl("https://www.youtube.com/results");
                                url.setQuery(query);
                            }
                            view->setUrl(url);
                        };
                        connect(youtubeGo, &QPushButton::clicked, dialog, navigate);
                        connect(youtubeAddress, &QLineEdit::returnPressed, dialog, navigate);
                    }
                });
            makeWebPage(spotifyPage, spotifyLayout, QUrl("https://open.spotify.com/"));
            spotifyPage->setProperty("webLoaded", true);

            auto localPage = new QWidget(tabs);
            auto localLayout = new QVBoxLayout(localPage);
            localLayout->setContentsMargins(8, 8, 8, 8);
            auto tracks = new QListWidget(localPage);
            localLayout->addWidget(tracks, 1);
            auto controls = new QHBoxLayout();
            auto addTracks = new QPushButton(tr("Add files"), localPage);
            auto previous = new QPushButton(tr("Previous"), localPage);
            auto playPause = new QPushButton(tr("Play"), localPage);
            auto next = new QPushButton(tr("Next"), localPage);
            controls->addWidget(addTracks);
            controls->addWidget(previous);
            controls->addWidget(playPause);
            controls->addWidget(next);
            localLayout->addLayout(controls);
            auto volume = new QSlider(Qt::Horizontal, localPage);
            volume->setRange(0, 100);
            volume->setValue(70);
            localLayout->addWidget(volume);
            auto player = new QMediaPlayer(localPage);
            auto audio = new QAudioOutput(localPage);
            player->setAudioOutput(audio);
            audio->setVolume(0.70f);
            auto playTrack = [tracks, player, playPause](int row) {
                if (row < 0 || row >= tracks->count()) return;
                tracks->setCurrentRow(row);
                player->setSource(QUrl::fromLocalFile(tracks->item(row)->data(Qt::UserRole).toString()));
                player->play();
                playPause->setText(QObject::tr("Pause"));
            };
            connect(addTracks, &QPushButton::clicked, localPage, [tracks, playTrack, localPage] {
                const auto files = QFileDialog::getOpenFileNames(localPage, QObject::tr("Add music files"), QDir::homePath(),
                    QObject::tr("Audio files (*.mp3 *.ogg *.wav *.flac *.m4a *.opus);;All files (*)"));
                for (const auto& file : files) {
                    auto item = new QListWidgetItem(QFileInfo(file).fileName(), tracks);
                    item->setData(Qt::UserRole, file);
                }
                if (tracks->count() == files.size() && !files.isEmpty()) playTrack(0);
            });
            connect(playPause, &QPushButton::clicked, localPage, [player, playPause, tracks, playTrack] {
                if (player->playbackState() == QMediaPlayer::PlayingState) {
                    player->pause();
                    playPause->setText(QObject::tr("Play"));
                } else if (player->playbackState() == QMediaPlayer::PausedState) {
                    player->play();
                    playPause->setText(QObject::tr("Pause"));
                } else if (tracks->count() > 0) {
                    playTrack(qMax(0, tracks->currentRow()));
                }
            });
            connect(previous, &QPushButton::clicked, localPage, [tracks, playTrack] {
                if (tracks->count() > 0) playTrack((tracks->currentRow() - 1 + tracks->count()) % tracks->count());
            });
            connect(next, &QPushButton::clicked, localPage, [tracks, playTrack] {
                if (tracks->count() > 0) playTrack((tracks->currentRow() + 1) % tracks->count());
            });
            connect(tracks, &QListWidget::itemDoubleClicked, localPage, [tracks, playTrack](QListWidgetItem* item) {
                playTrack(tracks->row(item));
            });
            connect(player, &QMediaPlayer::mediaStatusChanged, localPage, [tracks, playTrack](QMediaPlayer::MediaStatus status) {
                if (status == QMediaPlayer::EndOfMedia && tracks->count() > 0)
                    playTrack((tracks->currentRow() + 1) % tracks->count());
            });
            connect(volume, &QSlider::valueChanged, localPage, [audio](int value) { audio->setVolume(value / 100.0); });
            tabs->addTab(localPage, tr("Local files"));
            layout->addWidget(tabs, 1);
            auto note = new QLabel(tr("Embedded browsing · lightweight request filter blocks common ad and tracking hosts; YouTube may still serve ads or change its delivery."), dialog);
            note->setStyleSheet("color:rgba(235,225,230,170);font-size:10px;");
            layout->addWidget(note);
            dialog->show();
        });
    }

    // Add the news label to the news toolbar.
    {
        m_newsChecker.reset(new NewsChecker(APPLICATION->network(), BuildConfig.NEWS_RSS_URL));
        newsLabel = new QToolButton();
        newsLabel->setIcon(QIcon::fromTheme("news"));
        newsLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        newsLabel->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        newsLabel->setFocusPolicy(Qt::NoFocus);
        ui->newsToolBar->insertWidget(ui->actionMoreNews, newsLabel);

        connect(newsLabel, &QAbstractButton::clicked, this, &MainWindow::newsButtonClicked);
        connect(m_newsChecker.get(), &NewsChecker::newsLoaded, this, &MainWindow::updateNewsLabel);
        updateNewsLabel();
    }

    // Create the instance list widget
    {
        view = new InstanceView(ui->centralWidget);

        view->setSelectionMode(QAbstractItemView::SingleSelection);
        view->setMouseTracking(true);
        view->viewport()->setMouseTracking(true);
        view->setAttribute(Qt::WA_Hover, true);
        // FIXME: leaks ListViewDelegate
        auto delegate = new ListViewDelegate(this);
        delegate->setView(view);
        view->setItemDelegate(delegate);
        view->setFrameShape(QFrame::NoFrame);
        view->setStyleSheet(QStringLiteral("background: transparent; border: 0;"));
        // do not show ugly blue border on the mac
        view->setAttribute(Qt::WA_MacShowFocusRect, false);
        connect(delegate, &ListViewDelegate::textChanged, this, [this](QString before, QString after) {
            if (auto newRoot = askToUpdateInstanceDirName(m_selectedInstance, before, after, this); !newRoot.isEmpty()) {
                auto oldID = m_selectedInstance->id();
                auto newID = QFileInfo(newRoot).fileName();
                QString origGroup(APPLICATION->instances()->getInstanceGroup(oldID));
                bool syncGroup = origGroup != GroupId() && oldID != newID;
                if (syncGroup)
                    APPLICATION->instances()->setInstanceGroup(oldID, GroupId());

                refreshInstances();
                setSelectedInstanceById(newID);

                if (syncGroup)
                    APPLICATION->instances()->setInstanceGroup(newID, origGroup);
            }
        });

        view->installEventFilter(this);
        view->setContextMenuPolicy(Qt::CustomContextMenu);
        connect(view, &QWidget::customContextMenuRequested, this, &MainWindow::showInstanceContextMenu);
        connect(view, &InstanceView::droppedURLs, this, &MainWindow::processURLs, Qt::QueuedConnection);

        proxymodel = new InstanceProxyModel(this);
        proxymodel->setSourceModel(APPLICATION->instances());
        proxymodel->sort(0);
        connect(proxymodel, &InstanceProxyModel::dataChanged, this, &MainWindow::instanceDataChanged);

        view->setModel(proxymodel);
        view->setSourceOfGroupCollapseStatus(
            [](const QString& groupName) -> bool { return APPLICATION->instances()->isGroupCollapsed(groupName); });
        connect(view, &InstanceView::groupStateChanged, APPLICATION->instances(), &InstanceList::on_GroupStateChanged);
        // Volcano glass workspace based on the supplied reference.
        ui->menuBar->hide();
        ui->mainToolBar->hide();
        ui->newsToolBar->hide();
        ui->instanceToolBar->hide();

        // Remove leftover Designer placeholders/spacers before installing the custom workspace.
        // They otherwise reserve geometry and appear as empty dock regions.
        while (QLayoutItem* item = ui->horizontalLayout->takeAt(0)) {
            if (QWidget* widget = item->widget()) {
                widget->hide();
                widget->setParent(ui->centralWidget);
            }
            delete item;
        }

        auto* shell = new QFrame(ui->centralWidget);
        shell->setObjectName(QStringLiteral("volcanoGlassShell"));
        shell->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        // iOS 27-inspired Liquid Glass: diffused tinted surfaces, darker glass
        // edges and restrained specular highlights. Qt stylesheets cannot do
        // true live refraction, so keep the material lightweight and readable.
        // Frosted crimson glass: keep the material translucent so the wallpaper and
        // layered light behind it remain visible instead of painting opaque gradients.
        ui->centralWidget->setAttribute(Qt::WA_TranslucentBackground, true);
        ui->centralWidget->setAutoFillBackground(false);
        ui->centralWidget->setStyleSheet(QStringLiteral(
            "QWidget#centralWidget { background: transparent; border: none; }"));
        shell->setAttribute(Qt::WA_TranslucentBackground, true);
        // Avoid a graphics effect on the shell: Qt renders the entire child tree to an offscreen
        // surface for effects, which can clip/shift layouts on some platform styles.
        shell->setStyleSheet(QStringLiteral(R"(
            QFrame#volcanoGlassShell {
                color: #fff9fa;
                /* Let the papercut artwork remain visible through the main glass pane. */
                background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                    stop:0 rgba(12, 8, 14, 112),
                    stop:0.06 rgba(18, 8, 16, 118),
                    stop:0.24 rgba(24, 7, 15, 126),
                    stop:0.48 rgba(72, 5, 22, 132),
                    stop:0.78 rgba(18, 4, 10, 150),
                    stop:1 rgba(6, 3, 8, 166));
                border: 1px solid rgba(255, 220, 225, 72);
                border-top: 1px solid rgba(255, 235, 238, 118);
                border-left: 1px solid rgba(255, 220, 225, 82);
                border-right: 1px solid rgba(255, 255, 255, 30);
                border-radius: 28px;
            }
            QFrame#volcanoGlassSidebar {
                background: qlineargradient(x1:0, y1:0, x2:0.9, y2:1,
                    stop:0 rgba(15, 9, 16, 174),
                    stop:0.12 rgba(24, 8, 17, 184),
                    stop:0.38 rgba(32, 7, 17, 174),
                    stop:0.72 rgba(92, 8, 28, 158),
                    stop:1 rgba(9, 4, 10, 190));
                border: 1px solid rgba(255, 215, 222, 65);
                border-top: 1px solid rgba(255, 230, 235, 112);
                border-left: 1px solid rgba(255, 225, 230, 78);
                border-right: 1px solid rgba(255, 190, 200, 34);
                border-radius: 24px;
            }
            QLabel#volcanoGlassBrand {
                color: #fffafa; font-size: 18px; font-weight: 900;
                letter-spacing: 1.8px; background: transparent; border: none;
            }
            QLabel#volcanoGlassBrandLogo {
                background: qradialgradient(cx:0.35, cy:0.25, radius:0.9,
                    stop:0 rgba(255, 255, 255, 105), stop:0.35 rgba(235, 55, 75, 125),
                    stop:1 rgba(115, 10, 30, 115));
                border: 1px solid rgba(255, 255, 255, 115);
                border-radius: 11px;
            }
            QLabel#volcanoGlassCaption, QLabel#volcanoGlassEyebrow,
            QLabel#volcanoGlassSection, QLabel#volcanoGlassHint {
                color: rgba(255, 224, 224, 205); background: transparent; border: none;
            }
            QLabel#volcanoGlassCaption { font-size: 9px; font-weight: 700; letter-spacing: 1.5px; }
            QLabel#volcanoGlassTitle {
                color: #fff8f7; font-size: 27px; font-weight: 800;
                background: transparent; border: none;
            }
            QLabel#volcanoGlassSectionTitle {
                color: #fff4f2; font-size: 13px; font-weight: 800;
                letter-spacing: 1.4px; background: transparent; border: none;
            }
            QFrame#volcanoGlassDivider {
                background: rgba(255, 235, 235, 92); max-height: 1px; border: none;
            }
            QToolButton#volcanoGlassNavItem, QToolButton#volcanoGlassNavActive {
                color: rgba(255, 250, 250, 245); text-align: left;
                padding: 10px 13px;
                border: 1px solid rgba(255, 255, 255, 36);
                border-top: 1px solid rgba(255, 255, 255, 82);
                border-radius: 15px;
                background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                    stop:0 rgba(255, 255, 255, 12),
                    stop:0.35 rgba(255, 255, 255, 4),
                    stop:1 rgba(80, 5, 22, 82));
            }
            QToolButton#volcanoGlassNavItem:hover {
                color: white;
                /* Deep crimson liquid glass with a soft water-drop highlight. */
                background: qradialgradient(cx:0.24, cy:0.12, radius:1.15,
                    stop:0 rgba(255, 255, 255, 38),
                    stop:0.16 rgba(255, 255, 255, 12),
                    stop:0.42 rgba(125, 8, 24, 112),
                    stop:1 rgba(55, 3, 13, 92));
                border: 1px solid rgba(255, 255, 255, 68);
                border-top: 1px solid rgba(255, 255, 255, 142);
            }
            QToolButton#volcanoGlassNavActive {
                color: white;
                background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                    stop:0 rgba(255, 255, 255, 34), stop:0.12 rgba(135, 12, 32, 142),
                    stop:1 rgba(55, 4, 16, 190));
                border: 1px solid rgba(255, 255, 255, 145);
                border-top: 1px solid rgba(255, 255, 255, 220);
            }
            QToolButton#volcanoGlassFeature {
                color: #fffafa; text-align: left; padding: 11px 14px;
                background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                    stop:0 rgba(255, 255, 255, 48),
                    stop:0.12 rgba(255, 255, 255, 20),
                    stop:0.42 rgba(190, 24, 45, 28),
                    stop:0.78 rgba(80, 8, 24, 24),
                    stop:1 rgba(255, 255, 255, 10));
                border: 1px solid rgba(255, 255, 255, 78);
                border-top: 1px solid rgba(255, 255, 255, 160);
                border-radius: 18px;
            }
            QToolButton#volcanoGlassFeature:hover {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                    stop:0 rgba(255, 255, 255, 68), stop:0.36 rgba(220, 35, 55, 78),
                    stop:1 rgba(120, 12, 30, 58));
                border: 1px solid rgba(255, 255, 255, 112);
                border-top: 1px solid rgba(255, 255, 255, 175);
            }
            QToolButton#volcanoGlassFeature:pressed,
            QToolButton#volcanoGlassNavItem:pressed {
                background: rgba(255, 255, 255, 58);
                border: 1px solid rgba(255, 255, 255, 220);
            }
            QToolButton#volcanoGlassNavActive:hover {
                background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                    stop:0 rgba(255, 255, 255, 105), stop:1 rgba(205, 30, 52, 100));
            }
            QPushButton#volcanoGlassPrimary {
                color: #fffafa; font-weight: 800; padding: 9px 17px;
                background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                    stop:0 rgba(255, 255, 255, 42),
                    stop:0.10 rgba(255, 255, 255, 12),
                    stop:0.38 rgba(145, 12, 34, 142),
                    stop:1 rgba(38, 3, 14, 205));
                border: 1px solid rgba(255, 255, 255, 105);
                border-top: 1px solid rgba(255, 255, 255, 220);
                border-radius: 16px;
            }
            QPushButton#volcanoGlassPrimary:hover {
                background: qradialgradient(cx:0.22, cy:0.12, radius:1.2,
                    stop:0 rgba(255, 255, 255, 92),
                    stop:0.2 rgba(255, 255, 255, 34),
                    stop:0.5 rgba(150, 10, 28, 132),
                    stop:1 rgba(58, 3, 14, 112));
                border: 1px solid rgba(255, 255, 255, 88);
                border-top: 1px solid rgba(255, 255, 255, 175);
            }
            QPushButton#volcanoGlassPrimary:pressed {
                background: rgba(95, 5, 20, 145);
                border: 1px solid rgba(255, 255, 255, 115);
            }
            QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox {
                color: #fff8fa;
                background: rgba(255, 255, 255, 18);
                border: 1px solid rgba(255, 255, 255, 66);
                border-top: 1px solid rgba(255, 255, 255, 130);
                border-radius: 11px;
                padding: 7px 10px;
                selection-background-color: rgba(235, 55, 78, 150);
            }
            QLineEdit:focus, QComboBox:focus, QSpinBox:focus, QDoubleSpinBox:focus {
                background: rgba(255, 255, 255, 30);
                border: 1px solid rgba(255, 255, 255, 175);
            }
            QScrollBar:vertical { width: 7px; margin: 4px 2px; background: transparent; }
            QScrollBar::handle:vertical {
                min-height: 28px; background: rgba(255, 235, 235, 135); border-radius: 3px;
            }
            QScrollBar::handle:vertical:hover { background: rgba(255, 255, 255, 205); }
            QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical,
            QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {
                background: transparent; border: none; height: 0px;
            }
        )"));
        auto* shellLayout = new QVBoxLayout(shell);
        shellLayout->setContentsMargins(0, 0, 0, 0);
        shellLayout->setSpacing(0);
        auto* contentRow = new QHBoxLayout();
        contentRow->setContentsMargins(0, 0, 0, 0);
        contentRow->setSpacing(0);
        shellLayout->addLayout(contentRow, 1);

        auto* sidebar = new QFrame(shell);
        sidebar->setObjectName(QStringLiteral("volcanoGlassSidebar"));
        sidebar->setFixedWidth(196);
        auto* sideLayout = new QVBoxLayout(sidebar);
        // Extra top inset prevents the brand/nav area from colliding with
        // window chrome or the first content row on compact desktop layouts.
        sideLayout->setContentsMargins(18, 24, 14, 18);
        sideLayout->setSpacing(8);
        auto* brandRow = new QHBoxLayout();
        brandRow->setContentsMargins(0, 0, 0, 0);
        brandRow->setSpacing(9);
        auto* brandLogo = new QLabel(sidebar);
        brandLogo->setObjectName(QStringLiteral("volcanoGlassBrandLogo"));
        brandLogo->setFixedSize(36, 36);
        brandLogo->setAlignment(Qt::AlignCenter);
        brandLogo->setPixmap(APPLICATION->logo().pixmap(QSize(36, 36)));
        auto* brand = new QLabel(QStringLiteral("VOLCANO"), sidebar);
        brand->setObjectName(QStringLiteral("volcanoGlassBrand"));
        brandRow->addWidget(brandLogo, 0, Qt::AlignVCenter);
        brandRow->addWidget(brand, 0, Qt::AlignVCenter);
        brandRow->addStretch(1);
        auto* brandCaption = new QLabel(tr("A MINECRAFT LAUNCHER, FOCUSED ON PERFORMANCE AND UTILITY"), sidebar);
        brandCaption->setObjectName(QStringLiteral("volcanoGlassCaption"));
        brandCaption->setWordWrap(true);
        brandCaption->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
        sideLayout->addLayout(brandRow);
        sideLayout->addWidget(brandCaption);
        sideLayout->addSpacing(22);

        auto addNav = [sidebar, sideLayout](const QString& title, const QString& icon, QAction* action,
                                            const QString& objectName = QString()) {
            auto* button = new QToolButton(sidebar);
            button->setText(title);
            button->setIcon(QIcon::fromTheme(icon));
            button->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
            button->setCursor(Qt::PointingHandCursor);
            button->setFixedHeight(40);
            button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            button->setObjectName(objectName.isEmpty() ? QStringLiteral("volcanoGlassNavItem") : objectName);
            // Use a local stylesheet for a guaranteed, immediately visible hover state.
            // Qt stylesheets do not support CSS transitions, so the visual feedback is
            // paired with the event-driven icon animation and elastic graphics effect.
            button->setStyleSheet(QStringLiteral(
                "QToolButton {"
                " color: rgba(255, 229, 236, 220);"
                " background: rgba(255, 255, 255, 5);"
                " border: 1px solid rgba(255, 255, 255, 0);"
                " border-left: 3px solid transparent;"
                " border-radius: 11px;"
                " text-align: left;"
                " padding: 0 12px;"
                " spacing: 11px;"
                " font-size: 13px;"
                " font-weight: 550;"
                "}"
                "QToolButton:hover {"
                " color: #ffffff;"
                " background: rgba(205, 49, 87, 105);"
                " border: 1px solid rgba(255, 137, 164, 145);"
                " border-left: 3px solid #ff587d;"
                "}"
                "QToolButton:pressed {"
                " background: rgba(225, 55, 94, 175);"
                " border: 1px solid rgba(255, 164, 184, 190);"
                " border-left: 3px solid #ff7895;"
                "}"
                "QToolButton:disabled {"
                " color: #ffffff;"
                " background: rgba(190, 42, 78, 115);"
                " border: 1px solid rgba(255, 112, 139, 85);"
                " border-left: 3px solid #ff587d;"
                "}"
            ));
            button->setIconSize(QSize(18, 18));
            new VolcanoHoverAnimator(button);
            new VolcanoWobbleEffect(button);
            if (action) {
                button->setDefaultAction(action);
                if (action->menu()) button->setPopupMode(QToolButton::InstantPopup);
            }
            sideLayout->addWidget(button);
            return button;
        };
        addNav(tr("Home"), "go-home", nullptr, QStringLiteral("volcanoGlassNavActive"))->setEnabled(false);
        auto* instancesNav = addNav(tr("My instances"), "applications-games", nullptr);
        QObject::connect(instancesNav, &QToolButton::clicked, view, [this] { view->setFocus(); });
        sideLayout->addSpacing(12);
        auto* sideDivider = new QFrame(sidebar);
        sideDivider->setFrameShape(QFrame::HLine);
        sideDivider->setObjectName(QStringLiteral("volcanoGlassDivider"));
        sideLayout->addWidget(sideDivider);
        auto* collectionLabel = new QLabel(tr("YOUR SPACE"), sidebar);
        collectionLabel->setObjectName(QStringLiteral("volcanoGlassSection"));
        sideLayout->addWidget(collectionLabel);

        auto* skinActionRef = findChild<QAction*>(QStringLiteral("volcanoSkinAction"));
        auto* musicActionRef = findChild<QAction*>(QStringLiteral("volcanoMusicAction"));
        auto* wallpaperActionRef = findChild<QAction*>(QStringLiteral("volcanoWallpaperAction"));
        addNav(tr("Skin Studio"), "user-identity", skinActionRef);
        addNav(tr("Music & video"), "audio-headphones", musicActionRef);
        addNav(tr("Wallpapers"), "preferences-desktop-wallpaper", wallpaperActionRef);
        addNav(tr("Add instance"), "list-add", ui->actionAddInstance);
        addNav(tr("Accounts"), "user-accounts", ui->actionAccountsButton);
        addNav(tr("Settings"), "preferences-system", ui->actionSettings);
        addNav(tr("Folders"), "folder", ui->actionFoldersButton);
        addNav(tr("Help"), "help-about", ui->actionHelpButton);
        contentRow->addWidget(sidebar);

        auto* center = new QWidget(shell);
        center->setObjectName(QStringLiteral("volcanoGlassCenter"));
        // Keep the large content area itself clear: only the sidebar and
        // individual controls should read as glass, not one oversized grey card.
        center->setAttribute(Qt::WA_TranslucentBackground, true);
        center->setAutoFillBackground(false);
        center->setStyleSheet(QStringLiteral("background: transparent; border: none;"));
        auto* centerLayout = new QVBoxLayout(center);
        centerLayout->setContentsMargins(24, 22, 22, 18);
        centerLayout->setSpacing(12);
        auto* centerHeader = new QHBoxLayout();
        auto* headingBox = new QVBoxLayout();
        headingBox->setSpacing(3);
        auto* eyebrow = new QLabel(tr("CURATED FOR YOUR SETUP"), center);
        eyebrow->setObjectName(QStringLiteral("volcanoGlassEyebrow"));
        auto* heading = new QLabel(tr("Special for you"), center);
        heading->setObjectName(QStringLiteral("volcanoGlassTitle"));
        auto* subtitle = new QLabel(tr("Your worlds, modpacks and tools in one place"), center);
        subtitle->setObjectName(QStringLiteral("volcanoGlassSubtitle"));
        subtitle->setWordWrap(true);
        subtitle->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
        headingBox->addWidget(eyebrow);
        headingBox->addWidget(heading);
        headingBox->addWidget(subtitle);
        centerHeader->addLayout(headingBox, 1);
        centerHeader->addStretch(1);

        // The legacy toolbar is intentionally hidden by the Volcano shell, so
        // keep the primary Play action in the visible home header instead.
        auto* topPlayButton = new QToolButton(center);
        topPlayButton->setObjectName(QStringLiteral("volcanoHeaderPlayButton"));
        topPlayButton->setDefaultAction(ui->actionLaunchInstance);
        topPlayButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        topPlayButton->setPopupMode(QToolButton::MenuButtonPopup);
        topPlayButton->setIconSize(QSize(21, 21));
        topPlayButton->setMinimumHeight(42);
        topPlayButton->setMinimumWidth(112);
        topPlayButton->setCursor(Qt::PointingHandCursor);
        const QString headerActionStyle = QStringLiteral(R"(
            QToolButton#volcanoHeaderPlayButton, QPushButton#volcanoGlassPrimary {
                color: #fffafa;
                font-size: 13px;
                font-weight: 800;
                padding: 9px 16px;
                background: rgba(105, 15, 34, 155);
                border: 1px solid rgba(255, 205, 215, 95);
                border-top: 1px solid rgba(255, 235, 240, 145);
                border-radius: 14px;
            }
            QToolButton#volcanoHeaderPlayButton:hover, QPushButton#volcanoGlassPrimary:hover {
                background: rgba(165, 25, 52, 190);
                border: 1px solid rgba(255, 225, 232, 155);
                border-top: 1px solid rgba(255, 245, 248, 210);
            }
            QToolButton#volcanoHeaderPlayButton:pressed, QPushButton#volcanoGlassPrimary:pressed {
                background: rgba(75, 5, 22, 210);
                border: 1px solid rgba(255, 210, 220, 125);
            }
            QToolButton#volcanoHeaderPlayButton:disabled {
                color: rgba(255,235,239,110);
                background: rgba(90,35,49,115);
                border-color: rgba(255,190,205,45);
            }
            QToolButton#volcanoHeaderPlayButton::menu-button {
                width: 19px;
                border-left: 1px solid rgba(255,220,228,85);
            }
        )");
        topPlayButton->setStyleSheet(headerActionStyle);
        centerHeader->addWidget(topPlayButton);

        auto* addInstanceButton = new QPushButton(QIcon::fromTheme("list-add"), tr("New instance"), center);
        addInstanceButton->setObjectName(QStringLiteral("volcanoHeaderNewInstanceButton"));
        addInstanceButton->setMinimumHeight(42);
        addInstanceButton->setMinimumWidth(142);
        addInstanceButton->setCursor(Qt::PointingHandCursor);
        addInstanceButton->setStyleSheet(QStringLiteral(R"(
            QPushButton#volcanoHeaderNewInstanceButton {
                color: #fffafa;
                font-size: 13px;
                font-weight: 800;
                padding: 9px 16px;
                background: rgba(105, 15, 34, 155);
                border: 1px solid rgba(255, 205, 215, 95);
                border-top: 1px solid rgba(255, 235, 240, 145);
                border-radius: 18px;
            }
            QPushButton#volcanoHeaderNewInstanceButton:hover {
                background: rgba(165, 25, 52, 190);
                border: 1px solid rgba(255, 225, 232, 155);
                border-top: 1px solid rgba(255, 245, 248, 210);
            }
            QPushButton#volcanoHeaderNewInstanceButton:pressed {
                background: rgba(75, 5, 22, 210);
                border: 1px solid rgba(255, 210, 220, 125);
            }
        )"));
        connect(addInstanceButton, &QPushButton::clicked, ui->actionAddInstance, &QAction::trigger);
        centerHeader->addWidget(addInstanceButton);
        centerLayout->addLayout(centerHeader);

        auto* libraryHeader = new QHBoxLayout();
        auto* libraryTitle = new QLabel(tr("YOUR LIBRARY"), center);
        libraryTitle->setObjectName(QStringLiteral("volcanoGlassSectionTitle"));
        auto* libraryHint = new QLabel(tr("Choose an instance to view its controls"), center);
        libraryHint->setObjectName(QStringLiteral("volcanoGlassHint"));
        libraryHint->setWordWrap(true);
        libraryHint->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
        libraryHeader->addWidget(libraryTitle);
        libraryHeader->addStretch(1);
        libraryHeader->addWidget(libraryHint);
        centerLayout->addLayout(libraryHeader);
        view->setObjectName(QStringLiteral("volcanoGlassInstanceView"));
        // The native item view used to inherit an opaque grey platform palette.
        // Make its frame a single rounded glass card and keep the scrolling surface clear.
        view->setStyleSheet(QStringLiteral(R"(
            QAbstractScrollArea#volcanoGlassInstanceView {
                /* Match the sidebar dock's lighter crimson glass instead of a near-black slab. */
                background: qlineargradient(x1:0, y1:0, x2:0.9, y2:1,
                    stop:0 rgba(15, 9, 16, 174),
                    stop:0.12 rgba(24, 8, 17, 184),
                    stop:0.38 rgba(32, 7, 17, 174),
                    stop:0.72 rgba(92, 8, 28, 158),
                    stop:1 rgba(9, 4, 10, 190));
                border: 1px solid rgba(255, 215, 222, 65);
                border-top: 1px solid rgba(255, 230, 235, 112);
                border-radius: 21px;
            }
        )"));
        view->viewport()->setAttribute(Qt::WA_TranslucentBackground, true);
        view->viewport()->setAutoFillBackground(false);
        view->viewport()->setStyleSheet(QStringLiteral("background: transparent; border: none;"));
        view->setMinimumWidth(0);
        view->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        QScroller::grabGesture(view->viewport(), QScroller::TouchGesture);
        QScroller::grabGesture(view->viewport(), QScroller::LeftMouseButtonGesture);
        auto* instanceScroller = QScroller::scroller(view->viewport());
        QScrollerProperties scrollProperties = instanceScroller->scrollerProperties();
        scrollProperties.setScrollMetric(QScrollerProperties::ScrollingCurve, QEasingCurve(QEasingCurve::OutCubic));
        scrollProperties.setScrollMetric(QScrollerProperties::DecelerationFactor, 0.12);
        scrollProperties.setScrollMetric(QScrollerProperties::MaximumVelocity, 0.55);
        scrollProperties.setScrollMetric(QScrollerProperties::DragStartDistance, 0.008);
        scrollProperties.setScrollMetric(QScrollerProperties::OvershootDragResistanceFactor, 0.25);
        scrollProperties.setScrollMetric(QScrollerProperties::OvershootScrollDistanceFactor, 0.12);
        instanceScroller->setScrollerProperties(scrollProperties);
        centerLayout->addWidget(view, 1);
        contentRow->addWidget(center, 1);

        // Lightweight snowfall adds ambience without changing layout geometry
        // or intercepting clicks on launcher controls.
        auto* snowfall = new VolcanoSnowOverlay(shell);
        snowfall->raise();

        // Right-side quick actions dock removed; instance actions remain available
        // through the selected instance context menu and keyboard shortcuts.
        // Bottom-right glass player/action dock removed for a cleaner layout.

        ui->horizontalLayout->setContentsMargins(16, 16, 16, 14);
        ui->horizontalLayout->setSpacing(0);
        ui->horizontalLayout->addWidget(shell, 1);
        // Restore the selected wallpaper after the crimson workspace stylesheet is installed.
        // The previous startup order replaced the saved image with the default gradient.
        const QString restoredWallpaper = APPLICATION->settings()->get("VolcanoWallpaper").toString();
        setVolcanoWallpaper(restoredWallpaper);

        const QString wallpaperDirectory =
            QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/wallpapers";
        const QString defaultWallpaper = wallpaperDirectory + "/volcano-default-red-papercut.jpg";
        const QFileInfo previousWallpaperInfo(restoredWallpaper);
        const bool isOldVolcanoGalleryWallpaper =
            previousWallpaperInfo.absolutePath() == QFileInfo(wallpaperDirectory).absoluteFilePath() &&
            previousWallpaperInfo.fileName().startsWith("volcano-") &&
            previousWallpaperInfo.fileName() != QStringLiteral("volcano-default-red-papercut.jpg");

        // First-run/migration default: replace the old built-in gallery wallpaper,
        // but preserve images the user imported from elsewhere.
        if (restoredWallpaper.isEmpty() || isOldVolcanoGalleryWallpaper) {
            if (QFileInfo::exists(defaultWallpaper)) {
                APPLICATION->settings()->set("VolcanoWallpaper", defaultWallpaper);
                setVolcanoWallpaper(defaultWallpaper);
            } else {
                auto* wallpaperNetwork = new QNetworkAccessManager(this);
                const QUrl defaultUrl(QStringLiteral(
                    "https://images.screenpaper.studio/dl/red-abstract-paper-cut-waves-wallpaper-desktop-4k.jpg"));
                auto* reply = wallpaperNetwork->get(QNetworkRequest(defaultUrl));
                connect(reply, &QNetworkReply::finished, this, [this, reply, wallpaperDirectory, defaultWallpaper,
                                                                 setVolcanoWallpaper] {
                    const QByteArray bytes = reply->readAll();
                    reply->deleteLater();
                    QPixmap image;
                    if (reply->error() != QNetworkReply::NoError || !image.loadFromData(bytes) ||
                        !QDir().mkpath(wallpaperDirectory))
                        return;
                    QFile output(defaultWallpaper);
                    if (!output.open(QIODevice::WriteOnly) || output.write(bytes) != bytes.size())
                        return;
                    output.close();
                    APPLICATION->settings()->set("VolcanoWallpaper", defaultWallpaper);
                    setVolcanoWallpaper(defaultWallpaper);
                });
            }
        }
        ui->statusBar->setMinimumHeight(22);
    }
    // The cat background
    {
        // set the cat action priority here so you can still see the action in qt designer
        ui->actionCAT->setPriority(QAction::LowPriority);
        // Start with the minimal Volcano crimson wallpaper; cat packs remain optional.
        const bool cat_enable = false;
        APPLICATION->settings()->set("TheCat", false);
        ui->actionCAT->setChecked(cat_enable);
        connect(ui->actionCAT, &QAction::toggled, this, &MainWindow::onCatToggled);
        connect(APPLICATION, &Application::currentCatChanged, this, &MainWindow::onCatChanged);
        setCatBackground(cat_enable);
    }

    // Togglable status bar
    {
        bool statusBarVisible = APPLICATION->settings()->get("StatusBarVisible").toBool();
        ui->actionToggleStatusBar->setChecked(statusBarVisible);
        connect(ui->actionToggleStatusBar, &QAction::toggled, this, &MainWindow::setStatusBarVisibility);
        setStatusBarVisibility(statusBarVisible);
    }

    // Lock toolbars
    {
        bool toolbarsLocked = APPLICATION->settings()->get("ToolbarsLocked").toBool();
        ui->actionLockToolbars->setChecked(toolbarsLocked);
        connect(ui->actionLockToolbars, &QAction::toggled, this, &MainWindow::lockToolbars);
        lockToolbars(toolbarsLocked);
    }
    // start instance when double-clicked
    connect(view, &InstanceView::activated, this, &MainWindow::instanceActivated);

    // track the selection -- update the instance toolbar
    connect(view->selectionModel(), &QItemSelectionModel::currentChanged, this, &MainWindow::instanceChanged);
    // Avoid applying a QGraphicsEffect to the virtualized instance view:
    // some Qt platform styles crash while rendering its viewport. Individual
    // toolbar buttons keep their hover wobble effect.
    
    // track icon changes and update the toolbar!
    connect(APPLICATION->icons(), &IconList::iconUpdated, this, &MainWindow::iconUpdated);

    // model reset -> selection is invalid. All the instance pointers are wrong.
    connect(APPLICATION->instances(), &InstanceList::dataIsInvalid, this, &MainWindow::selectionBad);

    // handle newly added instances
    connect(APPLICATION->instances(), &InstanceList::instanceSelectRequest, this, &MainWindow::instanceSelectRequest);

    // When the global settings page closes, we want to know about it and update our state
    connect(APPLICATION, &Application::globalSettingsApplied, this, &MainWindow::globalSettingsClosed);

    m_statusLeft = new QLabel(tr("No instance selected"), this);
    m_statusCenter = new QLabel(tr("Total playtime: 0s"), this);
    statusBar()->addPermanentWidget(m_statusLeft, 1);
    statusBar()->addPermanentWidget(m_statusCenter, 0);

    // Add "manage accounts" button, right align
    QWidget* spacer = new QWidget();
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    ui->mainToolBar->insertWidget(ui->actionAccountsButton, spacer);

    // Use undocumented property... https://stackoverflow.com/questions/7121718/create-a-scrollbar-in-a-submenu-qt
    ui->accountsMenu->setAttribute(Qt::WA_TranslucentBackground, true);
    ui->accountsMenu->setStyleSheet("QMenu { menu-scrollable: 1; }");

    repopulateAccountsMenu();

    // Update the menu when the active account changes.
    // Shouldn't have to use lambdas here like this, but if I don't, the compiler throws a fit.
    // Template hell sucks...
    connect(APPLICATION->accounts(), &AccountList::defaultAccountChanged, [this] { defaultAccountChanged(); });
    connect(APPLICATION->accounts(), &AccountList::listChanged, [this] { defaultAccountChanged(); });

    // Show initial account
    defaultAccountChanged();

    // TODO: refresh accounts here?
    // auto accounts = APPLICATION->accounts();

    // load the news
    {
        m_newsChecker->reloadNews();
        updateNewsLabel();
    }

    if (APPLICATION->updaterEnabled()) {
        bool updatesAllowed = APPLICATION->updatesAreAllowed();
        updatesAllowedChanged(updatesAllowed);

        connect(ui->actionCheckUpdate, &QAction::triggered, this, &MainWindow::checkForUpdates);

        // set up the updater object.
        auto updater = APPLICATION->updater();

        if (updater) {
            connect(updater, &ExternalUpdater::canCheckForUpdatesChanged, this, &MainWindow::updatesAllowedChanged);
        }
    }

    connect(ui->actionUndoTrashInstance, &QAction::triggered, this, &MainWindow::undoTrashInstance);

    setSelectedInstanceById(APPLICATION->settings()->get("SelectedInstance").toString());

    // Volcano owns the entire window chrome. The old toolbars are kept alive
    // only because their QAction objects are reused by the custom glass UI.
    // Detach and suppress them after every legacy initialization step.
    removeToolBar(ui->mainToolBar);
    removeToolBar(ui->instanceToolBar);
    removeToolBar(ui->newsToolBar);
    ui->mainToolBar->setVisible(false);
    ui->instanceToolBar->setVisible(false);
    ui->newsToolBar->setVisible(false);
    ui->menuBar->setVisible(false);
    ui->statusBar->setVisible(false);

    // removing this looks stupid
    view->setFocus();

    retranslateUi();

    // Some platform styles restore toolbar visibility on the first layout pass.
    // Re-assert the Volcano-only layout once Qt has completed that pass.
    QTimer::singleShot(0, this, [this] {
        removeToolBar(ui->mainToolBar);
        removeToolBar(ui->instanceToolBar);
        removeToolBar(ui->newsToolBar);
        ui->mainToolBar->setVisible(false);
        ui->instanceToolBar->setVisible(false);
        ui->newsToolBar->setVisible(false);
        ui->menuBar->setVisible(false);
        ui->statusBar->setVisible(false);
    });

    // Soft first-launch entrance: fade the top-level window without animating
    // child geometry, so the carefully-sized launcher layout never shifts.
    setWindowOpacity(0.0);
    QTimer::singleShot(0, this, [this] {
        auto* intro = new QPropertyAnimation(this, "windowOpacity", this);
        intro->setDuration(560);
        intro->setStartValue(0.0);
        intro->setEndValue(1.0);
        intro->setEasingCurve(QEasingCurve::OutCubic);
        connect(intro, &QPropertyAnimation::finished, intro, &QObject::deleteLater);
        intro->start();
    });
}

// macOS always has a native menu bar, so these fixes are not applicable
// Other systems may or may not have a native menu bar (most do not - it seems like only Ubuntu Unity does)
#ifndef Q_OS_MAC
void MainWindow::keyReleaseEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Alt && !APPLICATION->settings()->get("MenuBarInsteadOfToolBar").toBool())
        ui->menuBar->setVisible(!ui->menuBar->isVisible());
    else
        QMainWindow::keyReleaseEvent(event);
}
#endif

void MainWindow::retranslateUi()
{
    if (m_selectedInstance) {
        m_statusLeft->setText(m_selectedInstance->getStatusbarDescription());
    } else {
        m_statusLeft->setText(tr("No instance selected"));
    }

    ui->retranslateUi(this);

    MinecraftAccountPtr defaultAccount = APPLICATION->accounts()->defaultAccount();
    if (defaultAccount) {
        auto profileLabel = profileInUseFilter(defaultAccount->displayName(), defaultAccount->isInUse());
        ui->actionAccountsButton->setText(profileLabel);
    }

    changeIconButton->setToolTip(ui->actionChangeInstIcon->toolTip());
    renameButton->setToolTip(ui->actionRenameInstance->toolTip());

    // replace the %1 with the launcher display name in some actions
    if (helpMenuButton->toolTip().contains("%1"))
        helpMenuButton->setToolTip(helpMenuButton->toolTip().arg(BuildConfig.LAUNCHER_DISPLAYNAME));

    for (auto action : ui->helpMenu->actions()) {
        if (action->text().contains("%1"))
            action->setText(action->text().arg(BuildConfig.LAUNCHER_DISPLAYNAME));
        if (action->toolTip().contains("%1"))
            action->setToolTip(action->toolTip().arg(BuildConfig.LAUNCHER_DISPLAYNAME));
    }
}

MainWindow::~MainWindow() {}

QMenu* MainWindow::createPopupMenu()
{
    QMenu* filteredMenu = QMainWindow::createPopupMenu();
    filteredMenu->removeAction(ui->mainToolBar->toggleViewAction());

    filteredMenu->addAction(ui->actionToggleStatusBar);
    filteredMenu->addAction(ui->actionLockToolbars);

    return filteredMenu;
}
void MainWindow::setStatusBarVisibility(bool state)
{
    statusBar()->setVisible(state);
    APPLICATION->settings()->set("StatusBarVisible", state);
}
void MainWindow::lockToolbars(bool state)
{
    ui->mainToolBar->setMovable(!state);
    ui->instanceToolBar->setMovable(!state);
    ui->newsToolBar->setMovable(!state);
    APPLICATION->settings()->set("ToolbarsLocked", state);
}

void MainWindow::konamiTriggered()
{
    QString gradient =
        " stop:0 rgba(125, 0, 0, 255), stop:0.166 rgba(125, 125, 0, 255), stop:0.333 rgba(0, 125, 0, 255), stop:0.5 rgba(0, 125, 125, "
        "255), stop:0.666 rgba(0, 0, 125, 255), stop:0.833 rgba(125, 0, 125, 255), stop:1 rgba(125, 0, 0, 255));";
    QString stylesheet = "background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:0," + gradient;
    if (ui->mainToolBar->styleSheet() == stylesheet) {
        ui->mainToolBar->setStyleSheet("");
        ui->instanceToolBar->setStyleSheet("");
        ui->centralWidget->setStyleSheet("");
        ui->newsToolBar->setStyleSheet("");
        ui->statusBar->setStyleSheet("");
        qDebug() << "Super Secret Mode DEACTIVATED!";
    } else {
        ui->mainToolBar->setStyleSheet(stylesheet);
        ui->instanceToolBar->setStyleSheet("background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:0, y2:1," + gradient);
        ui->centralWidget->setStyleSheet("background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:1," + gradient);
        ui->newsToolBar->setStyleSheet(stylesheet);
        ui->statusBar->setStyleSheet(stylesheet);
        qDebug() << "Super Secret Mode ACTIVATED!";
    }
}

void MainWindow::showInstanceContextMenu(const QPoint& pos)
{
    QList<QAction*> actions;

    QAction* actionSep = new QAction("", this);
    actionSep->setSeparator(true);

    bool onInstance = view->indexAt(pos).isValid();
    if (onInstance) {
        // reuse the file menu actions
        actions = ui->fileMenu->actions();

        // remove the add instance action, launcher settings action and close action
        actions.removeFirst();
        actions.removeLast();
        actions.removeLast();

        actions.prepend(ui->actionChangeInstIcon);
        actions.prepend(ui->actionRenameInstance);

        // add header
        actions.prepend(actionSep);
        QAction* actionVoid = new QAction(m_selectedInstance->name(), this);
        actionVoid->setEnabled(false);
        actions.prepend(actionVoid);
    } else {
        auto group = view->groupNameAt(pos);

        QAction* actionVoid = new QAction(group.isNull() ? BuildConfig.LAUNCHER_DISPLAYNAME : group, this);
        actionVoid->setEnabled(false);

        QAction* actionCreateInstance = new QAction(tr("&Create instance"), this);
        actionCreateInstance->setToolTip(ui->actionAddInstance->toolTip());
        if (!group.isNull()) {
            QVariantMap instance_action_data;
            instance_action_data["group"] = group;
            actionCreateInstance->setData(instance_action_data);
        }

        connect(actionCreateInstance, &QAction::triggered, this, &MainWindow::on_actionAddInstance_triggered);

        actions.prepend(actionSep);
        actions.prepend(actionVoid);
        actions.append(actionCreateInstance);
        if (!group.isNull()) {
            QAction* actionDeleteGroup = new QAction(tr("&Delete group"), this);
            connect(actionDeleteGroup, &QAction::triggered, this, [this, group] { deleteGroup(group); });
            actions.append(actionDeleteGroup);

            QAction* actionRenameGroup = new QAction(tr("&Rename group"), this);
            connect(actionRenameGroup, &QAction::triggered, this, [this, group] { renameGroup(group); });
            actions.append(actionRenameGroup);
        }
    }
    QMenu myMenu(this);
    myMenu.setObjectName(QStringLiteral("volcanoContextMenu"));
    myMenu.setAttribute(Qt::WA_TranslucentBackground, true);
    myMenu.setStyleSheet(QStringLiteral(
        "QMenu#volcanoContextMenu {"
        " background-color: rgba(29, 14, 22, 248);"
        " border: 1px solid rgba(255, 112, 139, 105);"
        " border-radius: 14px;"
        " padding: 7px;"
        "}"
        "QMenu#volcanoContextMenu::item {"
        " color: #f7e9ed;"
        " background: transparent;"
        " padding: 8px 28px 8px 14px;"
        " margin: 2px 3px;"
        " border-radius: 8px;"
        "}"
        "QMenu#volcanoContextMenu::item:selected {"
        " color: #ffffff;"
        " background-color: rgba(190, 42, 78, 205);"
        "}"
        "QMenu#volcanoContextMenu::item:disabled {"
        " color: rgba(235, 205, 214, 145);"
        "}"
        "QMenu#volcanoContextMenu::separator {"
        " height: 1px;"
        " background: rgba(255, 130, 154, 75);"
        " margin: 5px 9px;"
        "}"
    ));
    myMenu.addActions(actions);
    /*
    if (onInstance)
        myMenu.setEnabled(m_selectedInstance->canLaunch());
    */
    myMenu.exec(view->mapToGlobal(pos));
}

void MainWindow::updateMainToolBar()
{
    ui->menuBar->setVisible(APPLICATION->settings()->get("MenuBarInsteadOfToolBar").toBool());
    ui->mainToolBar->setVisible(ui->menuBar->isNativeMenuBar() || !APPLICATION->settings()->get("MenuBarInsteadOfToolBar").toBool());
}

void MainWindow::updateLaunchButton()
{
    QMenu* launchMenu = ui->actionLaunchInstance->menu();
    if (launchMenu)
        launchMenu->clear();
    else
        launchMenu = new QMenu(this);
    if (m_selectedInstance)
        m_selectedInstance->populateLaunchMenu(launchMenu);
    ui->actionLaunchInstance->setMenu(launchMenu);
}

void MainWindow::updateThemeMenu()
{
    QMenu* themeMenu = ui->actionChangeTheme->menu();

    if (themeMenu) {
        themeMenu->clear();
    } else {
        themeMenu = new QMenu(this);
    }

    auto themes = APPLICATION->themeManager()->getValidApplicationThemes();

    QActionGroup* themesGroup = new QActionGroup(this);

    for (auto* theme : themes) {
        QAction* themeAction = themeMenu->addAction(theme->name());

        themeAction->setCheckable(true);
        if (APPLICATION->settings()->get("ApplicationTheme").toString() == theme->id()) {
            themeAction->setChecked(true);
        }
        themeAction->setActionGroup(themesGroup);

        connect(themeAction, &QAction::triggered, [theme]() {
            APPLICATION->themeManager()->setApplicationTheme(theme->id());
            APPLICATION->settings()->set("ApplicationTheme", theme->id());
        });
    }

    ui->actionChangeTheme->setMenu(themeMenu);
}

void MainWindow::repopulateAccountsMenu()
{
    ui->accountsMenu->clear();

    // NOTE: this is done so the accounts button text is not set to the accounts menu title
    QMenu* accountsButtonMenu = ui->actionAccountsButton->menu();
    if (accountsButtonMenu) {
        accountsButtonMenu->clear();
    } else {
        accountsButtonMenu = new QMenu(this);
        ui->actionAccountsButton->setMenu(accountsButtonMenu);
    }
    accountsButtonMenu->setObjectName(QStringLiteral("volcanoAccountsMenu"));
    accountsButtonMenu->setAttribute(Qt::WA_TranslucentBackground, true);

    auto accounts = APPLICATION->accounts();
    MinecraftAccountPtr defaultAccount = accounts->defaultAccount();

    QString active_profileId = "";
    if (defaultAccount) {
        // this can be called before accountMenuButton exists
        if (ui->actionAccountsButton) {
            auto profileLabel = profileInUseFilter(defaultAccount->displayName(), defaultAccount->isInUse());
            ui->actionAccountsButton->setText(profileLabel);
        }
    }

    QActionGroup* accountsGroup = new QActionGroup(this);

    if (accounts->count() <= 0) {
        ui->actionNoAccountsAdded->setEnabled(false);
        ui->accountsMenu->addAction(ui->actionNoAccountsAdded);
    } else {
        // TODO: Nicer way to iterate?
        for (int i = 0; i < accounts->count(); i++) {
            MinecraftAccountPtr account = accounts->at(i);
            auto profileLabel = profileInUseFilter(account->displayName(), account->isInUse());
            QAction* action = new QAction(profileLabel, this);
            action->setData(i);
            action->setCheckable(true);
            action->setActionGroup(accountsGroup);
            if (defaultAccount == account) {
                action->setChecked(true);
            }

            auto face = account->getFace();
            if (!face.isNull()) {
                action->setIcon(face);
            } else {
                action->setIcon(QIcon::fromTheme("noaccount"));
            }

            const int highestNumberKey = 9;
            if (i < highestNumberKey) {
                action->setShortcut(QKeySequence(tr("Ctrl+%1").arg(i + 1)));
            }

            ui->accountsMenu->addAction(action);
            connect(action, &QAction::triggered, this, &MainWindow::changeActiveAccount);
        }
    }

    ui->accountsMenu->addSeparator();

    ui->actionNoDefaultAccount->setData(-1);
    ui->actionNoDefaultAccount->setChecked(!defaultAccount);
    ui->actionNoDefaultAccount->setActionGroup(accountsGroup);

    ui->accountsMenu->addAction(ui->actionNoDefaultAccount);

    connect(ui->actionNoDefaultAccount, &QAction::triggered, this, &MainWindow::changeActiveAccount);

    ui->accountsMenu->addSeparator();
    ui->accountsMenu->addAction(ui->actionManageAccounts);

    accountsButtonMenu->addActions(ui->accountsMenu->actions());
}

void MainWindow::updatesAllowedChanged(bool allowed)
{
    if (!APPLICATION->updaterEnabled()) {
        return;
    }
    ui->actionCheckUpdate->setEnabled(allowed);
}

/*
 * Assumes the sender is a QAction
 */
void MainWindow::changeActiveAccount()
{
    QAction* sAction = (QAction*)sender();

    // Profile's associated Mojang username
    if (sAction->data().typeId() != QMetaType::Int)
        return;

    QVariant action_data = sAction->data();
    bool valid = false;
    int index = action_data.toInt(&valid);
    if (!valid) {
        index = -1;
    }
    auto accounts = APPLICATION->accounts();
    accounts->setDefaultAccount(index == -1 ? nullptr : accounts->at(index));
    defaultAccountChanged();
}

void MainWindow::defaultAccountChanged()
{
    repopulateAccountsMenu();

    MinecraftAccountPtr account = APPLICATION->accounts()->defaultAccount();

    // FIXME: this needs adjustment for MSA
    if (account && account->profileName() != "") {
        auto profileLabel = profileInUseFilter(account->displayName(), account->isInUse());
        ui->actionAccountsButton->setText(profileLabel);
        auto face = account->getFace();
        if (face.isNull()) {
            ui->actionAccountsButton->setIcon(QIcon::fromTheme("noaccount"));
        } else {
            ui->actionAccountsButton->setIcon(face);
        }
        return;
    }

    // Set the icon to the "no account" icon.
    ui->actionAccountsButton->setIcon(QIcon::fromTheme("noaccount"));
    ui->actionAccountsButton->setText(tr("Accounts"));
}

bool MainWindow::eventFilter(QObject* obj, QEvent* ev)
{
    if (obj == view) {
        if (ev->type() == QEvent::KeyPress) {
            secretEventFilter->input(ev);
            QKeyEvent* keyEvent = static_cast<QKeyEvent*>(ev);
            switch (keyEvent->key()) {
                    /*
                case Qt::Key_Enter:
                case Qt::Key_Return:
                    activateInstance(m_selectedInstance);
                    return true;
                    */
                case Qt::Key_Delete:
                    on_actionDeleteInstance_triggered();
                    return true;
                case Qt::Key_F5:
                    refreshInstances();
                    return true;
                case Qt::Key_F2:
                    on_actionRenameInstance_triggered();
                    return true;
                default:
                    break;
            }
        }
    }
    return QMainWindow::eventFilter(obj, ev);
}

void MainWindow::updateNewsLabel()
{
    if (m_newsChecker->isLoadingNews()) {
        newsLabel->setText(tr("Loading news..."));
        newsLabel->setEnabled(false);
        ui->actionMoreNews->setVisible(false);
    } else {
        QList<NewsEntryPtr> entries = m_newsChecker->getNewsEntries();
        if (entries.length() > 0) {
            newsLabel->setText(entries[0]->title);
            newsLabel->setEnabled(true);
            ui->actionMoreNews->setVisible(true);
        } else {
            newsLabel->setText(tr("No news available."));
            newsLabel->setEnabled(false);
            ui->actionMoreNews->setVisible(false);
        }
    }
}

QList<int> stringToIntList(const QString& string)
{
    QStringList split = string.split(',', Qt::SkipEmptyParts);
    QList<int> out;
    for (int i = 0; i < split.size(); ++i) {
        out.append(split.at(i).toInt());
    }
    return out;
}
QString intListToString(const QList<int>& list)
{
    QStringList slist;
    for (int i = 0; i < list.size(); ++i) {
        slist.append(QString::number(list.at(i)));
    }
    return slist.join(',');
}

void MainWindow::onCatToggled(bool state)
{
    setCatBackground(state);
    APPLICATION->settings()->set("TheCat", state);
}

void MainWindow::setCatBackground(bool enabled)
{
    view->setPaintCat(enabled);
    view->viewport()->repaint();
}

void MainWindow::runModalTask(Task* task)
{
    connect(task, &Task::failed,
            [this](QString reason) { CustomMessageBox::selectable(this, tr("Error"), reason, QMessageBox::Critical)->show(); });
    connect(task, &Task::succeeded, [this, task]() {
        QStringList warnings = task->warnings();
        if (warnings.count()) {
            CustomMessageBox::selectable(this, tr("Warnings"), warnings.join('\n'), QMessageBox::Warning)->show();
        }
    });
    connect(task, &Task::aborted, [this] {
        CustomMessageBox::selectable(this, tr("Task aborted"), tr("The task has been aborted by the user."), QMessageBox::Information)
            ->show();
    });
    ProgressDialog loadDialog(this);
    loadDialog.setSkipButton(true, tr("Abort"));
    loadDialog.execWithTask(task);
}

void MainWindow::instanceFromInstanceTask(InstanceTask* rawTask)
{
    unique_qobject_ptr<Task> task(APPLICATION->instances()->wrapInstanceTask(rawTask));
    runModalTask(task.get());
}

void MainWindow::on_actionCopyInstance_triggered()
{
    if (!m_selectedInstance)
        return;

    CopyInstanceDialog copyInstDlg(m_selectedInstance, this);
    if (!copyInstDlg.exec())
        return;

    auto copyTask = new InstanceCopyTask(m_selectedInstance, copyInstDlg.getChosenOptions());
    copyTask->setName(copyInstDlg.instName());
    copyTask->setGroup(copyInstDlg.instGroup());
    copyTask->setIcon(copyInstDlg.iconKey());
    unique_qobject_ptr<Task> task(APPLICATION->instances()->wrapInstanceTask(copyTask));
    runModalTask(task.get());
}

void MainWindow::addInstance(const QString& url, const QMap<QString, QString>& extra_info)
{
    QString groupName;
    do {
        QObject* obj = sender();
        if (!obj)
            break;
        QAction* action = qobject_cast<QAction*>(obj);
        if (!action)
            break;
        auto map = action->data().toMap();
        if (!map.contains("group"))
            break;
        groupName = map["group"].toString();
    } while (0);

    if (groupName.isEmpty()) {
        groupName = APPLICATION->settings()->get("LastUsedGroupForNewInstance").toString();
    }

    NewInstanceDialog newInstDlg(groupName, url, extra_info, this);
    if (!newInstDlg.exec())
        return;

    APPLICATION->settings()->set("LastUsedGroupForNewInstance", newInstDlg.instGroup());

    InstanceTask* creationTask = newInstDlg.extractTask();
    if (creationTask) {
        instanceFromInstanceTask(creationTask);
    }
}

void MainWindow::on_actionAddInstance_triggered()
{
    addInstance();
}

void MainWindow::processURLs(QList<QUrl> urls)
{
    // NOTE: This loop only processes one dropped file!
    for (auto& url : urls) {
        if (url.isEmpty() || url.toString().trimmed().isEmpty())
            continue;

        qDebug() << "Processing" << url;

        // The isLocalFile() check below doesn't work as intended without an explicit scheme.
        if (url.scheme().isEmpty())
            url.setScheme("file");

        ModPlatform::IndexedVersion version;
        QMap<QString, QString> extra_info;
        QUrl local_url;
        if (!url.isLocalFile()) {  // download the remote resource and identify

            const bool isExternalURLImport = (url.host().toLower() == "import") || (url.path().startsWith("/import", Qt::CaseInsensitive));

            QUrl dl_url;
            if (url.scheme() == "curseforge" || (url.scheme() == BuildConfig.LAUNCHER_APP_BINARY_NAME && url.host() == "install")) {
                // need to find the download link for the modpack / resource
                // format of url curseforge://install?addonId=IDHERE&fileId=IDHERE
                // format of url binaryname://install?platform=curseforge&addonId=IDHERE&fileId=IDHERE
                QUrlQuery query(url);

                // check if this is a binaryname:// url
                if (url.scheme() == BuildConfig.LAUNCHER_APP_BINARY_NAME) {
                    // check this is an curseforge platform request
                    if (query.queryItemValue("platform").toLower() != "curseforge") {
                        qDebug() << "Invalid mod distribution platform:" << query.queryItemValue("platform");
                        continue;
                    }
                }

                if (query.allQueryItemValues("addonId").isEmpty() || query.allQueryItemValues("fileId").isEmpty()) {
                    qDebug() << "Invalid curseforge link:" << url;
                    continue;
                }

                auto addonId = query.allQueryItemValues("addonId")[0];
                auto fileId = query.allQueryItemValues("fileId")[0];

                extra_info.insert("pack_id", addonId);
                extra_info.insert("pack_version_id", fileId);

                auto api = FlameAPI();
                auto [job, array] = api.getFile(addonId, fileId);

                connect(job.get(), &Task::failed, this,
                        [this](QString reason) { CustomMessageBox::selectable(this, tr("Error"), reason, QMessageBox::Critical)->show(); });
                connect(job.get(), &Task::succeeded, this, [this, array, addonId, fileId, &dl_url, &version] {
                    qDebug() << "Returned CFURL Json:\n" << array->toStdString().c_str();
                    auto doc = Json::requireDocument(*array);
                    auto data = doc.object()["data"].toObject();
                    // No way to find out if it's a mod or a modpack before here
                    // And also we need to check if it ends with .zip, instead of any better way
                    version = FlameMod::loadIndexedPackVersion(data);
                    auto fileName = version.fileName;

                    // Have to use ensureString then use QUrl to get proper url encoding
                    dl_url = QUrl(version.downloadUrl);
                    if (!dl_url.isValid()) {
                        CustomMessageBox::selectable(
                            this, tr("Error"),
                            tr("The modpack, mod, or resource %1 is blocked for third-parties! Please download it manually.").arg(fileName),
                            QMessageBox::Critical)
                            ->show();
                        return;
                    }

                    QFileInfo dl_file(dl_url.fileName());
                });

                {  // drop stack
                    ProgressDialog dlUrlDialod(this);
                    dlUrlDialod.setSkipButton(true, tr("Abort"));
                    dlUrlDialod.execWithTask(job.get());
                }

            } else if (url.scheme() == BuildConfig.LAUNCHER_APP_BINARY_NAME && !isExternalURLImport) {
                QVariantMap receivedData;
                const QUrlQuery query(url.query());
                const auto items = query.queryItems();
                for (auto it = items.begin(), end = items.end(); it != end; ++it)
                    receivedData.insert(it->first, it->second);
                emit APPLICATION->oauthReplyRecieved(receivedData);
                continue;
            } else if ((url.scheme() == "prismlauncher" || url.scheme() == BuildConfig.LAUNCHER_APP_BINARY_NAME) && isExternalURLImport) {
                // PrismLauncher URL protocol modpack import
                // works for any prism fork
                // preferred import format: prismlauncher://import?url=ENCODED
                const auto host = url.host().toLower();
                const auto path = url.path();

                QString encodedTarget;

                {
                    QUrlQuery query(url);
                    const auto values = query.allQueryItemValues("url");
                    if (!values.isEmpty()) {
                        encodedTarget = values.first();
                    }
                }

                // alternative import format: prismlauncher://import/ENCODED
                if (encodedTarget.isEmpty()) {
                    QString p = path;

                    if (p.startsWith("/import/", Qt::CaseInsensitive)) {
                        p = p.mid(QString("/import/").size());
                    } else if (host == "import" && p.startsWith("/")) {
                        p = p.mid(1);
                    }

                    if (!p.isEmpty() && p != "/import") {
                        encodedTarget = p;
                    }
                }

                if (encodedTarget.isEmpty()) {
                    CustomMessageBox::selectable(this, tr("Error"), tr("Invalid import link: missing 'url' parameter."),
                                                 QMessageBox::Critical)
                        ->show();
                    continue;
                }

                const QString decodedStr = QUrl::fromPercentEncoding(encodedTarget.toUtf8()).trimmed();

                QUrl target = QUrl::fromUserInput(decodedStr);

                // Validate: only allow http(s)
                if (!target.isValid() || (target.scheme() != "https" && target.scheme() != "http")) {
                    CustomMessageBox::selectable(this, tr("Error"), tr("Invalid import link: URL must be http(s)."), QMessageBox::Critical)
                        ->show();
                    continue;
                }

                const auto res = QMessageBox::question(
                    this, tr("Install modpack"),
                    tr("Do you want to download and import a modpack from:\n%1\n\nURL:\n%2").arg(target.host(), target.toString()),
                    QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);
                if (res != QMessageBox::Yes) {
                    continue;
                }

                dl_url = target;
            } else {
                dl_url = url;
            }

            if (!dl_url.isValid()) {
                continue;  // no valid url to download this resource
            }

            const QString path = dl_url.host() + '/' + dl_url.path();
            auto entry = APPLICATION->metacache()->resolveEntry("general", path);
            entry->setStale(true);
            auto dl_job = unique_qobject_ptr<NetJob>(new NetJob(tr("Modpack download"), APPLICATION->network()));
            dl_job->addNetAction(Net::ApiDownload::makeCached(dl_url, entry));
            auto archivePath = entry->getFullPath();

            bool dl_success = false;
            connect(dl_job.get(), &Task::failed, this,
                    [this](QString reason) { CustomMessageBox::selectable(this, tr("Error"), reason, QMessageBox::Critical)->show(); });
            connect(dl_job.get(), &Task::succeeded, this, [&dl_success] { dl_success = true; });

            {  // drop stack
                ProgressDialog dlUrlDialod(this);
                dlUrlDialod.setSkipButton(true, tr("Abort"));
                dlUrlDialod.execWithTask(dl_job.get());
            }

            if (!dl_success) {
                continue;  // no local file to identify
            }
            local_url = QUrl::fromLocalFile(archivePath);

        } else {
            local_url = url;
        }

        auto localFileName = QDir::toNativeSeparators(local_url.toLocalFile());
        QFileInfo localFileInfo(localFileName);

        if (localFileName.isEmpty() || !localFileInfo.exists()) {
            qDebug() << "Ignoring invalid path" << localFileName;
            continue;
        }

        auto type = ResourceUtils::identify(localFileInfo);

        if (ModPlatform::ResourceTypeUtils::VALID_RESOURCES.count(type) == 0) {  // probably instance/modpack
            addInstance(localFileName, extra_info);
            continue;
        }

        if (APPLICATION->instances()->count() <= 0) {
            CustomMessageBox::selectable(this, tr("No instance!"),
                                         tr("No instance available to add the resource to.\nPlease create a new instance before "
                                            "attempting to install this resource again."),
                                         QMessageBox::Critical)
                ->show();
            continue;
        }
        ImportResourceDialog dlg(localFileName, type, this);

        if (dlg.exec() != QDialog::Accepted)
            continue;

        qDebug() << "Adding resource" << localFileName << "to" << dlg.selectedInstanceKey;

        auto inst = APPLICATION->instances()->getInstanceById(dlg.selectedInstanceKey);
        auto minecraftInst = dynamic_cast<MinecraftInstance*>(inst);

        switch (type) {
            case ModPlatform::ResourceType::ResourcePack:
                minecraftInst->resourcePackList()->installResourceWithFlameMetadata(localFileName, version);
                break;
            case ModPlatform::ResourceType::TexturePack:
                minecraftInst->texturePackList()->installResourceWithFlameMetadata(localFileName, version);
                break;
            case ModPlatform::ResourceType::DataPack:
                qWarning() << "Importing of Data Packs not supported at this time. Ignoring" << localFileName;
                break;
            case ModPlatform::ResourceType::Mod:
                minecraftInst->loaderModList()->installResourceWithFlameMetadata(localFileName, version);
                break;
            case ModPlatform::ResourceType::ShaderPack:
                minecraftInst->shaderPackList()->installResourceWithFlameMetadata(localFileName, version);
                break;
            case ModPlatform::ResourceType::World:
                minecraftInst->worldList()->installWorld(localFileInfo);
                break;
            case ModPlatform::ResourceType::Unknown:
            default:
                qDebug() << "Can't Identify" << localFileName << "Ignoring it.";
                break;
        }
    }
}

void MainWindow::on_actionREDDIT_triggered()
{
    DesktopServices::openUrl(QUrl(BuildConfig.SUBREDDIT_URL));
}

void MainWindow::on_actionDISCORD_triggered()
{
    DesktopServices::openUrl(QUrl(BuildConfig.DISCORD_URL));
}

void MainWindow::on_actionTELEGRAM_triggered()
{
    DesktopServices::openUrl(QUrl(BuildConfig.TELEGRAM_URL));
}

void MainWindow::on_actionChangeInstIcon_triggered()
{
    if (!m_selectedInstance)
        return;

    IconPickerDialog dlg(this);
    dlg.execWithSelection(m_selectedInstance->iconKey());
    if (dlg.result() == QDialog::Accepted) {
        m_selectedInstance->setIconKey(dlg.selectedIconKey);
        auto icon = APPLICATION->icons()->getIcon(dlg.selectedIconKey);
        ui->actionChangeInstIcon->setIcon(icon);
        changeIconButton->setIcon(icon);
    }
}

void MainWindow::iconUpdated(QString icon)
{
    if (icon == m_currentInstIcon) {
        auto new_icon = APPLICATION->icons()->getIcon(m_currentInstIcon);
        ui->actionChangeInstIcon->setIcon(new_icon);
        changeIconButton->setIcon(new_icon);
    }
}

void MainWindow::updateInstanceToolIcon(QString new_icon)
{
    m_currentInstIcon = new_icon;
    auto icon = APPLICATION->icons()->getIcon(m_currentInstIcon);
    ui->actionChangeInstIcon->setIcon(icon);
    changeIconButton->setIcon(icon);
}

void MainWindow::setSelectedInstanceById(const QString& id)
{
    if (id.isNull())
        return;
    const QModelIndex index = APPLICATION->instances()->getInstanceIndexById(id);
    if (index.isValid()) {
        QModelIndex selectionIndex = proxymodel->mapFromSource(index);
        view->selectionModel()->setCurrentIndex(selectionIndex, QItemSelectionModel::ClearAndSelect);
        updateStatusCenter();
    }
}

void MainWindow::on_actionChangeInstGroup_triggered()
{
    if (!m_selectedInstance)
        return;

    InstanceId instId = m_selectedInstance->id();
    QString src(APPLICATION->instances()->getInstanceGroup(instId));

    QStringList groups = APPLICATION->instances()->getGroups();
    groups.prepend("");
    int index = groups.indexOf(src);
    bool ok = false;
    QString dst = QInputDialog::getItem(this, tr("Group name"), tr("Enter a new group name."), groups, index, true, &ok);
    dst = dst.simplified();

    if (ok) {
        APPLICATION->instances()->setInstanceGroup(instId, dst);
    }
}

void MainWindow::deleteGroup(QString group)
{
    Q_ASSERT(!group.isEmpty());

    const int reply = QMessageBox::question(this, tr("Delete group"), tr("Are you sure you want to delete the group '%1'?").arg(group),
                                            QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes)
        APPLICATION->instances()->deleteGroup(group);
}

void MainWindow::renameGroup(QString group)
{
    Q_ASSERT(!group.isEmpty());

    QString name = QInputDialog::getText(this, tr("Rename group"), tr("Enter a new group name."), QLineEdit::Normal, group);
    name = name.simplified();
    if (name.isNull() || name == group)
        return;

    const bool empty = name.isEmpty();
    const bool duplicate = APPLICATION->instances()->getGroups().contains(name, Qt::CaseInsensitive) && group.toLower() != name.toLower();

    if (empty || duplicate) {
        QMessageBox::warning(this, tr("Cannot rename group"), empty ? tr("Cannot set empty name.") : tr("Group already exists. :/"));
        return;
    }

    APPLICATION->instances()->renameGroup(group, name);
}

void MainWindow::undoTrashInstance()
{
    if (!APPLICATION->instances()->undoTrashInstance())
        QMessageBox::warning(
            this, tr("Failed to undo trashing instance"),
            tr("Some instances and shortcuts could not be restored.\nPlease check your trashbin to manually restore them."));
    ui->actionUndoTrashInstance->setEnabled(APPLICATION->instances()->trashedSomething());
}

void MainWindow::on_actionViewLauncherRootFolder_triggered()
{
    DesktopServices::openPath(".");
}

void MainWindow::on_actionViewInstanceFolder_triggered()
{
    QString str = APPLICATION->settings()->get("InstanceDir").toString();
    DesktopServices::openPath(str);
}

void MainWindow::on_actionViewCentralModsFolder_triggered()
{
    DesktopServices::openPath(APPLICATION->settings()->get("CentralModsDir").toString(), true);
}

void MainWindow::on_actionViewSkinsFolder_triggered()
{
    DesktopServices::openPath(APPLICATION->settings()->get("SkinsDir").toString(), true);
}

void MainWindow::on_actionViewIconThemeFolder_triggered()
{
    DesktopServices::openPath(APPLICATION->themeManager()->getIconThemesFolder().path(), true);
}

void MainWindow::on_actionViewWidgetThemeFolder_triggered()
{
    DesktopServices::openPath(APPLICATION->themeManager()->getApplicationThemesFolder().path(), true);
}

void MainWindow::on_actionViewCatPackFolder_triggered()
{
    DesktopServices::openPath(APPLICATION->themeManager()->getCatPacksFolder().path(), true);
}

void MainWindow::on_actionViewIconsFolder_triggered()
{
    DesktopServices::openPath(APPLICATION->icons()->getDirectory(), true);
}

void MainWindow::on_actionViewLogsFolder_triggered()
{
    DesktopServices::openPath("logs", true);
}

void MainWindow::on_actionViewJavaFolder_triggered()
{
    DesktopServices::openPath(APPLICATION->javaPath(), true);
}

void MainWindow::refreshInstances()
{
    APPLICATION->instances()->loadList();
}

void MainWindow::checkForUpdates()
{
    if (APPLICATION->updaterEnabled()) {
        APPLICATION->triggerUpdateCheck();
    } else {
        qWarning() << "Updater not set up. Cannot check for updates.";
    }
}

void MainWindow::on_actionSettings_triggered()
{
    APPLICATION->ShowGlobalSettings(this, "global-settings");
}

void MainWindow::globalSettingsClosed()
{
    // FIXME: quick HACK to make this work. improve, optimize.
    APPLICATION->instances()->loadList();
    proxymodel->invalidate();
    proxymodel->sort(0);
    updateMainToolBar();
    updateLaunchButton();
    updateThemeMenu();
    updateStatusCenter();
    // This needs to be done to prevent UI elements disappearing in the event the config is changed
    // but Prism Launcher exits abnormally, causing the window state to never be saved:
    APPLICATION->settings()->set("MainWindowState", QString::fromUtf8(saveState().toBase64()));
    update();
}

void MainWindow::on_actionEditInstance_triggered()
{
    if (!m_selectedInstance)
        return;

    if (m_selectedInstance->canEdit()) {
        APPLICATION->showInstanceWindow(m_selectedInstance);
    } else {
        CustomMessageBox::selectable(this, tr("Instance not editable"),
                                     tr("This instance is not editable. It may be broken, invalid, or too old. Check logs for details."),
                                     QMessageBox::Critical)
            ->show();
    }
}

void MainWindow::on_actionManageAccounts_triggered()
{
    APPLICATION->ShowGlobalSettings(this, "accounts");
}

void MainWindow::on_actionReportBug_triggered()
{
    DesktopServices::openUrl(QUrl(BuildConfig.BUG_TRACKER_URL));
}

void MainWindow::on_actionClearMetadata_triggered()
{
    // This if contains side effects!
    if (!APPLICATION->metacache()->evictAll()) {
        CustomMessageBox::selectable(this, tr("Error"),
                                     tr("Metadata cache clear Failed!\nTo clear the metadata cache manually, press Folders -> View "
                                        "Launcher Root Folder, and after closing the launcher delete the folder named \"meta\"\n"),
                                     QMessageBox::Warning)
            ->show();
    }

    APPLICATION->metacache()->SaveNow();
}

#ifdef Q_OS_MAC
void MainWindow::on_actionAddToPATH_triggered()
{
    auto binaryPath = APPLICATION->applicationFilePath();
    auto targetPath = QString("/usr/local/bin/%1").arg(BuildConfig.LAUNCHER_APP_BINARY_NAME);
    qDebug() << "Symlinking" << binaryPath << "to" << targetPath;

    QStringList args;
    args << "-e";
    args << QString("do shell script \"mkdir -p /usr/local/bin && ln -sf '%1' '%2'\" with administrator privileges")
                .arg(binaryPath, targetPath);
    auto outcome = QProcess::execute("/usr/bin/osascript", args);
    if (!outcome) {
        QMessageBox::information(this, tr("Successfully added %1 to PATH").arg(BuildConfig.LAUNCHER_DISPLAYNAME),
                                 tr("%1 was successfully added to your PATH. You can now start it by running `%2`.")
                                     .arg(BuildConfig.LAUNCHER_DISPLAYNAME, BuildConfig.LAUNCHER_APP_BINARY_NAME));
    } else {
        QMessageBox::critical(this, tr("Failed to add %1 to PATH").arg(BuildConfig.LAUNCHER_DISPLAYNAME),
                              tr("An error occurred while trying to add %1 to PATH").arg(BuildConfig.LAUNCHER_DISPLAYNAME));
    }
}
#endif

void MainWindow::on_actionOpenWiki_triggered()
{
    DesktopServices::openUrl(QUrl(BuildConfig.WIKI_URL));
}

void MainWindow::on_actionMoreNews_triggered()
{
    auto entries = m_newsChecker->getNewsEntries();
    NewsDialog news_dialog(entries, this);
    news_dialog.exec();
}

void MainWindow::newsButtonClicked()
{
    auto entries = m_newsChecker->getNewsEntries();
    NewsDialog news_dialog(entries, this);
    news_dialog.toggleArticleList();
    news_dialog.exec();
}

void MainWindow::onCatChanged(int)
{
    setCatBackground(APPLICATION->settings()->get("TheCat").toBool());
}

void MainWindow::on_actionAbout_triggered()
{
    AboutDialog dialog(this);
    dialog.exec();
}

void MainWindow::on_actionDeleteInstance_triggered()
{
    if (!m_selectedInstance) {
        return;
    }

    if (m_selectedInstance->isRunning()) {
        CustomMessageBox::selectable(this, tr("Cannot Delete Running Instance"),
                                     tr("The selected instance is currently running and cannot be deleted. Please stop the instance before "
                                        "attempting to delete it."),
                                     QMessageBox::Warning, QMessageBox::Ok)
            ->exec();
        return;
    }
    auto id = m_selectedInstance->id();

    QString shortcutStr;
    auto shortcuts = m_selectedInstance->shortcuts();
    if (!shortcuts.isEmpty())
        shortcutStr = tr(" and its %n registered shortcut(s)", "", shortcuts.size());
    auto response = CustomMessageBox::selectable(this, tr("Confirm Deletion"),
                                                 tr("You are about to delete \"%1\"%2.\n"
                                                    "This may be permanent and will completely delete the instance.\n\n"
                                                    "Are you sure?")
                                                     .arg(m_selectedInstance->name(), shortcutStr),
                                                 QMessageBox::Warning, QMessageBox::Yes | QMessageBox::No, QMessageBox::No)
                        ->exec();

    if (response != QMessageBox::Yes)
        return;

    if (!checkLinkedInstances(id, this, tr("Deleting")))
        return;

    if (APPLICATION->instances()->trashInstance(id)) {
        ui->actionUndoTrashInstance->setEnabled(APPLICATION->instances()->trashedSomething());
    } else {
        APPLICATION->instances()->deleteInstance(id);
    }
    APPLICATION->settings()->set("SelectedInstance", QString());
    selectionBad();
}

void MainWindow::on_actionExportInstanceZip_triggered()
{
    if (m_selectedInstance) {
        ExportInstanceDialog dlg(m_selectedInstance, this);
        dlg.exec();
    }
}

void MainWindow::on_actionExportInstanceMrPack_triggered()
{
    if (m_selectedInstance) {
        auto instance = dynamic_cast<MinecraftInstance*>(m_selectedInstance);
        if (instance != nullptr) {
            ExportPackDialog dlg(instance, this);
            dlg.exec();
        }
    }
}

void MainWindow::on_actionExportInstanceFlamePack_triggered()
{
    if (m_selectedInstance) {
        auto instance = dynamic_cast<MinecraftInstance*>(m_selectedInstance);
        if (instance) {
            if (auto cmp = instance->getPackProfile()->getComponent("net.minecraft");
                cmp && cmp->getVersionFile() && cmp->getVersionFile()->type == "snapshot") {
                QMessageBox msgBox(this);
                msgBox.setText("Snapshots are currently not supported by CurseForge modpacks.");
                msgBox.exec();
                return;
            }
            ExportPackDialog dlg(instance, this, ModPlatform::ResourceProvider::FLAME);
            dlg.exec();
        }
    }
}

void MainWindow::on_actionRenameInstance_triggered()
{
    if (m_selectedInstance) {
        view->edit(view->currentIndex());
    }
}

void MainWindow::on_actionViewSelectedInstFolder_triggered()
{
    if (m_selectedInstance) {
        QString str = m_selectedInstance->instanceRoot();
        DesktopServices::openPath(QFileInfo(str));
    }
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    // Save the window state and geometry.
    APPLICATION->settings()->set("MainWindowState", QString::fromUtf8(saveState().toBase64()));
    APPLICATION->settings()->set("MainWindowGeometry", QString::fromUtf8(saveGeometry().toBase64()));
    instanceToolbarSetting->set(QString::fromUtf8(ui->instanceToolBar->getVisibilityState().toBase64()));
    event->accept();
    emit isClosing();
}

void MainWindow::changeEvent(QEvent* event)
{
    if (event->type() == QEvent::LanguageChange) {
        retranslateUi();
    }
    QMainWindow::changeEvent(event);
}

void MainWindow::instanceActivated(QModelIndex index)
{
    if (!index.isValid())
        return;
    QString id = index.data(InstanceList::InstanceIDRole).toString();
    BaseInstance* inst = APPLICATION->instances()->getInstanceById(id);
    if (!inst)
        return;

    activateInstance(inst);
}

void MainWindow::on_actionLaunchInstance_triggered()
{
    if (m_selectedInstance && !m_selectedInstance->isRunning()) {
        APPLICATION->launch(m_selectedInstance);
    }
}

void MainWindow::activateInstance(BaseInstance* instance)
{
    APPLICATION->launch(instance);
}

void MainWindow::on_actionKillInstance_triggered()
{
    if (m_selectedInstance && m_selectedInstance->isRunning()) {
        APPLICATION->kill(m_selectedInstance);
    }
}

void MainWindow::on_actionCreateInstanceShortcut_triggered()
{
    if (!m_selectedInstance)
        return;

    CreateShortcutDialog shortcutDlg(m_selectedInstance, this);
    if (!shortcutDlg.exec())
        return;
    shortcutDlg.createShortcut();
}

void MainWindow::taskEnd()
{
    QObject* sender = QObject::sender();
    if (sender == m_versionLoadTask)
        m_versionLoadTask = NULL;

    sender->deleteLater();
}

void MainWindow::startTask(Task* task)
{
    connect(task, &Task::succeeded, this, &MainWindow::taskEnd);
    connect(task, &Task::failed, this, &MainWindow::taskEnd);
    task->start();
}

void MainWindow::instanceChanged(const QModelIndex& current, [[maybe_unused]] const QModelIndex& previous)
{
    if (!current.isValid()) {
        APPLICATION->settings()->set("SelectedInstance", QString());
        selectionBad();
        return;
    }
    if (m_selectedInstance) {
        disconnect(m_selectedInstance, &BaseInstance::runningStatusChanged, this, &MainWindow::refreshCurrentInstance);
        disconnect(m_selectedInstance, &BaseInstance::profilerChanged, this, &MainWindow::refreshCurrentInstance);
    }
    QString id = current.data(InstanceList::InstanceIDRole).toString();
    m_selectedInstance = APPLICATION->instances()->getInstanceById(id);
    if (m_selectedInstance) {
        ui->instanceToolBar->setEnabled(true);
        setInstanceActionsEnabled(true);
        ui->actionLaunchInstance->setEnabled(m_selectedInstance->canLaunch());

        ui->actionKillInstance->setEnabled(m_selectedInstance->isRunning());
        ui->actionExportInstance->setEnabled(m_selectedInstance->canExport());
        renameButton->setText(m_selectedInstance->name());
        m_statusLeft->setText(m_selectedInstance->getStatusbarDescription());
        updateStatusCenter();
        updateInstanceToolIcon(m_selectedInstance->iconKey());

        updateLaunchButton();

        APPLICATION->settings()->set("SelectedInstance", m_selectedInstance->id());

        connect(m_selectedInstance, &BaseInstance::runningStatusChanged, this, &MainWindow::refreshCurrentInstance);
        connect(m_selectedInstance, &BaseInstance::profilerChanged, this, &MainWindow::refreshCurrentInstance);
    } else {
        APPLICATION->settings()->set("SelectedInstance", QString());
        selectionBad();
        return;
    }
}

void MainWindow::instanceSelectRequest(QString id)
{
    setSelectedInstanceById(id);
}

void MainWindow::instanceDataChanged(const QModelIndex& topLeft, const QModelIndex& bottomRight)
{
    auto current = view->selectionModel()->currentIndex();
    QItemSelection test(topLeft, bottomRight);
    if (test.contains(current)) {
        instanceChanged(current, current);
    }
}

void MainWindow::selectionBad()
{
    // start by reseting everything...
    m_selectedInstance = nullptr;
    m_statusLeft->setText(tr("No instance selected"));

    statusBar()->clearMessage();
    ui->instanceToolBar->setEnabled(false);
    setInstanceActionsEnabled(false);
    updateLaunchButton();
    renameButton->setText(tr("Rename Instance"));
    updateInstanceToolIcon("grass");

    // ...and then see if we can enable the previously selected instance
    setSelectedInstanceById(APPLICATION->settings()->get("SelectedInstance").toString());
}

void MainWindow::checkInstancePathForProblems()
{
    QString instanceFolder = APPLICATION->settings()->get("InstanceDir").toString();
    if (FS::checkProblemticPathJava(QDir(instanceFolder))) {
        QMessageBox warning(this);
        warning.setText(tr("Your instance folder contains \'!\' and this is known to cause Java problems!"));
        warning.setInformativeText(tr("You have now two options: <br/>"
                                      " - change the instance folder in the settings <br/>"
                                      " - move this installation of %1 to a different folder")
                                       .arg(BuildConfig.LAUNCHER_DISPLAYNAME));
        warning.setDefaultButton(QMessageBox::Ok);
        warning.exec();
    }
    auto tempFolderText =
        tr("This is a problem: <br/>"
           " - The launcher will likely be deleted without warning by the operating system <br/>"
           " - close the launcher now and extract it to a real location, not a temporary folder");
    QString pathfoldername = QDir(instanceFolder).absolutePath();
    if (pathfoldername.contains("Rar$", Qt::CaseInsensitive)) {
        QMessageBox warning(this);
        warning.setText(tr("Your instance folder contains \'Rar$\' - that means you haven't extracted the launcher archive!"));
        warning.setInformativeText(tempFolderText);
        warning.setDefaultButton(QMessageBox::Ok);
        warning.exec();
    } else if (pathfoldername.startsWith(QDir::tempPath()) || pathfoldername.contains("/TempState/")) {
        QMessageBox warning(this);
        warning.setText(tr("Your instance folder is in a temporary folder: \'%1\'!").arg(QDir::tempPath()));
        warning.setInformativeText(tempFolderText);
        warning.setDefaultButton(QMessageBox::Ok);
        warning.exec();
    }
}

void MainWindow::updateStatusCenter()
{
    m_statusCenter->setVisible(APPLICATION->settings()->get("ShowGlobalGameTime").toBool());

    int timePlayed = APPLICATION->instances()->getTotalPlayTime();
    if (timePlayed > 0) {
        m_statusCenter->setText(
            tr("Total playtime: %1")
                .arg(Time::prettifyDuration(timePlayed, APPLICATION->settings()->get("ShowGameTimeWithoutDays").toBool())));
    }
}
// "Instance actions" are actions that require an instance to be selected (i.e. "new instance" is not here)
// Actions that also require other conditions (e.g. a running instance) won't be changed.
void MainWindow::setInstanceActionsEnabled(bool enabled)
{
    ui->actionEditInstance->setEnabled(enabled);
    ui->actionChangeInstGroup->setEnabled(enabled);
    ui->actionViewSelectedInstFolder->setEnabled(enabled);
    ui->actionExportInstance->setEnabled(enabled);
    ui->actionDeleteInstance->setEnabled(enabled);
    ui->actionCopyInstance->setEnabled(enabled);
    ui->actionCreateInstanceShortcut->setEnabled(enabled);
}

void MainWindow::refreshCurrentInstance()
{
    auto current = view->selectionModel()->currentIndex();
    instanceChanged(current, current);
}
