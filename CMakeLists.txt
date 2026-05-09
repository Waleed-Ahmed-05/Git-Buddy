cmake_minimum_required(VERSION 3.10)
project(GitBuddy)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Set the path to the ImGui directory
set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/imgui")

# Include ImGui source files
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_win32.cpp
    ${IMGUI_DIR}/backends/imgui_impl_dx11.cpp
)

# Project sources
set(PROJECT_SOURCES
    GuiMain.cpp
)

add_executable(GitBuddy ${PROJECT_SOURCES} ${IMGUI_SOURCES})

# Include directories
target_include_directories(GitBuddy PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${IMGUI_DIR}"
    "${IMGUI_DIR}/backends"
)

# Link libraries for Windows (DirectX 11)
target_link_libraries(GitBuddy PRIVATE d3d11 d3dcompiler dwmapi)