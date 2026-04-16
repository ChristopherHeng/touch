/*
	parse_date.c
	Copyright 2026 by Christopher Heng. All rights reserved.
*/

#include "config.h"
#include <stdio.h>	// fprintf()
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

int parse_date( char * date_string )
{
	SYSTEMTIME	input_date = { 0 };
	int retval ;
	int num_decimal_places ;
	char * s ;

	do {
		retval = -1 ;

		// year
		if (get_number( date_string, 4, &(input_date.wYear) ))
			break ;
		date_string += 4 ; // skip past year; we already know these are not '\0'

		if (*date_string != '-')
			break ; // also catches '\0'
		date_string++ ;

		// month
		if (get_number( date_string, 2, &(input_date.wMonth) ))
			break ;
		if ((input_date.wMonth < 1) || (input_date.wMonth > 12))
			break ;
		date_string += 2 ; // skip past month

		if (*date_string != '-')
			break ;
		date_string++ ;

		// day
		if (get_number( date_string, 2, &(input_date.wDay) ))
			break ;
		if ((input_date.wDay < 1) || (input_date.wDay > 31))
			break ;
		date_string += 2 ; // skip past day

		// skip past 'T' or ' '
		if ((*date_string != 'T') && (*date_string != ' '))
			break ;
		date_string++ ;

		// hour
		if (get_number( date_string, 2, &(input_date.wHour) ))
			break ;
		if (input_date.wHour > 23) // no need to check < 0 because WORD is a 16-bit unsigned short
			break ;
		date_string += 2 ; // skip past hour
		if (*date_string != ':')
			break ;
		date_string++ ;

		// minute
		if (get_number( date_string, 2, &(input_date.wMinute) ))
			break ;
		if (input_date.wMinute > 59)
			break ;
		date_string += 2 ; // skip past minute
		if (*date_string != ':')
			break ;
		date_string++ ;

		// second
		if (get_number( date_string, 2, &(input_date.wSecond) ))
			break ;
		if (input_date.wSecond > 60) {
			break ;
		}
		date_string += 2 ; // skip past second

		// optional fractional seconds
		if ((*date_string == '.') || (*date_string == ',')) {
			date_string++ ;
			s = date_string ;
			num_decimal_places = 0 ;
			// count the number of decimal places
			while ((*s >= '0') && (*s <= '9')) {
				num_decimal_places++ ;
				s++ ;
			}
			if (num_decimal_places > 0) {
				// only use up to 3 decimal places
				if (get_number( date_string, (num_decimal_places > 3) ? 3 : num_decimal_places, &(input_date.wMilliseconds) ))
					break ;
				// adjust results if less than 3 decimal places were used
				if (num_decimal_places == 1) {
					input_date.wMilliseconds *= 100 ;
				}
				else if (num_decimal_places == 2) {
					input_date.wMilliseconds *= 10 ;
				}
				// skip past the fractional seconds
				date_string += num_decimal_places ;
			}
		}

		retval = set_up_time( &input_date, ((*date_string == 'Z') ? 1 : 0) );

	} while (0) ;

	if (retval) {
		fprintf( stderr, "%s: invalid date format: %s\n", program_name, optarg );
	}

	return retval ;
}
