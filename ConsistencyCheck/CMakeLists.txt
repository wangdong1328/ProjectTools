cmake_minimum_required(VERSION 3.19)

project(ConsistencyCheck LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets AxContainer)

qt_standard_project_setup()

set(CMAKE_AUTORCC ON)

qt_add_executable(ConsistencyCheck
        WIN32 MACOSX_BUNDLE
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        res.qrc
        settingsdialog.cpp
        settingsdialog.h
        settingsdialog.ui
        config.cpp
        config.h
        worker.cpp
        worker.h
        global.h
)

target_link_libraries(ConsistencyCheck
        PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::AxContainer
)

include(GNUInstallDirs)

install(TARGETS ConsistencyCheck
        BUNDLE DESTINATION .
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
        TARGET ConsistencyCheck
        OUTPUT_SCRIPT deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
