# SPDX-License-Identifier: BSD-3-Clause
# SPDX-FileCopyrightText: 2022 Harald Sitter <sitter@kde.org>

ecm_qt_declare_logging_category(kwindevices_SRCS
    HEADER
        kwindevices-logging.h
    IDENTIFIER
        LIBKWINDEVICES
    CATEGORY_NAME
        org.kde.libkwindevices
    DESCRIPTION
        "Library for kwin devices"
    EXPORT
        libkwindevices
)

set(HAVE_KWIN_INPUTDEVICE_INTERFACE 0)
if(WITH_WAYLAND AND KWIN_INPUTDEVICE_INTERFACE AND EXISTS "${KWIN_INPUTDEVICE_INTERFACE}")
    set(HAVE_KWIN_INPUTDEVICE_INTERFACE 1)
    qt_add_dbus_interface(kwindevices_SRCS "${KWIN_INPUTDEVICE_INTERFACE}" InputDevice_interface)
endif()

add_library(kwindevices STATIC ${kwindevices_SRCS} devicesmodel.cpp devicesmodel.h inputdevice.cpp inputdevice.h)
target_compile_definitions(kwindevices PUBLIC HAVE_KWIN_INPUTDEVICE_INTERFACE=$<IF:$<BOOL:${HAVE_KWIN_INPUTDEVICE_INTERFACE}>,1,0>)
set_property(TARGET kwindevices PROPERTY POSITION_INDEPENDENT_CODE ON)
target_link_libraries(kwindevices
    Qt::Core
    Qt::DBus
    Qt::Gui
)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
