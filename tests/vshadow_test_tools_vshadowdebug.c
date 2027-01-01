/*
 * Tools vshadowdebug program test program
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
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vshadow_test_data.h"
#include "vshadow_test_function_hooks.h"
#include "vshadow_test_libcerror.h"
#include "vshadow_test_macros.h"
#include "vshadow_test_memory.h"
#include "vshadow_test_rwlock.h"
#include "vshadow_test_tools_data.h"
#include "vshadow_test_unused.h"

#include "../vshadowtools/debug_handle.h"
#include "../vshadowtools/vshadowtools_getopt.h"
#include "../vshadowtools/vshadowtools_signal.h"

/* The main function of vshadowdebug is renamed by the build to vshadow_test_vshadowdebug_main
 * so that it can be called by the tests
 */
#undef main
#undef wmain

int vshadow_test_vshadowdebug_main(
     int argc,
     system_character_t * const argv[] );

void vshadowdebug_signal_handler(
      vshadowtools_signal_t signal );

extern int vshadowdebug_abort;

extern debug_handle_t *vshadowdebug_debug_handle;

/* Runs the main function of vshadowdebug
 * Returns the exit status of the main function
 */
int vshadow_test_tools_vshadowdebug_run(
     int argc,
     system_character_t * const argv[] )
{
	/* Restart parsing the command line arguments
	 */
#if defined( __GLIBC__ )
	optind = 0;
#else
	optind = 1;
#endif
	return( vshadow_test_vshadowdebug_main(
	         argc,
	         argv ) );
}

