cmake_minimum_required(VERSION 3.16)

project(ufedm-dev
    VERSION 1.0.0
    LANGUAGES C
)

set(LINUX_MTD_SOURCES linux-proxy-mtd/dev.c)

if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    set(EXTENDED_SOURCES ${LINUX_MTD_SOURCES})
else()
    set(EXTENDED_SOURCES "")
endif()

# Build static library
add_library(ufedm-dev STATIC
    ufedm_proxy_dev.c
    emulated-proxy-mtd/dev.c
    emulated-proxy-mtd/bitmap.c
    emulated-proxy-mtd/bits_array.c
    emulated-proxy-mtd/sync_queue.c

    ${EXTENDED_SOURCES}
)

target_include_directories(ufedm-dev PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Require C11
target_compile_features(ufedm-dev PUBLIC c_std_11)

# Have an install directive, for users that might need it...
install(TARGETS ufedm-dev
    ARCHIVE DESTINATION lib
)

install(DIRECTORY wrappers/
    DESTINATION include/wrappers
    FILES_MATCHING PATTERN "*.h"
)

install(DIRECTORY emulated-proxy-mtd/
    DESTINATION include/emulated-proxy-mtd
    FILES_MATCHING PATTERN "*.h"
)

install(DIRECTORY linux-proxy-mtd/
    DESTINATION include/linux-proxy-mtd
    FILES_MATCHING PATTERN "*.h"
)

install(FILES
    ufedm_proxy_dev.h
    ufedm_proxy_dev_types.h
    DESTINATION include
)
