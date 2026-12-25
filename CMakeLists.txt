cmake_minimum_required(VERSION 3.16)
project(BibleFullSearch VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(Threads REQUIRED)

if(APPLE)
    # Frozen macOS build path — completely isolated from Ubuntu/Linux changes
    set(PLATFORM_FONT_ZOOM_SRC src/tui/font_zoom_macos.cpp)
    set(PLATFORM_COMPILE_DEFS BIBLE_PLATFORM_MACOS=1)
else()
    # Separate Ubuntu / Linux build path
    set(PLATFORM_FONT_ZOOM_SRC src/tui/font_zoom_linux.cpp)
    set(PLATFORM_COMPILE_DEFS BIBLE_PLATFORM_LINUX=1)
endif()

add_library(bible_core STATIC
    src/data/bible_lang_data.cpp
    src/text/utf8.cpp
    src/text/word_wrap.cpp
    src/state/app_state.cpp
    src/search/ru_stemmer.cpp
    src/search/search_engine.cpp
    src/tui/terminal.cpp
    ${PLATFORM_FONT_ZOOM_SRC}
    src/tui/input.cpp
    src/tui/app.cpp
)
target_include_directories(bible_core PUBLIC src)
target_compile_definitions(bible_core PUBLIC ${PLATFORM_COMPILE_DEFS})
target_link_libraries(bible_core PUBLIC Threads::Threads)

add_executable(bible_search
    src/main.cpp
)
target_link_libraries(bible_search PRIVATE bible_core)

enable_testing()

add_executable(test_core
    tests/test_core.cpp
)
target_link_libraries(test_core PRIVATE bible_core)
add_test(NAME core_unit_tests COMMAND test_core)
