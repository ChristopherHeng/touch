/*
	process_file.c
	Copyright 2026 by Christopher Heng. All rights reserved.
*/

#include "config.h"
#include <stdio.h>	// fprintf()
#include <windows.h>
#include "touch.h"

int process_file ( char * filename )
{
	DWORD create_disposition ;
	DWORD flags_and_attributes ;
	HANDLE fh ;
	int retval ;

	do {
		retval = -1 ;

		create_disposition = create_missing_file ? OPEN_ALWAYS : OPEN_EXISTING ;
		flags_and_attributes = modify_symbolic_link ? FILE_FLAG_OPEN_REPARSE_POINT : FILE_ATTRIBUTE_NORMAL ;
			// Note that there's no harm using FILE_FLAG_OPEN_REPARSE_POINT on a non-reparse point since it will
			// just be ignored if the file is not a reparse point. So there's no need to check in advance if it's
			// really a symlink or not.
		fh = CreateFile( filename,
				GENERIC_WRITE,
				0,	// dwShareMode
				NULL, // lpSecurityAttributes
				create_disposition,	// dwCreationDisposition
				flags_and_attributes, // dwFlagsAndAttributes
				NULL // hTemplateFile
				) ;
		if (fh == INVALID_HANDLE_VALUE) {
			if (create_missing_file) {
				fprintf( stderr, "%s: Unable to open \"%s\" to set file time\n", program_name, filename );
			}
			else {
				retval = 0 ;
			}
			break ;
		}
		if (SetFileTime( fh, NULL, (change_access_time ? &ref_access_time : NULL),
			(change_modification_time ? &ref_modification_time : NULL) ) == FALSE) {
			fprintf( stderr, "%s: Unable to set file time for \"%s\"\n", program_name, filename );
			break ;
		}
		retval = 0 ;

	} while (0) ;

	if (fh != INVALID_HANDLE_VALUE) {
		CloseHandle( fh );
	}
	return retval ;
}
