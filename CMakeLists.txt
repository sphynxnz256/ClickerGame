cmake_minimum_required(VERSION 3.28)
project(ClickerGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Download and build SFML from source on the first configure.
# It's built as static libraries so the game doesn't need the SFML DLLs.
include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM
)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
# The game uses neither module; turn Audio back on when sound is added.
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(SFML)

add_executable(ClickerGame
    src/main.cpp
    src/core/Game.cpp
    src/core/Level.cpp
    src/core/RNG.cpp
    src/entities/Coin.cpp
    src/rules/BossTimer.cpp
    src/rules/Combat.cpp
    src/rules/Spawning.cpp
    src/rules/Upgrades.cpp
    src/view/BossCountdownView.cpp
    src/view/Button.cpp
    src/view/ButtonGroup.cpp
    src/view/DeathAnimation.cpp
    src/view/EnemyView.cpp
    src/view/GamesScreenView.cpp
    src/view/HpBarView.cpp
    src/view/HudView.cpp
    src/view/MenuTheme.cpp
    src/view/NumberFormat.cpp
    src/view/RoundedRectangleShape.cpp
    src/view/SmokeAnimation.cpp
    src/view/TextureCache.cpp
    src/view/TitleScreenView.cpp
)

target_precompile_headers(ClickerGame PRIVATE src/stdafx.h)
if(MSVC)
    target_compile_options(ClickerGame PRIVATE /W3 /sdl)
endif()
target_include_directories(ClickerGame PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(ClickerGame PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)

# Copy the game assets next to the executable so it runs on its own.
add_custom_command(TARGET ClickerGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:ClickerGame>
)
