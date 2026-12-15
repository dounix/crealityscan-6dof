cmake_minimum_required(VERSION 3.20)
project(crealityscan_6dof CXX RC)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT WIN32)
  message(FATAL_ERROR "Use the MinGW-w64 cross toolchain (cmake/mingw-w64.cmake).")
endif()

add_compile_definitions(
  UNICODE
  _UNICODE
  WIN32_LEAN_AND_MEAN
  NOMINMAX
  _WIN32_WINNT=0x0A00
  WINVER=0x0A00
)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wno-unused-parameter -O2")

set(COMMON_SRC
  src/common/log.cpp
  src/common/win_util.cpp
)

# ---------------------------------------------------------------------------
# Injected 6DOF NavLib bridge DLL
# ---------------------------------------------------------------------------
add_library(crealityscan_6dof SHARED
  src/dll_main.cpp
  src/unity_camera_math.cpp
  src/unity_bridge.cpp
  src/navlib_controller.cpp
  ${COMMON_SRC}
)
target_include_directories(crealityscan_6dof PRIVATE src)
target_link_libraries(crealityscan_6dof PRIVATE
  user32
  advapi32
)
target_link_options(crealityscan_6dof PRIVATE
  -static
  -static-libgcc
  -static-libstdc++
  -Wl,--enable-stdcall-fixup
)
set_target_properties(crealityscan_6dof PROPERTIES
  PREFIX ""
  OUTPUT_NAME "crealityscan_6dof"
)

# ---------------------------------------------------------------------------
# Injector / lifecycle loader
# ---------------------------------------------------------------------------
add_executable(crealityscan_loader
  src/loader/loader.cpp
  src/loader/app.rc
  ${COMMON_SRC}
)
target_include_directories(crealityscan_loader PRIVATE src)
target_link_libraries(crealityscan_loader PRIVATE advapi32 user32)
target_link_options(crealityscan_loader PRIVATE
  -municode
  -static
  -static-libgcc
  -static-libstdc++
)
set_target_properties(crealityscan_loader PROPERTIES
  OUTPUT_NAME "crealityscan_6dof"
)

# ---------------------------------------------------------------------------
# Copy default config next to build outputs
# ---------------------------------------------------------------------------
add_custom_command(TARGET crealityscan_6dof POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/config/crealityscan_6dof.ini"
    "$<TARGET_FILE_DIR:crealityscan_6dof>/crealityscan_6dof.ini"
)
