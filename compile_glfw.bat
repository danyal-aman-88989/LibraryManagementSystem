@echo off
echo Compiling GLFW for 32-bit...

set GCC=g++ -std=gnu++11
set INCLUDES=-I external/glfw/include -I external/glfw/src
set DEFS=-D_GLFW_WIN32
set SRC_DIR=external/glfw/src
set OBJ_DIR=obj

echo Compiling Core...
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/context.c -o %OBJ_DIR%/glfw_context.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/init.c -o %OBJ_DIR%/glfw_init.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/input.c -o %OBJ_DIR%/glfw_input.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/monitor.c -o %OBJ_DIR%/glfw_monitor.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/platform.c -o %OBJ_DIR%/glfw_platform.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/vulkan.c -o %OBJ_DIR%/glfw_vulkan.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/window.c -o %OBJ_DIR%/glfw_window.o

echo Compiling Null Platform...
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/null_init.c -o %OBJ_DIR%/glfw_null_init.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/null_joystick.c -o %OBJ_DIR%/glfw_null_joystick.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/null_monitor.c -o %OBJ_DIR%/glfw_null_monitor.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/null_window.c -o %OBJ_DIR%/glfw_null_window.o

echo Compiling Win32 Platform...
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/win32_init.c -o %OBJ_DIR%/glfw_win32_init.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/win32_joystick.c -o %OBJ_DIR%/glfw_win32_joystick.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/win32_module.c -o %OBJ_DIR%/glfw_win32_module.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/win32_monitor.c -o %OBJ_DIR%/glfw_win32_monitor.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/win32_thread.c -o %OBJ_DIR%/glfw_win32_thread.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/win32_time.c -o %OBJ_DIR%/glfw_win32_time.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/win32_window.c -o %OBJ_DIR%/glfw_win32_window.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/wgl_context.c -o %OBJ_DIR%/glfw_wgl_context.o

echo Compiling Utils...
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/egl_context.c -o %OBJ_DIR%/glfw_egl_context.o
%GCC% %INCLUDES% %DEFS% -c %SRC_DIR%/osmesa_context.c -o %OBJ_DIR%/glfw_osmesa_context.o

echo Creating Library...
ar rcs external/glfw/lib-mingw-32/libglfw3.a %OBJ_DIR%/glfw_*.o

echo Done!
