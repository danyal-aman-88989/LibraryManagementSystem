cmake_minimum_required(VERSION 3.10)
project(LibraryManagementSystem-GUI)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============================================================================
# Find required packages
# ============================================================================

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

# ============================================================================
# Include directories
# ============================================================================

include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/external/imgui
    ${CMAKE_SOURCE_DIR}/external/glad/include
)

# ============================================================================
# Source files
# ============================================================================

# Your existing business logic
set(BUSINESS_LOGIC_SOURCES
    src/BST.cpp
    src/Student.cpp
    src/RequestQueue.cpp
    src/Transaction.cpp
)

# GUI layer
set(GUI_SOURCES
    src/GUIManager.cpp
)

# Dear ImGui library
set(IMGUI_SOURCES
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_widgets.cpp
    external/imgui/imgui_impl_glfw.cpp
    external/imgui/imgui_impl_opengl3.cpp
)

# GLAD (OpenGL loader)
set(GLAD_SOURCES
    external/glad/src/glad.c
)

# Main program
set(MAIN_SOURCE
    main.cpp
)

# ============================================================================
# Create executable
# ============================================================================

add_executable(LibrarySystem-GUI
    ${MAIN_SOURCE}
    ${BUSINESS_LOGIC_SOURCES}
    ${GUI_SOURCES}
    ${IMGUI_SOURCES}
    ${GLAD_SOURCES}
)

# ============================================================================
# Link libraries
# ============================================================================

target_link_libraries(LibrarySystem-GUI
    OpenGL::GL
    glfw
)

# ============================================================================
# Platform-specific settings
# ============================================================================

if(WIN32)
    # Windows-specific
    target_link_libraries(LibrarySystem-GUI
        gdi32
    )
elseif(UNIX AND NOT APPLE)
    # Linux-specific
    target_link_libraries(LibrarySystem-GUI
        dl
        pthread
    )
elseif(APPLE)
    # macOS-specific
    target_link_libraries(LibrarySystem-GUI
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
    )
endif()

# ============================================================================
# Installation
# ============================================================================

install(TARGETS LibrarySystem-GUI
    RUNTIME DESTINATION bin
)

# Copy data files to build directory
file(COPY ${CMAKE_SOURCE_DIR}/books.txt
    DESTINATION ${CMAKE_BINARY_DIR}
    OPTIONAL
)
file(COPY ${CMAKE_SOURCE_DIR}/students.txt
    DESTINATION ${CMAKE_BINARY_DIR}
    OPTIONAL
)
file(COPY ${CMAKE_SOURCE_DIR}/requests.txt
    DESTINATION ${CMAKE_BINARY_DIR}
    OPTIONAL
)
file(COPY ${CMAKE_SOURCE_DIR}/transactions.txt
    DESTINATION ${CMAKE_BINARY_DIR}
    OPTIONAL
)