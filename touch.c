/*
	touch.c
	Copyright 2026 by Christopher Heng. All rights reserved.
*/

#include "config.h"
#include <stdlib.h>	// EXIT_FAILURE, EXIT_SUCCESS
#include <windows.h>	// FILETIME

#include "getopt.h"	// optind
#include "touch.h"

#if defined(__clang__)
// disable warnings about unsafe buffer access and unsafe pointer arithmetic
// triggered by using "argv[optind]"
#pragma clang diagnostic ignored "-Wunsafe-buffer-usage"
#endif

// global variables
int change_access_time ;
int change_modification_time ;
int create_missing_file = 1 ;
int modify_symbolic_link ;
char * program_name = "touch" ;
FILETIME ref_access_time ;
int ref_access_time_is_valid ;
FILETIME ref_modification_time ;
int ref_modification_time_is_valid ;
FILETIME time_to_set_to ;
int time_to_set_to_is_valid ;

int main( int argc, char ** argv )
{
	parse_args_retval_t pa_retval ;
	int retval ;
	int error_occurred ;

	do {
		pa_retval = parse_args( argc, argv );
		if (pa_retval == PARSE_ARGS_EXIT_WITH_SUCCESS) {
			retval = EXIT_SUCCESS ;
			break ;
		}
		else if (pa_retval == PARSE_ARGS_EXIT_WITH_FAILURE) {
			retval = EXIT_FAILURE ;
			break ;
		}

		if (optind == argc) {
			show_usage();
			retval = EXIT_SUCCESS ;
			break ;
		}

		if (modify_symbolic_link) {
			// -h (--no-dereference) implies -c (--no-create)
			create_missing_file = 0 ;
		}
		if (!change_access_time && !change_modification_time) {
			// if neither -a (--access) nor -m (--modify) is given, both
			// the access and modification times will be changed
			change_access_time = 1 ;
			change_modification_time = 1 ;
		}
		if (!time_to_set_to_is_valid && !ref_access_time_is_valid && !ref_modification_time_is_valid) {
			// use current time if no date/time was supplied on the command line
			GetSystemTimeAsFileTime( &time_to_set_to );
			time_to_set_to_is_valid = 1 ;
		}
		if (!ref_access_time_is_valid) {
			ref_access_time = time_to_set_to ;
			ref_access_time_is_valid = 1 ;
		}
		if (!ref_modification_time_is_valid) {
			ref_modification_time = time_to_set_to ;
			ref_modification_time_is_valid = 1 ;
		}

		error_occurred = 0 ;
		for ( ; optind < argc ; optind++ ) {
			if (process_file( argv[optind] )) {
				error_occurred = 1 ;
			}
		}

		retval = error_occurred ? EXIT_FAILURE: EXIT_SUCCESS ;
	} while (0) ;

	return retval ;
}
