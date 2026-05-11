cmake_minimum_required(VERSION 3.10)
project(GitBuddy)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# ============================================================================
# Find Required Packages
# ============================================================================

# ============================================================================
# No external package dependencies required!
# WinHTTP is used for HTTP (built into Windows SDK)
# JSON is handled manually (no nlohmann needed)
# ============================================================================


# ============================================================================
# ImGui Setup
# ============================================================================

set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/imgui")

set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_win32.cpp
    ${IMGUI_DIR}/backends/imgui_impl_dx11.cpp
)

# ============================================================================
# AI Services
# ============================================================================

set(AI_SERVICES_SOURCES
    AI_Services/ApiClient.cpp
    AI_Services/GeminiAI.cpp
    AI_Services/GitChangeAnalyzer.cpp
    AI_Services/AISettings.cpp
    AI_Services/AIIntegrationService.cpp
)

set(CORE_SOURCES
    Core/AppState.cpp
    Core/DatabaseService.cpp
    Core/SecurityScanner.cpp
    Core/AnalyticsService.cpp
    ThirdParty/sqlite/sqlite3.c
)

# ============================================================================
# Main Project Sources
# ============================================================================

set(PROJECT_SOURCES
    GuiMain.cpp
    Views/Layout.cpp
    ${CORE_SOURCES}
)

# ============================================================================
# Create Executable
# ============================================================================

add_executable(GitBuddy 
    ${PROJECT_SOURCES} 
    ${IMGUI_SOURCES}
    ${AI_SERVICES_SOURCES}
)

# ============================================================================
# Include Directories
# ============================================================================

target_include_directories(GitBuddy PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${IMGUI_DIR}"
    "${IMGUI_DIR}/backends"
    "${CMAKE_CURRENT_SOURCE_DIR}/AI_Services"
    "${CMAKE_CURRENT_SOURCE_DIR}/Assets"
    "${CMAKE_CURRENT_SOURCE_DIR}/ThirdParty/sqlite"
)

# If nlohmann_json was found by find_package, link it
# (no longer needed — JSON handled manually)

# ============================================================================
# Link Libraries
# ============================================================================

# Windows/DirectX + WinHTTP (all built into Windows SDK, no install needed)
target_link_libraries(GitBuddy PRIVATE 
    d3d11 
    d3dcompiler 
    dwmapi
    user32
    shell32
    ole32
    winhttp
)

# ============================================================================
# Compiler Flags
# ============================================================================

if(MSVC)
    # Remove the CMake-injected /MDd and replace with /MT (static CRT) for standalone builds
    foreach(flag_var
            CMAKE_CXX_FLAGS CMAKE_CXX_FLAGS_DEBUG CMAKE_CXX_FLAGS_RELEASE
            CMAKE_CXX_FLAGS_MINSIZEREL CMAKE_CXX_FLAGS_RELWITHDEBINFO
            CMAKE_C_FLAGS CMAKE_C_FLAGS_DEBUG CMAKE_C_FLAGS_RELEASE
            CMAKE_C_FLAGS_MINSIZEREL CMAKE_C_FLAGS_RELWITHDEBINFO)
        string(REPLACE "/MDd" "/MTd" ${flag_var} "${${flag_var}}")
        string(REPLACE "/MD"  "/MT"  ${flag_var} "${${flag_var}}")
    endforeach()

    # Compiler flags
    target_compile_options(GitBuddy PRIVATE /W4 /std:c++17)

    # Disable deprecation warnings for Windows API
    target_compile_definitions(GitBuddy PRIVATE
        _CRT_SECURE_NO_WARNINGS
        _WINSOCK_DEPRECATED_NO_WARNINGS
        SQLITE_API=
        SQLITE_OMIT_LOAD_EXTENSION
        SQLITE_THREADSAFE=1
    )

    # Standalone linker flags: no incremental linking, static runtime already handled above
    target_link_options(GitBuddy PRIVATE /INCREMENTAL:NO)
else()
    target_compile_options(GitBuddy PRIVATE -Wall -Wextra -std=c++17)
endif()

# ============================================================================
# Post-build Steps (optional)
# ============================================================================

# Create output directory for generated docs
add_custom_command(TARGET GitBuddy POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_BINARY_DIR}/Generated_Docs"
    COMMENT "Creating Generated_Docs directory"
)

# ============================================================================
# Installation (optional)
# ============================================================================

install(TARGETS GitBuddy RUNTIME DESTINATION bin)

# ============================================================================
# Summary
# ============================================================================

message(STATUS "")
message(STATUS "=== Git Buddy Configuration Summary ===")
message(STATUS "CMake Version: ${CMAKE_VERSION}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "")
message(STATUS "Components:")
message(STATUS "  - ImGui: Included")
message(STATUS "  - DirectX 11: Windows only")
message(STATUS "  - CURL: ${CURL_FOUND}")
message(STATUS "  - nlohmann/json: ${nlohmann_json_FOUND}")
message(STATUS "  - AI Services: Enabled (WinHTTP, no external deps)")
message(STATUS "")
message(STATUS "To build:")
message(STATUS "  mkdir build && cd build")
message(STATUS "  cmake -G \"Ninja\" -DCMAKE_BUILD_TYPE=Release ..")
message(STATUS "  ninja")
message(STATUS "")
message(STATUS "=== Setup Complete ===")
message(STATUS "")