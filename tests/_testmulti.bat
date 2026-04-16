@echo off
rem _testmulti.bat
rem Copyright 2026 by Christopher Heng. All rights reserved.

rem Test multiple files/wildcard with/without -c
rem Do not run this file directly. Run runtests.bat instead.

setlocal

if "%TEST_FAILS_LOG%" == "" goto DontRunDirectly

rem test with -c
set CMD_TO_TEST=..\touch -c -d "2023-03-04 04:31:00Z" temp\empty.txt temp\no-such-file.txt temp\r*.txt
%CMD_TO_TEST%
if errorlevel 1 goto FailedTest
if exist temp\no-such-file.txt goto FailedTest
echo PASSED: %CMD_TO_TEST%

rem test without -c
set CMD_TO_TEST=..\touch -d "2023-03-04 04:31:00Z" temp\empty.txt temp\created.txt temp\r*.txt
%CMD_TO_TEST%
if errorlevel 1 goto FailedTest
if not exist temp\created.txt goto FailedTest
echo PASSED: %CMD_TO_TEST%
del temp\created.txt > nul 2>&1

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
