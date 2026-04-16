/*
	get_time_from_reference_file.c
	Copyright 2026 by Christopher Heng. All rights reserved.
*/

#include "config.h"
#include <stdio.h>
#include <windows.h>
#include "touch.h"

int get_time_from_reference_file( char * ref_file )
{
	HANDLE fh ;
	int retval ;

	do {
		retval = -1 ;
		fh = CreateFile( ref_file,
				GENERIC_READ, // dwDesiredAccess
				FILE_SHARE_READ | FILE_SHARE_DELETE | FILE_SHARE_WRITE, // dwShareMode
				NULL, // lpSecurityAttributes
				OPEN_EXISTING, // dwCreationDisposition
				FILE_ATTRIBUTE_NORMAL, // dwFlagsAndAttributes
				NULL // hTemplateFile
				) ;
		if (fh == INVALID_HANDLE_VALUE) {
			fprintf( stderr, "%s: Unable to open \"%s\"\n", program_name, ref_file );
			break ;
		}
		if (GetFileTime( fh, NULL, &ref_access_time, &ref_modification_time ) == FALSE) {
			fprintf( stderr, "%s: Unable to get file time from \"%s\"\n", program_name, ref_file );
			break ;
		}
		ref_access_time_is_valid = 1 ;
		ref_modification_time_is_valid = 1 ;
		retval = 0 ;
	} while (0);

	if (fh != INVALID_HANDLE_VALUE) {
		CloseHandle( fh );
	}
	return retval ;
}
