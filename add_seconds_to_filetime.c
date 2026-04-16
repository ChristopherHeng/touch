/*
	add_seconds_to_filetime.c
	Copyright 2026 by Christopher Heng. All rights reserved.
*/


#include "config.h"
#include <string.h>	// memcpy()
#include <windows.h>
#include "touch.h"

#if defined(_MSC_VER)
// function 'add_seconds_to_filetime' selected for automatic inline expansion
#pragma warning(disable: 4711)
#endif

#define	NUM_OF_100NANOSECONDS_PER_SECOND	(1000000000ULL / 100) 	// ie, 1,000,000,000 / 100

void add_seconds_to_filetime( FILETIME * ft, int seconds )
{
	ULARGE_INTEGER	windows_time ;	// number of 100 nanosecond intervals since 1 Jan 1601 UTC

	memcpy( &windows_time, ft, sizeof(windows_time) );
	windows_time.QuadPart += (((unsigned long long) seconds) * NUM_OF_100NANOSECONDS_PER_SECOND) ;
	memcpy( ft, &windows_time, sizeof( FILETIME ) );
	return ;
}

int add_seconds_to_systemtime( SYSTEMTIME * system_timep, int seconds, int is_utc )
{
	FILETIME ft ;
	SYSTEMTIME adjusted_system_time = { 0 };
	SYSTEMTIME utc_time ;
	int retval ;

	retval = -1 ;
	if (is_utc) {
		if (SystemTimeToFileTime( system_timep, &ft ) != FALSE) {
			add_seconds_to_filetime( &ft, seconds );
			if (FileTimeToSystemTime( &ft, &adjusted_system_time ) != FALSE) {
				retval = 0 ;
			}
		}
	}
	else {
		if (TzSpecificLocalTimeToSystemTime( NULL, system_timep, &utc_time ) != FALSE) {
			if (SystemTimeToFileTime( &utc_time, &ft ) != FALSE) {
				add_seconds_to_filetime( &ft, seconds );
				if (FileTimeToSystemTime( &ft, &utc_time ) != FALSE) {
					if (SystemTimeToTzSpecificLocalTime( NULL, &utc_time, &adjusted_system_time ) != FALSE) {
						retval = 0 ;
					}
				}
			}
		}
	}
	if (retval == 0) {
		*system_timep = adjusted_system_time ;
	}

	return retval ;
}
