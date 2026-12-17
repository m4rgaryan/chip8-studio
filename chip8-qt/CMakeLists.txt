cmake_minimum_required(VERSION 3.16)
find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

add_executable(chip8-qt
    include/MainWindow.h
    include/EmulatorController.h
    include/FramebufferWidget.h
    include/RegisterModel.h
    include/MemoryModel.h

    src/main.cpp
    src/MainWindow.cpp
    src/EmulatorController.cpp
    src/FramebufferWidget.cpp
    src/RegisterModel.cpp
    src/MemoryModel.cpp
    resources.qrc

)

target_include_directories(chip8-qt PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(chip8-qt PRIVATE
    chip8-emulator
    Qt6::Widgets
    Qt6::Multimedia
)