/* Tests the main function of vshadowdebug
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_vshadowdebug_main(
     void )
{
	system_character_t *argv[ 8 ] = {
		_SYSTEM_STRING( "vshadowdebug" ), NULL, NULL, NULL, NULL, NULL, NULL, NULL };

	int result = 0;

	/* Test the options that do not open a volume
	 */
	argv[ 1 ] = _SYSTEM_STRING( "-h" );

	result = vshadow_test_tools_vshadowdebug_run(
	          2,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowdebug_debug_handle",
	 vshadowdebug_debug_handle );

	/* Test print version
	 */
	argv[ 1 ] = _SYSTEM_STRING( "-V" );

	result = vshadow_test_tools_vshadowdebug_run(
	          2,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowdebug_debug_handle",
	 vshadowdebug_debug_handle );

	/* Test an invalid option
	 */
	argv[ 1 ] = _SYSTEM_STRING( "-Z" );

	result = vshadow_test_tools_vshadowdebug_run(
	          2,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowdebug_debug_handle",
	 vshadowdebug_debug_handle );

	/* Test without a source
	 */
	result = vshadow_test_tools_vshadowdebug_run(
	          1,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowdebug_debug_handle",
	 vshadowdebug_debug_handle );

	/* Test with a volume
	 */
	argv[ 1 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowdebug_synthetic.raw" );

	result = vshadow_test_tools_vshadowdebug_run(
	          2,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowdebug_debug_handle",
	 vshadowdebug_debug_handle );

	/* Test verbose and volume offset options
	 */
	argv[ 1 ] = _SYSTEM_STRING( "-v" );
	argv[ 2 ] = _SYSTEM_STRING( "-o" );
	argv[ 3 ] = _SYSTEM_STRING( "0" );
	argv[ 4 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowdebug_volume.raw" );

	result = vshadow_test_tools_vshadowdebug_run(
	          5,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowdebug_debug_handle",
	 vshadowdebug_debug_handle );

	/* Test an unsupported volume offset, which defaults to 0
	 */
	argv[ 1 ] = _SYSTEM_STRING( "-o" );
	argv[ 2 ] = _SYSTEM_STRING( "x" );
	argv[ 3 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowdebug_volume.raw" );

	result = vshadow_test_tools_vshadowdebug_run(
	          4,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowdebug_debug_handle",
	 vshadowdebug_debug_handle );

	/* Test a volume offset at which there is no volume
	 */
	argv[ 1 ] = _SYSTEM_STRING( "-o" );
	argv[ 2 ] = _SYSTEM_STRING( "512" );
	argv[ 3 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowdebug_volume.raw" );

	result = vshadow_test_tools_vshadowdebug_run(
	          4,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowdebug_debug_handle",
	 vshadowdebug_debug_handle );

	/* Test a file without a VSS signature
	 */
	argv[ 1 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowdebug_non_vss.raw" );

	result = vshadow_test_tools_vshadowdebug_run(
	          2,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowdebug_debug_handle",
	 vshadowdebug_debug_handle );

	/* Test a file that does not exist
	 */
	argv[ 1 ] = _SYSTEM_STRING( "vshadow_test_tools_missing_file.raw" );

	result = vshadow_test_tools_vshadowdebug_run(
	          2,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowdebug_debug_handle",
	 vshadowdebug_debug_handle );

	return( 1 );

on_error:
	return( 0 );
}

#if defined( HAVE_VSHADOW_TEST_MEMORY )

/* Tests the main function of vshadowdebug with failing memory and read/write lock functions
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_vshadowdebug_failing_functions(
     void )
{
	system_character_t *argv[ 8 ] = {
		_SYSTEM_STRING( "vshadowdebug" ), NULL, NULL, NULL, NULL, NULL, NULL, NULL };

	int *fault_counter  = NULL;
	int fault_triggered = 0;
	int fault_type      = 0;
	int result          = 0;
	int test_number     = 0;

	argv[ 1 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowdebug_synthetic.raw" );

	for( fault_type = 0;
	     fault_type < VSHADOW_TEST_NUMBER_OF_FAULT_TYPES;
	     fault_type++ )
	{
		fault_counter = vshadow_test_get_fault_counter(
		                 fault_type );

		if( fault_counter == NULL )
		{
			continue;
		}
		test_number = 0;

		do
		{
			*fault_counter = test_number;

			result = vshadow_test_tools_vshadowdebug_run(
			          2,
			          argv );

			fault_triggered = ( *fault_counter == -1 );
			*fault_counter  = -1;

			VSHADOW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 ( ( fault_triggered != 0 ) ? EXIT_FAILURE : EXIT_SUCCESS ) );

			VSHADOW_TEST_ASSERT_IS_NULL(
			 "vshadowdebug_debug_handle",
			 vshadowdebug_debug_handle );

			test_number++;
		}
		while( fault_triggered != 0 );
	}
	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

#if defined( VSHADOW_TEST_FUNCTION_HOOKS )

/* Tests the main function of vshadowdebug with setvbuf failing
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_vshadowdebug_failing_setvbuf(
     void )
{
	system_character_t *argv[ 2 ] = {
		_SYSTEM_STRING( "vshadowdebug" ), NULL };

	int result = 0;

	/* Test with setting the IO mode of stdout failing
	 */
	argv[ 1 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowdebug_synthetic.raw" );

	vshadow_test_setvbuf_attempts_before_fail = 0;

	result = vshadow_test_tools_vshadowdebug_run(
	          2,
	          argv );

	if( vshadow_test_setvbuf_attempts_before_fail != -1 )
	{
		vshadow_test_setvbuf_attempts_before_fail = -1;
	}
	else
	{
		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );
	}
	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( VSHADOW_TEST_FUNCTION_HOOKS ) */

#if !defined( WINAPI )

/* Tests the vshadowdebug_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_vshadowdebug_signal_handler(
     void )
{
	/* A volume without an IO handle
	 */
	uint64_t volume_data[ 128 ];

	libcerror_error_t *error    = NULL;
	libvshadow_volume_t *volume = NULL;
	int result                  = 0;

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  volume_data,
	  0,
	  1024 ) );

	/* Test without a debug handle
	 */
	vshadowdebug_abort = 0;

	vshadowdebug_signal_handler(
	 0 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "vshadowdebug_abort",
	 vshadowdebug_abort,
	 1 );

	/* Test with a debug handle, stdin has already been closed
	 */
	result = debug_handle_initialize(
	          &vshadowdebug_debug_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vshadowdebug_abort = 0;

	vshadowdebug_signal_handler(
	 0 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "vshadowdebug_abort",
	 vshadowdebug_abort,
	 1 );

	/* Test with a volume that cannot be signalled to abort
	 */
	volume                                  = vshadowdebug_debug_handle->input_volume;
	vshadowdebug_debug_handle->input_volume = (libvshadow_volume_t *) volume_data;

	vshadowdebug_abort = 0;

	vshadowdebug_signal_handler(
	 0 );

	vshadowdebug_debug_handle->input_volume = volume;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "vshadowdebug_abort",
	 vshadowdebug_abort,
	 1 );

	result = debug_handle_free(
	          &vshadowdebug_debug_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( vshadowdebug_debug_handle != NULL )
	{
		debug_handle_free(
		 &vshadowdebug_debug_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* !defined( WINAPI ) */

void usage_fprint(
      FILE *stream );

/* Tests the usage_fprint function of vshadowdebug
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_vshadowdebug_usage_fprint(
     void )
{
	char buffer[ 32 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	file_stream = file_stream_open(
	               "vshadow_test_tools_vshadowdebug_usage.log",
	               FILE_STREAM_OPEN_WRITE );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	usage_fprint(
	 file_stream );

	/* Nothing is printed without a stream
	 */
	usage_fprint(
	 NULL );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "vshadow_test_tools_vshadowdebug_usage.log",
	               FILE_STREAM_OPEN_READ );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              31 );

	VSHADOW_TEST_ASSERT_EQUAL_SIZE(
	 "read_count",
	 read_count,
	 (size_t) 31 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "Use vshadowdebug to troubleshoot",
	          31 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc VSHADOW_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] VSHADOW_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc VSHADOW_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] VSHADOW_TEST_ATTRIBUTE_UNUSED )
#endif
{
	VSHADOW_TEST_UNREFERENCED_PARAMETER( argc )
	VSHADOW_TEST_UNREFERENCED_PARAMETER( argv )

	/* The tool writes to stdout and stderr, which are redirected to a log file
	 * since the test suite expects no output
	 */
	if( ( freopen(
	       "vshadow_test_tools_vshadowdebug.log",
	       "w",
	       stdout ) == NULL )
	 || ( freopen(
	       "vshadow_test_tools_vshadowdebug_error.log",
	       "w",
	       stderr ) == NULL ) )
	{
		return( EXIT_FAILURE );
	}
	if( vshadow_test_tools_create_volume_file(
	     _SYSTEM_STRING( "vshadow_test_tools_vshadowdebug_volume.raw" ) ) != 1 )
	{
		return( EXIT_FAILURE );
	}
	if( vshadow_test_tools_create_non_vss_file(
	     _SYSTEM_STRING( "vshadow_test_tools_vshadowdebug_non_vss.raw" ) ) != 1 )
	{
		return( EXIT_FAILURE );
	}
	if( vshadow_test_data_create_volume_file(
	     "vshadow_test_tools_vshadowdebug_synthetic.raw" ) != 1 )
	{
		return( EXIT_FAILURE );
	}
	VSHADOW_TEST_RUN(
	 "vshadowdebug usage_fprint",
	 vshadow_test_tools_vshadowdebug_usage_fprint );

	VSHADOW_TEST_RUN(
	 "vshadowdebug main",
	 vshadow_test_tools_vshadowdebug_main );

#if defined( HAVE_VSHADOW_TEST_MEMORY )

	VSHADOW_TEST_RUN(
	 "vshadowdebug main with failing functions",
	 vshadow_test_tools_vshadowdebug_failing_functions );

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

#if defined( VSHADOW_TEST_FUNCTION_HOOKS )

	VSHADOW_TEST_RUN(
	 "vshadowdebug main with setvbuf failing",
	 vshadow_test_tools_vshadowdebug_failing_setvbuf );

#endif /* defined( VSHADOW_TEST_FUNCTION_HOOKS ) */

#if !defined( WINAPI )

	/* The signal handler closes stdin more than once, which the Windows runtime does not allow
	 */
	VSHADOW_TEST_RUN(
	 "vshadowdebug_signal_handler",
	 vshadow_test_tools_vshadowdebug_signal_handler );

#endif /* !defined( WINAPI ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

