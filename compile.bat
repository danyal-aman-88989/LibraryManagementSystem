@echo off
REM ============================================================================
REM Library Management System - GUI Version - Windows Build Script
REM ============================================================================

echo.
echo ╔════════════════════════════════════════════════════════════════════════╗
echo ║  Library Management System - GUI Version Build                        ║
echo ╚════════════════════════════════════════════════════════════════════════╝
echo.

REM Check if g++ is installed
where g++ >nul 2>nul
if %errorlevel% neq 0 (
    echo ❌ ERROR: g++ compiler not found!
    echo Please install MinGW-w64 and add to PATH
    pause
    exit /b 1
)

echo [1/4] Checking dependencies...

REM Check if GLFW is installed
if not exist "external\glfw" (
    echo ❌ ERROR: GLFW not found in external\glfw\
    echo Please download GLFW and extract to external\glfw\
    pause
    exit /b 1
)

if not exist "external\imgui" (
    echo ❌ ERROR: Dear ImGui not found in external\imgui\
    echo Please download Dear ImGui and extract to external\imgui\
    pause
    exit /b 1
)

if not exist "external\glad" (
    echo ❌ ERROR: GLAD not found in external\glad\
    echo Please generate GLAD files and place in external\glad\
    pause
    exit /b 1
)

echo ✅ Dependencies found!
echo.

echo [2/4] Compiling source files...
echo.

REM Compile business logic
echo   [1/8] Compiling BST.cpp...
g++ -std=gnu++11 -I include -I external/imgui -I external/glad/include -c src/BST.cpp -o obj/BST.o
if %errorlevel% neq 0 goto :error

echo   [2/8] Compiling Student.cpp...
g++ -std=gnu++11 -I include -I external/imgui -I external/glad/include -c src/Student.cpp -o obj/Student.o
if %errorlevel% neq 0 goto :error

echo   [3/8] Compiling RequestQueue.cpp...
g++ -std=gnu++11 -I include -I external/imgui -I external/glad/include -c src/RequestQueue.cpp -o obj/RequestQueue.o
if %errorlevel% neq 0 goto :error

echo   [4/8] Compiling Transaction.cpp...
g++ -std=gnu++11 -I include -I external/imgui -I external/glad/include -c src/Transaction.cpp -o obj/Transaction.o
if %errorlevel% neq 0 goto :error

echo   [5/8] Compiling GUIManager.cpp...
g++ -std=gnu++11 -I include -I external/imgui -I external/imgui/backends -I external/glad/include -c src/GUIManager.cpp -o obj/GUIManager.o
if %errorlevel% neq 0 goto :error

echo   [6/8] Compiling Dear ImGui...
g++ -std=gnu++11 -I external/imgui -I external/glad/include -I external/glfw/include -c external/imgui/imgui.cpp -o obj/imgui.o
g++ -std=gnu++11 -I external/imgui -I external/glad/include -I external/glfw/include -c external/imgui/imgui_draw.cpp -o obj/imgui_draw.o
g++ -std=gnu++11 -I external/imgui -I external/glad/include -I external/glfw/include -c external/imgui/imgui_tables.cpp -o obj/imgui_tables.o
g++ -std=gnu++11 -I external/imgui -I external/glad/include -I external/glfw/include -c external/imgui/imgui_widgets.cpp -o obj/imgui_widgets.o
g++ -std=gnu++11 -I external/imgui -I external/imgui/backends -I external/glad/include -I external/glfw/include -c external/imgui/backends/imgui_impl_glfw.cpp -o obj/imgui_impl_glfw.o
g++ -std=gnu++11 -I external/imgui -I external/imgui/backends -I external/glad/include -I external/glfw/include -c external/imgui/backends/imgui_impl_opengl3.cpp -o obj/imgui_impl_opengl3.o
if %errorlevel% neq 0 goto :error

echo   [7/8] Compiling GLAD...
g++ -std=gnu++11 -I external/glad/include -c external/glad/src/glad.c -o obj/glad.o
if %errorlevel% neq 0 goto :error

echo   [8/8] Compiling main.cpp...
g++ -std=gnu++11 -I include -I external/imgui -I external/imgui/backends -I external/glad/include -I external/glfw/include -c main.cpp -o obj/main.o
if %errorlevel% neq 0 goto :error

echo.
echo [3/4] Linking...

g++ obj/main.o obj/BST.o obj/Student.o obj/RequestQueue.o obj/Transaction.o obj/GUIManager.o obj/imgui.o obj/imgui_draw.o obj/imgui_tables.o obj/imgui_widgets.o obj/imgui_impl_glfw.o obj/imgui_impl_opengl3.o obj/glad.o -o LibrarySystem-GUI.exe -L external/glfw/lib-mingw-w64 -lglfw3 -lopengl32 -lgdi32
if %errorlevel% neq 0 goto :error

echo.
echo [4/4] Build complete!
echo.
echo ╔════════════════════════════════════════════════════════════════════════╗
echo ║                    ✅ BUILD SUCCESSFUL!                               ║
echo ╠════════════════════════════════════════════════════════════════════════╣
echo ║  Executable: LibrarySystem-GUI.exe                                     ║
echo ║                                                                        ║
echo ║  To run:                                                               ║
echo ║    1. Double-click LibrarySystem-GUI.exe                               ║
echo ║    2. Or run: LibrarySystem-GUI.exe                                    ║
echo ║                                                                        ║
echo ╚════════════════════════════════════════════════════════════════════════╝
echo.

set /p RUN="Run the program now? (y/n): "
if /i "%RUN%"=="y" (
    echo.
    echo Starting Library Management System GUI...
    echo.
    LibrarySystem-GUI.exe
)

goto :end

:error
echo.
echo ❌ BUILD FAILED!
echo Check error messages above.
pause
exit /b 1

:end
pause