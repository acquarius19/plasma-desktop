/*
    SPDX-FileCopyrightText: 2019 Aleix Pol Gonzalez <aleixpol@kde.org>

    SPDX-License-Identifier: GPL-2.0-only OR GPL-3.0-only OR LicenseRef-KDE-Accepted-GPL
*/

#include <KAboutData>
#include <KCrash>
#include <KDBusService>
#include <KLocalizedString>
#pragma push_macro("i18n")
#pragma push_macro("i18nc")
#pragma push_macro("i18np")
#pragma push_macro("i18ncp")
#pragma push_macro("ki18n")
#pragma push_macro("ki18nc")
#pragma push_macro("ki18np")
#pragma push_macro("ki18ncp")
#pragma push_macro("xi18n")
#pragma push_macro("xi18nc")
#pragma push_macro("xi18np")
#pragma push_macro("xi18ncp")
#pragma push_macro("kxi18n")
#pragma push_macro("kxi18nc")
#pragma push_macro("kxi18np")
#pragma push_macro("kxi18ncp")
#pragma push_macro("tr2i18n")
#pragma push_macro("tr2xi18n")
#undef i18n
#undef i18nc
#undef i18np
#undef i18ncp
#undef ki18n
#undef ki18nc
#undef ki18np
#undef ki18ncp
#undef xi18n
#undef xi18nc
#undef xi18np
#undef xi18ncp
#undef kxi18n
#undef kxi18nc
#undef kxi18np
#undef kxi18ncp
#undef tr2i18n
#undef tr2xi18n
#include <KLocalizedQmlContext>
#pragma pop_macro("tr2xi18n")
#pragma pop_macro("tr2i18n")
#pragma pop_macro("kxi18ncp")
#pragma pop_macro("kxi18np")
#pragma pop_macro("kxi18nc")
#pragma pop_macro("kxi18n")
#pragma pop_macro("xi18ncp")
#pragma pop_macro("xi18np")
#pragma pop_macro("xi18nc")
#pragma pop_macro("xi18n")
#pragma pop_macro("ki18ncp")
#pragma pop_macro("ki18np")
#pragma pop_macro("ki18nc")
#pragma pop_macro("ki18n")
#pragma pop_macro("i18ncp")
#pragma pop_macro("i18np")
#pragma pop_macro("i18nc")
#pragma pop_macro("i18n")
#include <KSharedConfig>
#include <KWindowConfig>
#include <KWindowSystem>
#include <QAbstractListModel>
#include <QApplication>
#include <QCommandLineParser>
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusMessage>
#include <QDebug>
#include <QIcon>
#include <QList>
#include <QLocale>
#include <QPainter>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickImageProvider>
#include <QQuickWindow>
#include <QSessionManager>

#include "config-workspace.h"

int main(int argc, char **argv)
{
    QCoreApplication::setAttribute(Qt::AA_DisableSessionManager);
    QApplication app(argc, argv);
    app.setWindowIcon(QIcon::fromTheme(QStringLiteral("preferences-desktop-emoticons")));
    KCrash::initialize();

    KLocalizedString::setApplicationDomain(QByteArrayLiteral("org.kde.plasma.emojier"));

    KAboutData about(QStringLiteral("plasma.emojier"),
                     i18n("Emoji Selector"),
                     QStringLiteral(WORKSPACE_VERSION_STRING),
                     i18n("Emoji Selector"),
                     KAboutLicense::GPL,
                     i18n("(C) 2019 Aleix Pol i Gonzalez"));
    about.addAuthor(QStringLiteral("Aleix Pol i Gonzalez"), QString(), QStringLiteral("aleixpol@kde.org"));
    about.setTranslator(i18nc("NAME OF TRANSLATORS", "Your names"), i18nc("EMAIL OF TRANSLATORS", "Your emails"));
    //     about.setProductName("");
    about.setProgramLogo(app.windowIcon());
    KAboutData::setApplicationData(about);

    KDBusService::StartupOptions startup = {};
    {
        QCommandLineParser parser;

        QCommandLineOption replaceOption({QStringLiteral("replace")}, i18n("Replace an existing instance"));
        parser.addOption(replaceOption);
        about.setupCommandLine(&parser);
        parser.process(app);
        about.processCommandLine(&parser);

        if (parser.isSet(replaceOption)) {
            startup |= KDBusService::Replace;
        }
    }

    KDBusService *service = new KDBusService(KDBusService::Unique | startup, &app);

    // Clean up old window geometry data from before using WindowStateSaver
    KSharedConfig::openConfig()->deleteGroup(QStringLiteral("Window"));

    // Move old recent emojis to state config
    KConfigGroup oldStateGroup = KSharedConfig::openConfig()->group(QStringLiteral("Emojier"));
    KConfigGroup newStateGroup = KSharedConfig::openStateConfig()->group(QStringLiteral("Emojier"));
    oldStateGroup.moveValuesTo({"recent", "recentDescriptions"}, newStateGroup);

    QQmlApplicationEngine engine;

    engine.rootContext()->setContextObject(new KLocalizedQmlContext(&engine));
    engine.loadFromModule("org.kde.plasma.emoji.app", "Emojier");

    QObject::connect(service, &KDBusService::activateRequested, &engine, [&engine](const QStringList & /*arguments*/, const QString & /*workingDirectory*/) {
        for (QObject *object : engine.rootObjects()) {
            auto w = qobject_cast<QQuickWindow *>(object);
            if (!w)
                continue;

            KWindowSystem::updateStartupId(w);
            KWindowSystem::activateWindow(w);

            w->setVisible(true);
            w->raise();
        }
    });

    return app.exec();
}
