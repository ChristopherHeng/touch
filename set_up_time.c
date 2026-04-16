/*
	set_up_time.c
	Copyright 2026 by Christopher Heng. All rights reserved.
*/

#include "config.h"
#include <windows.h>
#include "touch.h"

static inline int normalize_time( SYSTEMTIME * input_datep, int is_utc );

/*
	set_up_time

	Takes the SYSTEMTIME structure and converts the time to a FILETIME
	and initializes the global time_to_set_to accordingly.

	It returns 0 on success, and -1 on failure. No error message is
	printed on failure.
*/
int set_up_time( SYSTEMTIME * input_datep, int is_utc )
{
	SYSTEMTIME utc_date ;
	DWORD	lasterror ;
	int retval ;

	do {
		retval = -1 ;
		if (input_datep->wSecond == 60) {
			// need to get Windows to enable leap second support, if possible
			if (allow_leap_seconds()) {
				// Windows doesn't allow leap seconds (probably because the admin on this computer
				// has set a registry key that forbids it)

				// in that case, add that extra second to the time the normal way
				if (normalize_time( input_datep, is_utc )) {
					break ;
				}
			}
		}
		if (is_utc) {
			// date is already in UTC
			if (SystemTimeToFileTime( input_datep, &time_to_set_to ) == FALSE) {
				lasterror = GetLastError();
				if ((input_datep->wSecond == 60) && (lasterror == ERROR_INVALID_PARAMETER)) {
					// Windows does not recognize the date as valid for a leap second
					// (this section is only executed if the earlier allow_leap_seconds() succeeded, and
					// Windows is actually set up to allow leap seconds; else wSecond will no longer be 60)
					// remove the leap second, and add it to the time the normal way
					if (normalize_time( input_datep, is_utc )) {
						// nope, that failed too; give up
						break ;
					}
					// now that the time has been normalized, try again
					if (SystemTimeToFileTime( input_datep, &time_to_set_to ) == FALSE) {
						// it's hopeless
						break ;
					}
					// else we have succeeded in converting the time
				}
				else {
					// otherwise the problem is not because of a leap second; abort
					break ;
				}
			}
			time_to_set_to_is_valid = 1 ;
		}
		else {
			// date given is in localtime; need to convert it to UTC since FILETIME is in UTC

			// Note that my wDayOfWeek is not properly set at this point;
			// TzSpecificLocalTimeToSystemTime() doesn't need it to be, even though MSDN doesn't
			// explicitly state it.
			if (TzSpecificLocalTimeToSystemTime( NULL, input_datep, &utc_date ) == FALSE) {
				lasterror = GetLastError();
				if ((input_datep->wSecond == 60) && (lasterror == ERROR_INVALID_PARAMETER)) {
					// Windows does not recognize the date as valid for a leap second

					// Note that TzSpecificLocalTimeToSystemTime() is not named in the blog article
					// https://techcommunity.microsoft.com/blog/networkingblog/leap-seconds-for-the-appdev-what-you-should-know/339813
					// as one of the API that recognize leap seconds, so it's possible that it will
					// always fail here. As such, if you use a leap second, you should probably
					// specify a UTC date/time.

					// remove the leap second, and add it to the time the normal way
					if (normalize_time( input_datep, is_utc )) {
						break ;
					}
					// try again
					if (TzSpecificLocalTimeToSystemTime( NULL, input_datep, &utc_date ) == FALSE) {
						break ;
					}
					// else the systemtime structure now contains UTC time
				}
				else {
					// otherwise the problem is not because of a leap second; abort
					break ;
				}
			}
			// now that the time is in UTC, we can convert it to FILETIME
			if (SystemTimeToFileTime( &utc_date, &time_to_set_to ) == FALSE) {
				break ;
			}
			time_to_set_to_is_valid = 1 ;
		}
		retval = 0 ;
	} while (0);

	return retval ;
}

// called to add the leap second to SYSTEMTIME so that the final
// date/time no longer has a leap second, but is 1 second after
// the time in which the second is 59. Effectively, we remove
// the leap second and add the second to the time the normal way.
// This is only done if we can't get Windows to allow leap seconds, or
// the leap second is erroneous (that is, it's a date for which there is
// no leap second).
static inline int normalize_time( SYSTEMTIME * input_datep, int is_utc )
{
	int retval ;

	input_datep->wSecond = 59 ;
	if (add_seconds_to_systemtime( input_datep, 1, is_utc )) {
		retval = -1 ;
	}
	else {
		retval = 0 ;
	}
	return retval ;
}

