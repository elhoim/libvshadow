/*
 * Function hooks for testing
 *
 * Copyright (C) 2011-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <types.h>

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#if defined( HAVE_STDIO_H )
#include <stdio.h>
#endif

#if defined( HAVE_TIME_H )
#include <time.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define VSHADOW_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>
#include <stdarg.h>

#if defined( VSHADOW_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef VSHADOW_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "vshadow_test_function_hooks.h"

#if defined( VSHADOW_TEST_FUNCTION_HOOKS )

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

static int (*vshadow_test_real_vfprintf)( FILE *, const char *, va_list ) = NULL;
int vshadow_test_fprintf_attempts_before_fail                             = -1;

/* Custom fprintf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of characters printed or -1 on error
 */
int fprintf(
     FILE *stream,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( vshadow_test_real_vfprintf == NULL )
	{
		vshadow_test_real_vfprintf = dlsym(
		                              RTLD_NEXT,
		                              "vfprintf" );

		if( vshadow_test_real_vfprintf == NULL )
		{
			return( -1 );
		}
	}
	if( vshadow_test_fprintf_attempts_before_fail == 0 )
	{
		vshadow_test_fprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( vshadow_test_fprintf_attempts_before_fail > 0 )
	{
		vshadow_test_fprintf_attempts_before_fail--;
	}
	va_start(
	 argument_list,
	 format );

	result = vshadow_test_real_vfprintf(
	          stream,
	          format,
	          argument_list );

	va_end(
	 argument_list );

	return( result );
}

static int (*vshadow_test_real_fclose)( FILE * ) = NULL;
int vshadow_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or EOF on error
 */
int fclose(
     FILE *stream )
{
	if( vshadow_test_real_fclose == NULL )
	{
		vshadow_test_real_fclose = dlsym(
		                            RTLD_NEXT,
		                            "fclose" );

		if( vshadow_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( vshadow_test_fclose_attempts_before_fail == 0 )
	{
		vshadow_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( vshadow_test_fclose_attempts_before_fail > 0 )
	{
		vshadow_test_fclose_attempts_before_fail--;
	}
	return( vshadow_test_real_fclose(
	         stream ) );
}

static int (*vshadow_test_real_setvbuf)( FILE *, char *, int, size_t ) = NULL;
int vshadow_test_setvbuf_attempts_before_fail                          = -1;

/* Custom setvbuf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or a non-zero value on error
 */
int setvbuf(
     FILE *stream,
     char *buffer,
     int mode,
     size_t size )
{
	if( vshadow_test_real_setvbuf == NULL )
	{
		vshadow_test_real_setvbuf = dlsym(
		                             RTLD_NEXT,
		                             "setvbuf" );

		if( vshadow_test_real_setvbuf == NULL )
		{
			return( EOF );
		}
	}
	if( vshadow_test_setvbuf_attempts_before_fail == 0 )
	{
		vshadow_test_setvbuf_attempts_before_fail = -1;

		return( EOF );
	}
	else if( vshadow_test_setvbuf_attempts_before_fail > 0 )
	{
		vshadow_test_setvbuf_attempts_before_fail--;
	}
	return( vshadow_test_real_setvbuf(
	         stream,
	         buffer,
	         mode,
	         size ) );
}

#if defined( HAVE_CLOCK_GETTIME )

static int (*vshadow_test_real_clock_gettime)( clockid_t, struct timespec * ) = NULL;
int vshadow_test_clock_gettime_attempts_before_fail                           = -1;

/* Custom clock_gettime for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or -1 on error
 */
int clock_gettime(
     clockid_t clock_identifier,
     struct timespec *time_structure )
{
	if( vshadow_test_real_clock_gettime == NULL )
	{
		vshadow_test_real_clock_gettime = dlsym(
		                                   RTLD_NEXT,
		                                   "clock_gettime" );

		if( vshadow_test_real_clock_gettime == NULL )
		{
			return( -1 );
		}
	}
	if( vshadow_test_clock_gettime_attempts_before_fail == 0 )
	{
		vshadow_test_clock_gettime_attempts_before_fail = -1;

		return( -1 );
	}
	else if( vshadow_test_clock_gettime_attempts_before_fail > 0 )
	{
		vshadow_test_clock_gettime_attempts_before_fail--;
	}
	return( vshadow_test_real_clock_gettime(
	         clock_identifier,
	         time_structure ) );
}

#endif /* defined( HAVE_CLOCK_GETTIME ) */

#if defined( HAVE_SIGNAL_H )

/* The type of a signal handler function
 */
typedef void (*vshadow_test_sighandler_t)( int );

static vshadow_test_sighandler_t (*vshadow_test_real_signal)( int, vshadow_test_sighandler_t ) = NULL;
int vshadow_test_signal_attempts_before_fail                                                   = -1;

/* Custom signal for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the previous handler on success or SIG_ERR on error
 */
vshadow_test_sighandler_t signal(
                           int signum,
                           vshadow_test_sighandler_t handler )
{
	if( vshadow_test_real_signal == NULL )
	{
		vshadow_test_real_signal = dlsym(
		                            RTLD_NEXT,
		                            "signal" );

		if( vshadow_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( vshadow_test_signal_attempts_before_fail == 0 )
	{
		vshadow_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( vshadow_test_signal_attempts_before_fail > 0 )
	{
		vshadow_test_signal_attempts_before_fail--;
	}
	return( vshadow_test_real_signal(
	         signum,
	         handler ) );
}

#endif /* defined( HAVE_SIGNAL_H ) */
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* defined( VSHADOW_TEST_FUNCTION_HOOKS ) */
