/*
	touch.h
	Copyright 2026 by Christopher Heng. All rights reserved.
*/

#if !defined(TOUCH_H_INCLUDED)
#define	TOUCH_H_INCLUDED

// you need to include <windows.h> before including this file since
// we use FILETIME in our declarations

// macros
#define	VERSION_STRING	"1.0.0"
#define	COPYRIGHT_YEARS	"2026"

// enum for parse_args()
typedef enum {
	PARSE_ARGS_EXIT_WITH_FAILURE = -1,
	PARSE_ARGS_SUCCESS = 0,
	PARSE_ARGS_EXIT_WITH_SUCCESS = 1
} parse_args_retval_t ;

// global data
extern int change_access_time ;
extern int change_modification_time ;
extern int create_missing_file ;
extern int modify_symbolic_link ;
extern char * program_name ;
extern FILETIME ref_access_time ;
extern int ref_access_time_is_valid ;
extern FILETIME ref_modification_time ;
extern int ref_modification_time_is_valid ;
extern FILETIME time_to_set_to ;
extern int time_to_set_to_is_valid ;

// function declarations
extern void add_seconds_to_filetime( FILETIME * ft, int seconds );
extern int add_seconds_to_systemtime( SYSTEMTIME * system_timep, int seconds, int is_utc );
extern int allow_leap_seconds( void );
extern int get_number( char * input_string, int num_digits, WORD * result ) ;
extern int get_time_from_reference_file( char * ref_file );
extern parse_args_retval_t parse_args( int argc, char ** argv ) ;
extern int parse_date( char * date_string ) ;
extern int parse_time( char * time_string );
extern int process_file( char * file );
extern int set_up_time( SYSTEMTIME * input_datep, int is_utc );
extern void show_usage( void );
extern void show_version( void );

#endif	// TOUCH_H_INCLUDED
