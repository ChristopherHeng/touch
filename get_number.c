/*
	get_number.c
	Copyright 2026 by Christopher Heng. All rights reserved.
*/

#include "config.h"
#include <stdio.h>	// fprintf(), stderr
#include <stdlib.h>	// exit(), EXIT_FAIURE
#include <windows.h>	// needed by touch.h
#include "touch.h"

#if defined(__clang__)
// disable warnings about unsafe buffer access and unsafe pointer arithmetic
// triggered by "multiplier[num_digits]" and "input_string++"
#pragma clang diagnostic ignored "-Wunsafe-buffer-usage"
#endif

/*
	Although atoi() (stdlib.h) converts a number, it does not enforce
	the number of digits to parse, hence this manually-written version.
*/
int get_number( char * input_string, int num_digits, WORD * result )
{
	static int multiplier[] = { 1, 10, 100, 1000 } ;
	int digit ;
	int num ;
	int retval ;

	// although this should not happen, let's make sure, since we can easily do it
	if (num_digits > (int) (sizeof(multiplier)/sizeof(multiplier[0]))) {
		fprintf( stderr, "%s: Internal error: attempt to access beyond end of array in get_number()\n",
			program_name );
		exit( EXIT_FAILURE );
	}

	retval = 0 ;
	num = 0 ;
	while (num_digits) {
		num_digits-- ;
		if (*input_string == '\0') {
			// unexpected end of input
			retval = -1 ;
			break ;
		}
		digit = *input_string - '0' ;
		if ((digit < 0) || (digit > 9)) {
			retval = -1 ;
			break ;
		}
		num += digit * multiplier[num_digits] ;
		input_string++ ;
	}
	if (!retval) {
		*result = (WORD) num ;
	}

	return retval ;
}
