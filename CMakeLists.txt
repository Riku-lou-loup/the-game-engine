cmake_minimum_required(VERSION 3.26)
project(GameEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(GE_ENABLE_WARNINGS "Enable strict warnings" ON)
option(GE_ENABLE_SANITIZERS "Enable ASan/UBSan in Debug" OFF)
option(GE_BUILD_TESTS "Build test targets" OFF)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(CompilerWarnings)
include(Sanitizers)

find_package(Vulkan REQUIRED)
find_package(glfw3 REQUIRED)

add_library(engine_core
  src/engine/Engine.cpp
  src/platform/Window.cpp
  src/render/Renderer.cpp
  src/render/vulkan/VulkanContext.cpp
)
target_include_directories(engine_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(engine_core PUBLIC Vulkan::Vulkan glfw)

if(GE_ENABLE_WARNINGS)
  ge_set_project_warnings(engine_core)
endif()

if(GE_ENABLE_SANITIZERS)
  ge_enable_sanitizers(engine_core)
endif()

add_executable(engine_editor apps/editor/main.cpp)
target_link_libraries(engine_editor PRIVATE engine_core)
if(GE_ENABLE_WARNINGS)
  ge_set_project_warnings(engine_editor)
endif()
if(GE_ENABLE_SANITIZERS)
  ge_enable_sanitizers(engine_editor)
endif()

add_executable(game_runtime apps/game/main.cpp)
target_link_libraries(game_runtime PRIVATE engine_core)
if(GE_ENABLE_WARNINGS)
  ge_set_project_warnings(game_runtime)
endif()
if(GE_ENABLE_SANITIZERS)
  ge_enable_sanitizers(game_runtime)
endif()
