# makefile.vs for Touch
# Copyright 2026 by Christopher Heng. All rights reserved.

# To compile with Visual Studio:
#	nmake -f makefile.vs all
# To compile with Clang:
#	nmake -f makefile.vs CC=clang-cl all

# To make the binary distribution zip and accompanying SHA512 checksum file
#	nmake -f makefile.vs VERSION=1.0.0 dist
# To make the dist target you will need
#	pandoc - from https://github.com/jgm/pandoc
#	hash - from https://github.com/ChristopherHeng/hash
#	GNU sed
#	tar - the bsdtar version that comes preinstalled with Windows (not GNU tar)

# The following is used for generating the binary distribution zip; override on the nmake command line.
!ifndef VERSION
VERSION = 1.0.0
!endif

# programs
CC = cl
CP = copy
LD = link
RM = del
	
# flags
CFLAGS = /nologo /c /O2 /DNDEBUG /std:c17 /MT /utf-8 /Wall /WX /I"$(LIBDIR)\\" /I"$(MAKEDIR)\\" /Fo"$(BINDIR)\\"
	# /nologo - don't display sign-on banner
	# /c - compile only
	# /O2 - creates fast code; short for /Og /Oi /Ot /Oy /Ob2 /GF /Gy
	# /D - define macro
	# /std:c17 - support ISO C17
	# /MT - multithreaded exe
	# /utf-8 - set source and execution character sets to UTF-8
	# /Wall - all warnings in /W4 + warnings that are not enabled by default
	# /WX - treat all warnings as errors
	# /I - include directory
	# /Fo - output directory
LDFLAGS = /NOLOGO /INCREMENTAL:NO /WX /OPT:REF /OPT:ICF /DEPENDENTLOADFLAG:0x800 /SUBSYSTEM:CONSOLE setargv.obj
	# for details, see https://docs.microsoft.com/en-us/cpp/build/reference/linker-options?view=msvc-170
	# /OUT - output filename
	# /SUBSYSTEM - type of exe
	# /NOLOGO - don't display sign-on banner
	# /INCREMENTAL:NO - don't include padding and thunks to facilitate incremental linking
	# not specified because the linker should be able to infer from the obj files: /MACHINE:X64 - x64 target
	# /WX - treat linker warnings as errors
	# /OPT:REF - eliminate unreferenced functions and data
	# /OPT:ICF - perform identical COMDAT folding
	# /DEPENDENTLOADFLAG:0x800 - load statically linked imports from the %windows%\system32 directory only
	#   Note that this only works in Windows 10 version 1607 and later. Ignored in earlier versions of Windows.
	#   see documentation at https://learn.microsoft.com/en-us/cpp/build/reference/dependentloadflag?view=msvc-160
	#   and https://devblogs.microsoft.com/oldnewthing/20230328-00/?p=107978
	# setargv.obj - expand wildcards on the command line

# directories
BINDIR = $(MAKEDIR)
LIBDIR = $(MAKEDIR)\lib

# files
DIST_ZIP=touch-$(VERSION)-windows-x86-64.zip
DIST_ZIP_CHECKSUM=$(DIST_ZIP).sha512
TOUCH = touch.exe
OBJS =	add_seconds_to_filetime.obj \
	allow_leap_seconds.obj \
	getopt.obj \
	get_number.obj \
	get_time_from_reference_file.obj \
	parse_args.obj \
	parse_date.obj \
	parse_time.obj \
	process_file.obj \
	set_up_time.obj \
	show_usage.obj \
	touch.obj

# implicit rules
.c{$(BINDIR)}.obj:
	$(CC) @<<
  $(CFLAGS) $<
<<

# targets
all: $(TOUCH)

test: $(TOUCH) print_file_times.exe
	cd tests
	runtests all

dist: $(DIST_ZIP) $(DIST_ZIP_CHECKSUM)

clean:
	$(RM) $(OBJS) $(TOUCH)
	$(RM) readme.html *.zip *.sha512 print_file_times.exe print_file_times.obj

$(TOUCH): $(OBJS)
	$(LD) @<<
  $(LDFLAGS) /OUT:$@ $(OBJS)
<<

print_file_times.exe: tests\tools\print_file_times.c
	cl /nologo /W4 /WX /O2 /MT /utf-8 /std:c17 /Fo"$(BINDIR)\\" %s

$(DIST_ZIP): $(TOUCH) readme.html COPYING-GPL3.txt
	tar -a -c -f $@ $**

$(DIST_ZIP_CHECKSUM): $(DIST_ZIP) $(TOUCH) readme.html COPYING-GPL3.txt
	hash -go -f $@ $**

# objects

add_seconds_to_filetime.obj: add_seconds_to_filetime.c config.h touch.h

allow_leap_seconds.obj: allow_leap_seconds.c config.h touch.h

getopt.obj: $(LIBDIR)\getopt.c $(LIBDIR)\getopt.h
	$(CC) $(CFLAGS) %s

get_number.obj: get_number.c touch.h config.h

get_time_from_reference_file.obj: get_time_from_reference_file.c touch.h config.h

parse_args.obj: parse_args.c touch.h config.h

parse_date.obj: parse_date.c touch.h config.h

parse_time.obj: parse_time.c touch.h config.h

process_file.obj: process_file.c touch.h config.h

readme.html: README.md
	pandoc -f gfm -t html -o $@ -s -V maxwidth=45em -V mainfont=Arial -V fontsize=16pt %s
	sed -i -f fix-readme.sed $@

set_up_time.obj: set_up_time.c touch.h config.h

show_usage.obj: show_usage.c touch.h config.h

touch.obj: touch.c touch.h config.h
