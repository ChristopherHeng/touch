@echo off
rem _test01.bat
rem Copyright 2026 by Christopher Heng. All rights reserved.

rem Do not run this file directly. Run runtests.bat instead.

setlocal

if "%TEST_FAILS_LOG%" == "" goto DontRunDirectly
if not "%FILE_TO_TEST%" == "" goto CheckWhichTest
set FILE_TO_TEST=temp\empty.txt

:CheckWhichTest
if not "%1" == "" goto StandardTest


rem Test touch non-existent file
%CMD_TO_TEST%
if not exist %FILE_TO_TEST% goto FailedTest
echo PASSED: %CMD_TO_TEST%
goto EndScript

:StandardTest
%CMD_TO_TEST%
..\print_file_times %2 %FILE_TO_TEST% > temp\%1 2>&1
diff expected\%1 temp\%1
if errorlevel 1 goto FailedTest
echo PASSED: %CMD_TO_TEST%
del temp\%1 > nul 2>&1

goto EndScript

:DontRunDirectly
echo Do not run this script directly. Use runtests.bat.
goto EndScript

:FailedTest
echo FAILED: %CMD_TO_TEST%
>> %TEST_FAILS_LOG% echo FAILED: %CMD_TO_TEST%
goto EndScript

:EndScript
endlocal
