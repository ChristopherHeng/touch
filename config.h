/*
	config.h
	Copyright 2026 by Christopher Heng. All rights reserved.
*/

#if !defined(CONFIG_H_INCLUDED)
#define	CONFIG_H_INCLUDED

#if defined(_MSC_VER)

// 'symbol' is not defined as a preprocessor macro, replacing with '0' for 'directives'
// occurs when including <winioctl.h> (which is included by <windows.h>) with /Wall (VS 2022, 2026)
#pragma warning(disable: 4668)
// disable warning that compiler will insert Spectre mitigation... if /Qspectre is specified
#pragma warning(disable: 5045)
// disable warnings about fprintf() not being inlined
#pragma warning(disable: 4710)

#endif

#if defined(__clang__)

// warnings about including <windows.h> (per some of MSDN's capitalization) when the file on disk
// as installed by Visual Studio is Windows.h (notice the capital 'W' here); note: I notice that
// some of MSDN capitalizes the initial letter, but some don't.
#pragma clang diagnostic ignored "-Wnonportable-system-include-path"
// warnings about using features of C from C11 and above (namely static_assert())
// (well, duh, that's why we set the C support to C17 for the compiler)
#pragma clang diagnostic ignored "-Wpre-c11-compat"
// warnings about mixing declaration and code incompatible with standards before C99 (again, duh)
// (again due to the use of static_assert())
#pragma clang diagnostic ignored "-Wdeclaration-after-statement"
#endif

#endif	// CONFIG_H_INCLUDED
