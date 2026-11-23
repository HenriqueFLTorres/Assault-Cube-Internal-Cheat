@echo off
rem Builds ac_internal.dll as 32-bit (x86) using MSVC.
rem Usage: build.bat          - release build
rem        build.bat debug    - debug build (no optimisation, debug symbols)
rem        build.bat clean    - delete the build folder
setlocal

set "ROOT=%~dp0"
set "OUT=%ROOT%build"

if /i "%~1"=="clean" (
  if exist "%OUT%" rmdir /s /q "%OUT%"
  echo Cleaned.
  exit /b 0
)

rem --- Locate Visual Studio via vswhere ---
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
  echo [ERROR] vswhere.exe not found. Is Visual Studio installed?
  exit /b 1
)
for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR (
  echo [ERROR] No Visual Studio install with C++ tools found.
  exit /b 1
)

rem --- Set up 32-bit compiler environment ---
rem (vcvars calls vswhere internally and expects it on PATH)
set "PATH=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer;%PATH%"
call "%VSDIR%\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 (
  echo [ERROR] Failed to initialise x86 build environment.
  exit /b 1
)

if /i "%~1"=="debug" (
  set "CFLAGS=/Od /Zi /MTd /DDEBUG"
  set "LFLAGS=/DEBUG"
  set "OUT=%OUT%\debug"
  echo Building DEBUG ^(x86^)...
) else (
  set "CFLAGS=/O2 /MT /DNDEBUG"
  set "LFLAGS="
  set "OUT=%OUT%\release"
  echo Building RELEASE ^(x86^)...
)

set "OBJ=%OUT%\obj"
if not exist "%OBJ%" mkdir "%OBJ%"
del /q "%OBJ%\*.obj" 2>nul

call :compile_db

set "IMGUI=%ROOT%vendor\imgui"
set "COMMON=/nologo /c %CFLAGS% /std:c++20 /EHsc /DNOMINMAX /Fo"%OBJ%\\" /Fd"%OBJ%\\""

rem --- Third-party code (warnings off) ---
cl %COMMON% /W0 /I"%IMGUI%" "%IMGUI%\*.cpp" ^
   "%IMGUI%\backends\imgui_impl_win32.cpp" "%IMGUI%\backends\imgui_impl_dx9.cpp"
if errorlevel 1 goto :failed

rem --- Our code (src and all subfolders) ---
set "SRCS="
for /r "%ROOT%src" %%f in (*.cpp) do call :add_src "%%f"
cl %COMMON% /W4 /I"%ROOT%src" /I"%IMGUI%" /I"%IMGUI%\backends" %SRCS%
if errorlevel 1 goto :failed

link /nologo /DLL /OUT:"%OUT%\ac_internal.dll" %LFLAGS% "%OBJ%\*.obj" ^
     d3d9.lib dwmapi.lib user32.lib
if errorlevel 1 goto :failed

echo.
echo [OK] %OUT%\ac_internal.dll
exit /b 0

rem --- build\compile_commands.json for clangd (editor code analysis) ---
:compile_db
set "R=%ROOT:~0,-1%"
set "R=%R:\=/%"
set "DB=%ROOT%build\compile_commands.json"
set "SEP= "
> "%DB%" echo [
for /r "%ROOT%src" %%f in (*.cpp) do call :compile_db_entry "%%f"
>> "%DB%" echo ]
exit /b 0

:compile_db_entry
set "F=%~1"
set "F=%F:\=/%"
>> "%DB%" echo %SEP%{"directory": "%R%", "file": "%F%", "arguments": ["clang++", "--target=i686-pc-windows-msvc", "-std=c++20", "-DNOMINMAX", "-D_CRT_USE_BUILTIN_OFFSETOF", "-I%R%/src", "-I%R%/vendor/imgui", "-I%R%/vendor/imgui/backends", "-c", "%F%"]}
set "SEP=,"
exit /b 0

:add_src
set SRCS=%SRCS% "%~1"
exit /b 0

:failed
echo.
echo [FAILED] Build failed.
exit /b 1
