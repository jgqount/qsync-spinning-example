cmake_minimum_required(VERSION 3.21)

project(QMLQountPopup VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

if(NOT CMAKE_PREFIX_PATH)
    if(DEFINED ENV{Qt6_DIR})
        list(APPEND CMAKE_PREFIX_PATH "$ENV{Qt6_DIR}")
    elseif(DEFINED ENV{QT_ROOT})
        list(APPEND CMAKE_PREFIX_PATH "$ENV{QT_ROOT}")
    elseif(DEFINED ENV{QTDIR})
        list(APPEND CMAKE_PREFIX_PATH "$ENV{QTDIR}")
    endif()
endif()

find_package(Qt6 6.10 REQUIRED COMPONENTS Quick Qml)

qt_standard_project_setup(REQUIRES 6.10)

qt_add_executable(QMLQountPopup
    src/main.cpp
    src/popupcontroller.cpp
    src/popupcontroller.h
)

qt_add_qml_module(QMLQountPopup
    URI QMLQount
    VERSION 1.0
    QML_FILES
        qml/Main.qml
        qml/components/IconPopup.qml
    RESOURCES
        assets/Icon.png
)

set_target_properties(QMLQountPopup PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(QMLQountPopup
    PRIVATE Qt6::Quick Qt6::Qml
)

target_include_directories(QMLQountPopup
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)

include(GNUInstallDirs)
install(TARGETS QMLQountPopup
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
