cmake_minimum_required(VERSION 3.16)

project(drive_controll_terminal VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Build against Qt 6 when available, otherwise fall back to Qt 5.
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Network)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network)

set(DRIVE_TERMINAL_DIR ${CMAKE_CURRENT_SOURCE_DIR}/drive_terminal)

add_executable(drive_terminal
    ${DRIVE_TERMINAL_DIR}/main.cpp
    ${DRIVE_TERMINAL_DIR}/mainwindow.cpp
    ${DRIVE_TERMINAL_DIR}/mainwindow.h
    ${DRIVE_TERMINAL_DIR}/mainwindow.ui
    ${DRIVE_TERMINAL_DIR}/tcp_client.cpp
    ${DRIVE_TERMINAL_DIR}/tcp_client.h
    ${DRIVE_TERMINAL_DIR}/iconnect.h
    ${DRIVE_TERMINAL_DIR}/imachine_controll.h
)

target_include_directories(drive_terminal PRIVATE
    ${DRIVE_TERMINAL_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../drive_protocol
)

target_link_libraries(drive_terminal PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Network
)

if(WIN32)
    set_target_properties(drive_terminal PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

if(APPLE)
    set_target_properties(drive_terminal PROPERTIES MACOSX_BUNDLE TRUE)
endif()

if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    qt_finalize_executable(drive_terminal)
endif()

install(TARGETS drive_terminal
    RUNTIME DESTINATION bin
    BUNDLE DESTINATION .
)
