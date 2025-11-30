cmake_minimum_required(VERSION 3.16)

project(3DViewer_v2.0 CXX)

find_package(Qt6 COMPONENTS Widgets OpenGL OpenGLWidgets Quick QuickWidgets Gui REQUIRED)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

add_executable(${PROJECT_NAME}
    main.cc
    myopenglwidget.h
    myopenglwidget.cc
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
    Qt6::Quick
    Qt6::QuickWidgets
    Qt6::Gui
)

qt_add_qml_module(${PROJECT_NAME}
    URI settings
    VERSION 1.0
    QML_FILES
        qml/settings.qml
        qml/SettingsCard.qml
        qml/LabelSmall.qml
        qml/ColorRow.qml
        qml/ValueBadge.qml
        qml/InfoRow.qml
        qml/PrimaryButton.qml
        qml/SliderCustom.qml
        qml/DoubleSwitcher.qml
        qml/CustomButton.qml
        qml/SetButton.qml
)