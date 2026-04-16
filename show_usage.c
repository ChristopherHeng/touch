/*
	show_usage.c
	Copyright 2026 by Christopher Heng. All rights reserved.

	show_usage() and show_version()
*/

#include "config.h"
#include <stdio.h>
#include <windows.h>	// needed by touch.h
#include "touch.h"

#if defined(_MSC_VER)
// function 'show_version' selected for automatic inline expansion
#pragma warning(disable: 4711)
#endif

void show_usage( void )
{
	show_version();
	fprintf( stdout,
		"Usage: touch [options] file...\n"
		"Options:\n"
		"-a, --access, --atime\t\tchange the access time\n"
		"-c, --no-create\t\t\tdo not create <file> if it does not exist\n"
		"-d <date>, --date=<date>\tuse <date> instead of current time\n"
		"-h, --no-dereference\t\tchange the symbolic link itself\n"
		"-m, --modify, --mtime\t\tchange the modification time\n"
		"-r <ref_file>, --reference-file=<ref_file>\n"
		"\t\t\t\tuse times from <ref_file>\n"
		"-t <time>, --time=<time>\tuse <time> instead of current time\n"
		"--help\t\t\t\tshow help message\n"
		"--version\t\t\tshow version\n"
		"Date/Time formats:\n"
		"<date> is YYYY-MM-DDThh:mm:ss[.frac][Z] or YYYY-MM-DDThh:mm:ss[,frac][Z]\n"
		"  MM = 01-12, DD = 01-31, hh = 00-23, mm = 00-59, ss = 00-59 (60 if leap sec)\n"
		"  [.frac] or [,frac] is a decimal point ('.' or ',') and a fractional second\n"
		"  T is either 'T' or a single space, and [Z] is 'Z' if time is in UTC\n"
		"<time> is [[CC]YY]MMDDhhmm[.ss]\n"
		"  CCYY = 1st 2 (CC) and last 2 (YY) digits of the year, ss must come after '.'\n"
		"  and <time> is always local time\n"
		"Examples:\n"
		"  touch filename\n"
		"  touch -d \"2026-03-31 01:15:25\" filename\n"
		"  touch -t 2026033112300115.25 filename\n"
		"  touch -r announcement.txt *.c *.h\n"
		);
	return ;
}

void show_version( void )
{
	static int version_shown ;

	if (!version_shown) {
		fprintf( stdout, "Touch %s - Copyright %s by Christopher Heng. All rights reserved.\n"
			"<https://github.com/ChristopherHeng/touch>\n",
			VERSION_STRING, COPYRIGHT_YEARS );
		version_shown = 1 ;
	}
	return ;
}
