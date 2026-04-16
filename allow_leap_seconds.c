/*
	allow_leap_seconds.c
	Copyright 2026 by Christopher Heng. All rights reserved.
*/

#include "config.h"
#include <stdio.h>	// fprintf()
#include <windows.h>
#include "touch.h"

// By default, Windows does not allow leap seconds. We need to call
// a function to enable it for this process (until it exits).
int allow_leap_seconds( void )
{
	PROCESS_LEAP_SECOND_INFO info = { 0 };
	int retval ;

	// Leap seconds on Windows:
	// https://techcommunity.microsoft.com/blog/networkingblog/leap-seconds-for-the-it-pro-what-you-need-to-know/339811
	// https://techcommunity.microsoft.com/blog/networkingblog/leap-seconds-for-the-appdev-what-you-should-know/339813
	// From the "Leap Seconds for the AppDev: What you should know" article (the second URL above):
	// "SYSTEMTIME has now been updated to allow a value of 60, provided the year, month, and day
	// represents day in which a leap second is valid." This means that you cannot randomly pick any date
	// to add a leap second, and expect that to work. It must be a date for which a leap second is valid.

	// Note also that support for leap second was only added in the Windows 10's October 2018 update (I think
	// it's version 1809) and Windows Server 2019, and any leap seconds occurring before that date are not
	// tracked. From the IT Pro blog entry above:
	// "For reference the last leap second prior to the release of leap-second aware Windows was
	// December 31st 2016, that is, at the time of writing, we have not had a leap second since this date.
	// Leap seconds after this date, will be tracked by Windows Server 2019 and Windows 10 October 2018 Update."

	// So it may not be possible to test a real leap second properly until there is a leap second event, which
	// has not occurred as at the time of that blog entry on 14 Feb 2019.

	// enable leap second for this process
	if (SetProcessInformation( GetCurrentProcess(),
		ProcessLeapSecondInfo, // an enum from PROCESS_INFORMATION_CLASS
		&info, // ProcessInformation
		sizeof( info )	// ProcessInformationSize
		)) { // non-zero == success 
		retval = 0 ;
	}
	else {
		// failed, possibly because the administrator added a registry key
		// HKEY_LOCAL_MACHINE\SYSTEM\CurrentControlSet\Control\LeapSecondInformation
		//	REG_DWORD, 0 (disables leap second) or 1 (enables)
		retval = -1 ;
	}
	return retval ;
}
