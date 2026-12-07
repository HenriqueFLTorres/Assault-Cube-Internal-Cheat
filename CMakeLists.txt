cmake_minimum_required(VERSION 3.15)
project(ac_internal CXX)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
  message(FATAL_ERROR
    "ac_internal must be built as 32-bit (x86).\n"
    "  MSVC:   cmake -B build -A Win32\n"
    "  MinGW:  use the MSYS2 MINGW32 shell (mingw-w64-i686-gcc)")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_definitions(NOMINMAX)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/vendor/imgui)
add_library(imgui STATIC
  ${IMGUI_DIR}/imgui.cpp
  ${IMGUI_DIR}/imgui_draw.cpp
  ${IMGUI_DIR}/imgui_tables.cpp
  ${IMGUI_DIR}/imgui_widgets.cpp
  ${IMGUI_DIR}/backends/imgui_impl_win32.cpp
  ${IMGUI_DIR}/backends/imgui_impl_dx9.cpp)
target_include_directories(imgui PUBLIC ${IMGUI_DIR} ${IMGUI_DIR}/backends)
target_link_libraries(imgui PUBLIC d3d9)

add_library(ac_internal SHARED
  src/main.cpp
  src/overlay.cpp src/overlay.h
  src/gui.cpp src/gui.h
  src/menu.cpp src/menu.h
  src/features/esp/esp.cpp src/features/esp/esp.h
  src/features/aimbot/aimbot.cpp src/features/aimbot/aimbot.h
  src/features/rapid_fire/rapid_fire.cpp src/features/rapid_fire/rapid_fire.h
  src/features/no_recoil/no_recoil.cpp src/features/no_recoil/no_recoil.h
  src/features/no_spread/no_spread.cpp src/features/no_spread/no_spread.h
  src/features/triggerbot/triggerbot.cpp src/features/triggerbot/triggerbot.h
  src/features/fullbright/fullbright.cpp src/features/fullbright/fullbright.h
  src/features/radar/radar.cpp src/features/radar/radar.h
  src/features/line_esp/line_esp.cpp src/features/line_esp/line_esp.h
  src/patch.h
  src/game.cpp src/game.h
  src/math_utils.h
  src/render_utils.cpp src/render_utils.h
  src/structs.cpp src/structs.h)
target_include_directories(ac_internal PRIVATE src)
target_link_libraries(ac_internal PRIVATE imgui dwmapi user32)

if(MSVC)
  target_compile_options(ac_internal PRIVATE /W4)
else()
  target_compile_options(ac_internal PRIVATE -Wall -Wextra)
  target_link_options(ac_internal PRIVATE -static)
  set_target_properties(ac_internal PROPERTIES PREFIX "")
endif()
