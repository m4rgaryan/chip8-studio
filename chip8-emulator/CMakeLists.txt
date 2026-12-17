file(GLOB CHIP8_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/headers/instructions/*.h"
)

file(GLOB CHIP8_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/instructions/*.c"
)

add_library(chip8-emulator STATIC
    src/handlers.c
    src/instructions_registry.c
    headers/instructions_registry.h
    headers/handlers.h
    headers/core.h
    ${CHIP8_SOURCES}
    ${CHIP8_HEADERS}
)

target_include_directories(chip8-emulator PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/headers"
)