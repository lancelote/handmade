@echo off

set SOURCE_DIR=%~dp0
set BUILD_DIR=%SOURCE_DIR%..\build

set CF=/WX                        &:: warnings are errors
set CF=%CF% /W4                   &:: warning level
set CF=%CF% -wd4201               &:: nameless structs are OK
set CF=%CF% -wd4100               &:: unused parameters are OK
set CF=%CF% -wd4189               &:: unused varialbes are OK
set CF=%CF% /Od                   &:: turn off code optimizing
set CF=%CF% /Oi                   &:: compiler intrinsics
set CF=%CF% /GR-                  &:: disable runtime type information
set CF=%CF% /EHa-                 &:: disable exception handling
set CF=%CF% /MT                   &:: use the static library
set CF=%CF% /Gm-                  &:: disable incremental re-building
set CF=%CF% /Fmwin32_handmade.map &:: create a map file of stuff bundled in the executable
set CF=%CF% /DHANDMADE_INTERNAL=1
set CF=%CF% /DHANDMADE_SLOW=1
set CF=%CF% /nologo
set CF=%CF% /FC                   &:: print full path in diagnostic
set CF=%CF% /Z7                   &:: debug info

set LF=/subsystem:windows,5.2     &:: compatibility with Windows XP
set LF=%LF% /opt:ref              &:: don't put needless stuff in the executable

if not exist %BUILD_DIR% mkdir %BUILD_DIR%
pushd %BUILD_DIR%
cl %CF% %SOURCE_DIR%win32_handmade.c /link %LF% user32.lib Gdi32.lib
popd
