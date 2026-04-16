/*
	parse_args.c
	Copyright 2026 by Christopher Heng. All rights reserved.
*/

#include "config.h"
#include <stdio.h>	// fprintf()
#include <string.h>	// strcmp()
#include <windows.h> // GetSystemTimeAsFileTime()

#if defined(_MSC_VER)
#include "getopt.h"	// getopt_long()
#elif defined(__MINGW32__)
#include <getopt.h>	// getopt_long()
#endif

#include "touch.h"

static inline void conflicting_options_used ( void );

parse_args_retval_t parse_args( int argc, char ** argv )
{
	static char optstring[] = "acd:hmr:t:" ;
	static struct option longopts[] = {
		{ "access", no_argument, NULL, 'a' },
		{ "atime", no_argument, NULL, 'a' },
		{ "no-create", no_argument, NULL, 'c' },
		{ "date", required_argument, NULL, 'd' },
		{ "help", no_argument, NULL, 'H' },
		{ "modify", no_argument, NULL, 'm' },
		{ "mtime", no_argument, NULL, 'm' },
		{ "no-dereference", no_argument, NULL, 'h' },
		{ "reference-file", required_argument, NULL, 'r' },
		{ "time", required_argument, NULL, 't' },
		{ "version", no_argument, NULL, 'V' },
		{ NULL, no_argument, NULL, 0 }
	} ;
	int longindex ;
	char * arg0 ;
	int c ;
	int d_option_used ;
	int t_option_used ;
	int r_option_used ;
	parse_args_retval_t retval ;

	d_option_used = 0 ;
	t_option_used = 0 ;
	r_option_used = 0 ;
	retval = PARSE_ARGS_SUCCESS ;
	arg0 = argv[0] ;
	argv[0] = program_name ;
	longindex = -1 ;
	while ((c = getopt_long( argc, argv, optstring, longopts, &longindex )) != -1) {
		switch( c ) {
			case 'a':
				change_access_time = 1 ;
				break ;
			case 'c':
				create_missing_file = 0 ;
				break ;
			case 'd':
				d_option_used = 1 ;
				if (t_option_used || r_option_used) {
					conflicting_options_used();
					retval = PARSE_ARGS_EXIT_WITH_FAILURE ;
				}
				else {
					if (parse_date( optarg )) {
						retval = PARSE_ARGS_EXIT_WITH_FAILURE ;
					}
				}
				break ;
			case 'h':
				modify_symbolic_link = 1 ;
				break ;
			case 'H':
				show_usage();
				retval = PARSE_ARGS_EXIT_WITH_SUCCESS ;
				break ;
			case 'm':
				change_modification_time = 1 ;
				break ;
			case 'r':
				r_option_used = 1 ;
				if (d_option_used || t_option_used) {
					conflicting_options_used();
					retval = PARSE_ARGS_EXIT_WITH_FAILURE ;
				}
				else if (get_time_from_reference_file( optarg )) {
					retval = PARSE_ARGS_EXIT_WITH_FAILURE ;
				}
				break ;
			case 't':
				if (longindex != -1) { // --time was used instead of -t
					// Although we do not officially support it, for compatibility's sake (and
					// because it's fairly easy to do so in a way that doesn't conflict with our
					// use of --time), let's handle GNU touch's --time semantics as well.
					if (!strcmp( optarg, "access" ) || !strcmp( optarg, "atime" ) || !strcmp( optarg, "use" )) {
						change_access_time = 1 ;
						break ;
					}
					else if (!strcmp( optarg, "modify" ) || !strcmp( optarg, "mtime" )) {
						change_modification_time = 1 ;
						break ;
					}
					// otherwise --time was used with our semantics and not GNU's
				}
				t_option_used = 1 ;
				if (d_option_used || r_option_used) {
					conflicting_options_used();
					retval = PARSE_ARGS_EXIT_WITH_FAILURE ;
				}
				else if (parse_time( optarg )) {
					retval = PARSE_ARGS_EXIT_WITH_FAILURE ;
				}
				break ;
			case 'V':
				show_version();
				retval = PARSE_ARGS_EXIT_WITH_SUCCESS ;
				break ;
			default:
				// error message will have been printed by getopt_long()
				retval = PARSE_ARGS_EXIT_WITH_FAILURE ;
				break ;
		}
		if (retval != PARSE_ARGS_SUCCESS)
			break ;
		longindex = -1 ;
	} // while getopt_long() loop

	argv[0] = arg0 ;

	return retval ;
}

static inline void conflicting_options_used ( void )
{
	fprintf( stderr, "%s: Do not use -d, -t and -r at the same time. Use only one of them.\n",
		program_name );
}
