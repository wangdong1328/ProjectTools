cmake_minimum_required(VERSION 3.19)
project(AutoTestFrame LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets SerialPort)
find_package(Qt6 REQUIRED COMPONENTS Core)

set(CMAKE_AUTORCC ON)

qt_standard_project_setup()

qt_add_executable(AutoTestFrame
    WIN32 MACOSX_BUNDLE
    main.cpp
    MainWindow.cpp
    MainWindow.h
    MainWindow.ui
    ConfigSerialDialog.h ConfigSerialDialog.cpp ConfigSerialDialog.ui
    CommManager.h CommManager.cpp
    res.qrc
    EditTestItemDialog.h EditTestItemDialog.cpp EditTestItemDialog.ui
    TestItem.h
    SerialComm.h SerialComm.cpp
    CustomTestWidget.h CustomTestWidget.cpp CustomTestWidget.ui
)

target_link_libraries(AutoTestFrame
    PRIVATE
    Qt::Core
    Qt::Widgets
    Qt::SerialPort
)
target_link_libraries(AutoTestFrame PRIVATE Qt6::Core)

include(GNUInstallDirs)

install(TARGETS AutoTestFrame
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET AutoTestFrame
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
