/*
	parse_time.c
	Copyright 2026 by Christopher Heng. All rights reserved.
*/

#include "config.h"
#include <assert.h>	// static_assert()
#include <stdio.h>	// fprintf()
#include <string.h>	// strlen(), size_t
#include <windows.h>	// SYSTEMTIME, TzSpecificLocalTimeToSystemTime(), SystemTimeToFileTime()

#if defined(_MSC_VER)
#include "getopt.h"	// optarg
#elif defined(__MINGW32__)
#include <getopt.h>	// optarg
#endif

#include "touch.h"

#if defined(__clang__)
// disable warnings about unsafe buffer access and unsafe pointer arithmetic
#pragma clang diagnostic ignored "-Wunsafe-buffer-usage"
#endif

#define	MIN_TIME_STRING_LEN	(sizeof("MMDDhhmm") - 1)
#define	MAX_TIME_STRING_LEN	(sizeof("CCYYMMDDhhmm.ss") - 1)
#define	MIN_YEAR_FOR_PREVIOUS_CENTURY	69
#define	MAX_YEAR_FOR_PREVIOUS_CENTURY	99
#define	PREVIOUS_CENTURY	1900
#define	CURRENT_CENTURY		2000

int parse_time( char * time_string )
{
	SYSTEMTIME	input_date = { 0 };
	SYSTEMTIME	current_local_time ;
	WORD current_year ;
	size_t len ;
	char * s ;
	int retval ;

	do {
		retval = -1 ;

		len = strlen( time_string );
		if ((len < MIN_TIME_STRING_LEN) || (len > MAX_TIME_STRING_LEN)) {
			break ;
		}

		// seconds, if present
		static_assert( (MIN_TIME_STRING_LEN >= 3), "Underflow from subtraction of pointer" );
		s = time_string + len - 3 ;
		if (*s == '.') { // seconds field present
			if (get_number( s + 1, 2, &(input_date.wSecond) )) {
				break ;
			}
			if (input_date.wSecond > 60) {
				break ;
			}
		}
		else {
			// seconds were not specified, point to null byte at the end of the string
			s += 3 ;
		}

		// minutes
		if (s >= (time_string + 2)) {
			s -= 2 ;
			if (get_number( s, 2, &(input_date.wMinute) )) {
				break ;
			}
			if (input_date.wMinute > 59) {
				break ;
			}
		}
		else {
			break ;
		}

		// hour
		if (s >= (time_string + 2)) {
			s -= 2 ;
			if (get_number( s, 2, &(input_date.wHour) )) {
				break ;
			}
			if (input_date.wHour > 23) {
				break ;
			}
		}
		else {
			break ;
		}

		// day
		if (s >= (time_string + 2)) {
			s -= 2 ;
			if (get_number( s, 2, &(input_date.wDay) )) {
				break ;
			}
			if ((input_date.wDay < 1) || (input_date.wDay > 31)) {
				break ;
			}
		}
		else {
			break ;
		}

		// month
		if (s >= (time_string + 2)) {
			s -= 2 ;
			if (get_number( s, 2, &(input_date.wMonth) )) {
				break ;
			}
			if ((input_date.wMonth < 1) || (input_date.wMonth > 12)) {
				break ;
			}
		}
		else {
			break ;
		}

		// year, if present
		if (s == (time_string + 4)) { // century and year are present
			if (get_number( time_string, 4, &(input_date.wYear) )) {
				break ;
			}
		}
		else if ((s > (time_string + 4)) || (s == (time_string + 3))) {
			// Weed out 3 characters and >= 5 characters at the start left.
			break ;
		}
		else {

			if (s >= (time_string + 2)) {
				// only the year (without the century) is present
				if (get_number( time_string, 2, &current_year )) {
					break ;
				}
				// no need to check that current_year <= 99 since there are only 2 digits,
				// and we convert only decimal numbers, so it's guaranteed <= 99

				if ((current_year >= MIN_YEAR_FOR_PREVIOUS_CENTURY) && (current_year <= MAX_YEAR_FOR_PREVIOUS_CENTURY)) {
					input_date.wYear = (current_year + PREVIOUS_CENTURY) ;
				}
				else {
					input_date.wYear = (current_year + CURRENT_CENTURY) ;
				}
				
			}
			else {
				// the year is missing
				GetLocalTime( &current_local_time ); // always succeeds
				input_date.wYear = current_local_time.wYear ;
			}
		}

		retval = set_up_time( &input_date, 0 );

	} while (0);

	if (retval) {
		fprintf( stderr, "%s: invalid time format: %s\n", program_name, optarg );
	}

	return retval ;
}
