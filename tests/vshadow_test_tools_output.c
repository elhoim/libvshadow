/*
 * Tools output functions test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vshadow_test_function_hooks.h"
#include "vshadow_test_libcerror.h"
#include "vshadow_test_macros.h"
#include "vshadow_test_unused.h"

#include "../vshadowtools/vshadowtools_output.h"

/* Tests the vshadowtools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = vshadowtools_output_initialize(
	          _IONBF,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = vshadowtools_output_initialize(
	          -1,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the vshadowtools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_output_copyright_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	vshadowtools_output_copyright_fprint(
	 NULL );

	/* Test printing the copyright information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "vshadow_test_tools_output.log" ),
	               FILE_STREAM_OPEN_WRITE );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vshadowtools_output_copyright_fprint(
	 file_stream );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "vshadow_test_tools_output.log" ),
	               FILE_STREAM_OPEN_READ );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	VSHADOW_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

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

/* Tests the vshadowtools_output_version_fprint and vshadowtools_output_version_detailed_fprint functions
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_output_version_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 * The functions should return without printing anything
	 */
	vshadowtools_output_version_fprint(
	 NULL,
	 "vshadowtest" );

	vshadowtools_output_version_fprint(
	 stdout,
	 NULL );

	vshadowtools_output_version_detailed_fprint(
	 NULL,
	 "vshadowtest" );

	vshadowtools_output_version_detailed_fprint(
	 stdout,
	 NULL );

	/* Test printing the version information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "vshadow_test_tools_output.log" ),
	               FILE_STREAM_OPEN_WRITE );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vshadowtools_output_version_fprint(
	 file_stream,
	 "vshadowtest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "vshadow_test_tools_output.log" ),
	               FILE_STREAM_OPEN_READ );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	VSHADOW_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "vshadowtest",
	          11 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test printing the detailed version information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "vshadow_test_tools_output.log" ),
	               FILE_STREAM_OPEN_WRITE );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vshadowtools_output_version_detailed_fprint(
	 file_stream,
	 "vshadowtest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "vshadow_test_tools_output.log" ),
	               FILE_STREAM_OPEN_READ );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	VSHADOW_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "vshadowtest",
	          11 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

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

#if defined( VSHADOW_TEST_FUNCTION_HOOKS )

/* Tests the vshadowtools_output_initialize function with setvbuf failing
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_output_initialize_failing_setvbuf(
     void )
{
	libcerror_error_t *error = NULL;
	int attempts             = 0;
	int result               = 0;
	int test_number          = 0;

	/* Test with setvbuf failing for stdout and for stderr
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		vshadow_test_setvbuf_attempts_before_fail = test_number;

		result = vshadowtools_output_initialize(
		          _IONBF,
		          &error );

		attempts = vshadow_test_setvbuf_attempts_before_fail;

		vshadow_test_setvbuf_attempts_before_fail = -1;

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "attempts",
		 attempts,
		 -1 );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSHADOW_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( VSHADOW_TEST_FUNCTION_HOOKS ) */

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

	VSHADOW_TEST_RUN(
	 "vshadowtools_output_initialize",
	 vshadow_test_tools_output_initialize );

	VSHADOW_TEST_RUN(
	 "vshadowtools_output_copyright_fprint",
	 vshadow_test_tools_output_copyright_fprint );

	VSHADOW_TEST_RUN(
	 "vshadowtools_output_version_fprint",
	 vshadow_test_tools_output_version_fprint );

#if defined( VSHADOW_TEST_FUNCTION_HOOKS )

	VSHADOW_TEST_RUN(
	 "vshadowtools_output_initialize with setvbuf failing",
	 vshadow_test_tools_output_initialize_failing_setvbuf );

#endif /* defined( VSHADOW_TEST_FUNCTION_HOOKS ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
