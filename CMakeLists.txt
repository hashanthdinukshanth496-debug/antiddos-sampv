cmake_minimum_required(VERSION 3.16)

project(AndiDDos-SA-MP LANGUAGES C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(OUTPUT_NAME "antiddos-samp")

# --------------------------------------------------------------------
# Sources
# --------------------------------------------------------------------

set(VENDOR_SOURCES
    ${CMAKE_SOURCE_DIR}/amxplugin.cpp
    ${CMAKE_SOURCE_DIR}/sampgdk.c
)

set(PLUGIN_SOURCES
    src/main.cpp
    src/plugin_globals.cpp

    src/util/fnv_hash.cpp

    src/crypto/sha256.cpp

    src/security/secure_random.cpp
    src/security/security_code.cpp

    src/whitelist/ip_whitelist.cpp

    src/hooking/detour.cpp
    src/hooking/pattern_scan.cpp

    src/net/packet_filter.cpp
)

add_library(${OUTPUT_NAME} SHARED
    ${VENDOR_SOURCES}
    ${PLUGIN_SOURCES}
)

# --------------------------------------------------------------------
# Include Directories
# --------------------------------------------------------------------

target_include_directories(${OUTPUT_NAME}
PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/amx
    ${CMAKE_SOURCE_DIR}/src
)

# --------------------------------------------------------------------
# Defines
# --------------------------------------------------------------------

target_compile_definitions(${OUTPUT_NAME}
PRIVATE
    NDEBUG
    RELEASE

    ANTIDDOS_SAMP_EXPORTS

    SAMPGDK_AMALGAMATION
    SAMPGDK_STATIC
)

# --------------------------------------------------------------------
# Windows
# --------------------------------------------------------------------

if(WIN32)

    target_compile_definitions(${OUTPUT_NAME}
    PRIVATE
        WIN32
        _WIN32
        SAMPGDK_WINDOWS
    )

    target_link_libraries(${OUTPUT_NAME}
    PRIVATE
        ws2_32
        psapi
        bcrypt
    )

    target_sources(${OUTPUT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/main.def
    )

    set_target_properties(${OUTPUT_NAME}
    PROPERTIES
        PREFIX ""
        SUFFIX ".dll"
    )

# --------------------------------------------------------------------
# Linux
# --------------------------------------------------------------------

else()

    target_compile_definitions(${OUTPUT_NAME}
    PRIVATE
        LINUX
        _LINUX
        __LINUX__
        SAMPGDK_LINUX
    )

    target_link_libraries(${OUTPUT_NAME}
    PRIVATE
        rt
        pthread
    )

    set_target_properties(${OUTPUT_NAME}
    PROPERTIES
        PREFIX ""
        SUFFIX ".so"
    )

endif()

# --------------------------------------------------------------------
# Compiler Options
# --------------------------------------------------------------------

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")

    target_compile_options(${OUTPUT_NAME}
    PRIVATE

        $<$<COMPILE_LANGUAGE:C>:
            -O3
        >

        $<$<COMPILE_LANGUAGE:CXX>:
            -O3
        >

        -fshort-wchar
        -mfpmath=sse
        -msse2
    )

    if(NOT MINGW)

        target_compile_options(${OUTPUT_NAME}
        PRIVATE
            -m32
        )

        target_link_options(${OUTPUT_NAME}
        PRIVATE
            -m32
        )

    endif()

endif()

set_target_properties(${OUTPUT_NAME}
PROPERTIES
    OUTPUT_NAME ${OUTPUT_NAME}
)