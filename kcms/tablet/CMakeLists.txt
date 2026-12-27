add_definitions(-DTRANSLATION_DOMAIN=\"kcm_tablet\")

kcmutils_add_qml_kcm(kcm_tablet INSTALL_NAMESPACE "plasma/kcms/systemsettings")

ecm_qt_declare_logging_category(kcm_tablet
    HEADER
        logging.h
    IDENTIFIER
        KCM_TABLET
    CATEGORY_NAME
        kcm_tablet
    DESCRIPTION
        "KCM for tablet input"
    EXPORT
        kcm_tablet
)

if(HAVE_QT_WAYLAND_CLIENT AND COMMAND qt6_generate_wayland_protocol_client_sources)
    qt6_generate_wayland_protocol_client_sources(kcm_tablet
        PRIVATE_CODE
        FILES ${WaylandProtocols_DATADIR}/stable/tablet/tablet-v2.xml
    )
endif()

ecm_qt_install_logging_categories(
    EXPORT kcm_tablet
    DESTINATION "${KDE_INSTALL_LOGGINGCATEGORIESDIR}"
)

target_sources(kcm_tablet PRIVATE
    kcmtablet.cpp
    calibrationtool.cpp
    inputsequence.cpp
    tabletsmodel.cpp
    tabletmoduledata.cpp
)
target_compile_definitions(kcm_tablet PRIVATE WITH_WAYLAND=$<IF:$<BOOL:${WITH_WAYLAND}>,1,0>)

if(WITH_WAYLAND)
    target_sources(kcm_tablet PRIVATE tabletevents.cpp)
endif()


target_link_libraries(kcm_tablet PRIVATE
    Qt::Quick
    KF6::CoreAddons
    KF6::ConfigCore
    KF6::GuiAddons
    KF6::I18n
    KF6::KCMUtils
    KF6::KCMUtilsQuick

    Qt::DBus
    $<$<BOOL:${HAVE_QT_WAYLAND_CLIENT}>:Qt::WaylandClient>
    $<$<BOOL:${HAVE_QT_WAYLAND_CLIENT}>:Wayland::Client>
    kwindevices
    Canberra::Canberra
    PkgConfig::LIBWACOM
)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
