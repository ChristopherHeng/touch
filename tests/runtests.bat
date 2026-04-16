@echo off
rem runtests.bat
rem Copyright 2026 by Christopher Heng. All rights reserved.
rem - Run Tests for Windows

rem Usage: runtests all
rem The required "all" parameter is so that I won't accidentally run this
rem batch file by selecting Open in the right click context menu instead of Edit.

rem Requirements:
rem 1. This batch file requires CMD.EXE from a modern version of Windows,
rem since it uses things like "setlocal", the substitution of "for" variable
rem references, etc.
rem 2. GNU diff is required.

setlocal

set TEST_FAILS_LOG=temp\test-fails-log.txt

rem Make sure that diff is available
where /Q diff
if "%ERRORLEVEL%" NEQ "0" goto NeedDiff

if not exist ..\touch.exe goto MustBuildFirst
if not exist ..\print_file_times.exe goto MustBuildTools

if "%1" == "all" goto StartTests
goto ShowUsage

:StartTests
rem Init the error log
if exist %TEST_FAILS_LOG% move %TEST_FAILS_LOG% %TEST_FAILS_LOG%.bak

rem Remove any leftover debris from previous tests
del temp\empty.bat > nul 2>&1

rem Test creation of non-existent file
set CMD_TO_TEST=..\touch temp\empty.txt
call _test01.bat

rem Test -d with local time, without milliseconds
set CMD_TO_TEST=..\touch -d "2026-02-14 13:55:20" temp\empty.txt
call _test01.bat d-local.txt --localtime

rem Test -d with UTC time, without milliseconds
set CMD_TO_TEST=..\touch -d "2025-12-25T06:05:15Z" temp\empty.txt
call _test01.bat d-utc.txt

rem Test -d with UTC time with more than 3-digit milliseconds
set CMD_TO_TEST=..\touch -d "2024-04-02 17:25:33.465021Z" temp\empty.txt
call _test01.bat d-utc-m.txt

rem Test -d with UTC time with 3-digit milliseconds and comma as decimal point
set CMD_TO_TEST=..\touch -d "2023-05-08 15:10:13,301Z" temp\empty.txt
call _test01.bat d-utc-3m.txt

rem Test -d with UTC time with 2-digit milliseconds
set CMD_TO_TEST=..\touch -d "2022-06-12 16:11:07.25Z" temp\empty.txt
call _test01.bat d-utc-2m.txt

rem Test -d with UTC time with 1-digit milliseconds
set CMD_TO_TEST=..\touch -d "2021-07-13 03:18:55.9Z" temp\empty.txt
call _test01.bat d-utc-1m.txt

rem Test -d with UTC time with decimal pt but no milliseconds
set CMD_TO_TEST=..\touch -d "2019-11-09 15:20:28.Z" temp\empty.txt
call _test01.bat d-utc-decpt.txt

rem Test -d -m
set CMD_TO_TEST=..\touch -d "2025-11-12T08:00:47Z" -m temp\empty.txt
call _test01.bat d-utc-mtime.txt

rem Test -d -a
set CMD_TO_TEST=..\touch -d "2020-01-07 06:15:01Z" -a temp\empty.txt
call _test01.bat d-utc-atime.txt

rem Test -t MMDDhhmm
set CMD_TO_TEST=..\touch -t 01010455 temp\empty.txt
call _test01.bat t-min.txt --localtime

rem Test -t YYMMDDhhmm
set CMD_TO_TEST=..\touch -t 1905101105 temp\empty.txt
call _test01.bat t-year.txt --localtime

rem Test -t CCYYMMDDhhmm
set CMD_TO_TEST=..\touch -t 201106301235 temp\empty.txt
call _test01.bat t-cent.txt --localtime

rem Test -t MMDDhhmm.ss
set CMD_TO_TEST=..\touch -t 01031800.05 temp\empty.txt
call _test01.bat t-sec.txt --localtime

rem Test -t CCYYMMDDhhmm.ss
set CMD_TO_TEST=..\touch -t 199908302100.16 temp\empty.txt
call _test01.bat t-all.txt --localtime

rem Test -r
..\touch -d "2001-03-15 14:01:25Z" temp\reference.txt
set CMD_TO_TEST=..\touch -r temp\reference.txt temp\empty.txt
call _test01.bat ref-both.txt

rem Test -r -m
..\touch -d "2002-04-17 15:02:00Z" temp\reference.txt
set CMD_TO_TEST=..\touch -r temp\reference.txt -m temp\empty.txt
call _test01.bat ref-mtime.txt

rem Test -r -a
..\touch -d "2003-05-20 16:03:49Z" temp\reference.txt
set CMD_TO_TEST=..\touch -r temp\reference.txt -a temp\empty.txt
call _test01.bat ref-atime.txt

rem Test -t YYMMDDhhmm.ss with symlink target
powershell Start-Process cmd -ArgumentList "/c","mklink","%~dp0\temp\symfilelink.txt","%~dp0\temp\empty.txt" -Verb RunAs -Wait
set CMD_TO_TEST=..\touch -t 2206121857.12 temp\symfilelink.txt
call _test01.bat sym-deref.txt --localtime

rem Test -d -h with symlink target
set CMD_TO_TEST=..\touch -d 1999-11-30T23:50:19Z -h temp\symfilelink.txt
set FILE_TO_TEST=temp\symfilelink.txt
call _test01.bat sym-noderef.txt --no-dereference
set FILE_TO_TEST=

rem Test multiple files/wildcard with/without -c
call _testmulti.bat

rem It's not possible to test with a valid leap second date
rem since the last date was 31 Dec 2016, which is prior to
rem the introduction of leap second support in Windows, and
rem Windows did not track leap seconds previously. As at the
rem date this was written, April 2026, there has been no new
rem leap seconds.
rem
rem NOT DONE: Test with valid leap second date with -d (utc)
rem NOT DONE: Test with valid leap second date with -t

rem Test with invalid leap second date with -d (utc)
set CMD_TO_TEST=..\touch -d "2025-12-31 23:59:60Z" temp\empty.txt
call _test01.bat ls-inval-d-utc.txt

rem Test with invalid leap second date with -d (local)
set CMD_TO_TEST=..\touch -d "2025-06-30 23:59:60" temp\empty.txt
call _test01.bat ls-inval-d-loc.txt --localtime

rem Test with invalid leap second date with -t
set CMD_TO_TEST=..\touch -t 2505052359.60 temp\empty.txt
call _test01.bat ls-inval-t.txt --localtime

rem Check if any of the tests failed.
if exist %TEST_FAILS_LOG% goto FailedTest
echo All tests PASSED.
del temp\empty.txt temp\reference.txt > nul 2>&1
del temp\symfilelink.txt > nul 2>&1
goto SuccessExit

:FailedTest
echo *** One or more tests FAILED. See %TEST_FAILS_LOG%
goto FailedExit

:NeedDiff
echo This script requires diff (from GNU diffutils).
goto FailedExit

:MustBuildFirst
echo Build touch.exe before running this script.
goto FailedExit

:MustBuildTools
echo print_file_times.exe must first be built, eg with nmake -f makefile.vs print_file_times.exe
goto FailedExit

:ShowUsage
echo Usage: runtests all
goto FailedExit

:FailedExit
endlocal
exit 1

:SuccessExit
endlocal
exit 0
