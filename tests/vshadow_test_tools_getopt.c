/*
 * Tools getopt functions test program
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
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vshadow_test_macros.h"
#include "vshadow_test_unused.h"

#include "../vshadowtools/vshadowtools_getopt.h"

/* The test options used by the tests
 */
static const vshadowtools_option_t vshadow_test_tools_getopt_options[] =
{
	{ 'a', NULL, "Shows allocation information" },
	{ 'o', "offset", "Specify the volume offset" },
	{ 'h', NULL, "Shows this help" },
	{ 0, "source", "The source volume" },
	{ 'v', NULL, NULL }
};

/* Tests the vshadowtools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int compare_result           = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = vshadowtools_getopt_get_options_string(
	          vshadow_test_tools_getopt_options,
	          5,
	          options_string,
	          16 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	VSHADOW_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 4 );

	compare_result = system_string_compare(
	                  options_string,
	                  _SYSTEM_STRING( "ao:h" ),
	                  4 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Test without options
	 */
	result = vshadowtools_getopt_get_options_string(
	          vshadow_test_tools_getopt_options,
	          0,
	          options_string,
	          16 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = vshadowtools_getopt_get_options_string(
	          NULL,
	          5,
	          options_string,
	          16 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vshadowtools_getopt_get_options_string(
	          vshadow_test_tools_getopt_options,
	          5,
	          NULL,
	          16 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vshadowtools_getopt_get_options_string(
	          vshadow_test_tools_getopt_options,
	          5,
	          options_string,
	          0 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vshadowtools_getopt_get_options_string(
	          vshadow_test_tools_getopt_options,
	          5,
	          options_string,
	          2 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vshadowtools_getopt_get_options_string(
	          vshadow_test_tools_getopt_options,
	          5,
	          options_string,
	          4 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the vshadowtools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream   = NULL;
	size_t iterator     = 0;
	size_t read_count   = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	vshadowtools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	vshadowtools_getopt_wrapped_fprint(
	 stdout,
	 0,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	vshadowtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 -1,
	 "",
	 "The quick brown fox",
	 19 );

	vshadowtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 20,
	 "",
	 "The quick brown fox",
	 19 );

	vshadowtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	vshadowtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping text without indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "vshadow_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vshadowtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "vshadow_test_tools_getopt.log" ),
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

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	VSHADOW_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_lines",
	 number_of_lines,
	 1 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping text with indentation and embedded newlines / long word
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "vshadow_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vshadowtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	vshadowtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "Line1\nSupercalifragilisticexpialidocious word",
	 45 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "vshadow_test_tools_getopt.log" ),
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

/* Tests the vshadowtools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	vshadowtools_getopt_usage_fprint(
	 NULL,
	 "vshadowtest",
	 "Test description",
	 vshadow_test_tools_getopt_options,
	 5 );

	vshadowtools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 vshadow_test_tools_getopt_options,
	 5 );

	vshadowtools_getopt_usage_fprint(
	 stdout,
	 "vshadowtest",
	 "Test description",
	 NULL,
	 5 );

	/* Test printing the usage information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "vshadow_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vshadowtools_getopt_usage_fprint(
	 file_stream,
	 "vshadowtest",
	 "Test description",
	 vshadow_test_tools_getopt_options,
	 5 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "vshadow_test_tools_getopt.log" ),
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

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 6 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "offset",
	                 6 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "source",
	                 6 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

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

/* Tests the vshadowtools_getopt_usage_fprint function with options that do not fit on a line
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_getopt_usage_fprint_line_wrapping(
     void )
{
	/* The name of the first option is longer than a line
	 */
	vshadowtools_option_t options[ 3 ] = {
		{ 'a', "an_argument_name_that_is_much_longer_than_the_maximum_number_of_characters_of_a_line_of_the_usage", "first" },
		{ 'c', NULL, "second" },
		{ 0, "source", "third" } };

	char buffer[ 2048 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	file_stream = file_stream_open(
	               "vshadow_test_tools_getopt_wrapping.log",
	               FILE_STREAM_OPEN_WRITE );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vshadowtools_getopt_usage_fprint(
	 file_stream,
	 "vshadowtest",
	 "Test description",
	 options,
	 3 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "vshadow_test_tools_getopt_wrapping.log",
	               FILE_STREAM_OPEN_READ );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              2047 );

	VSHADOW_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	buffer[ read_count ] = 0;

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* The continuation lines are indented by the length of "Usage: vshadowtest"
	 */
	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "option with argument",
	 strstr(
	  buffer,
	  "\n                   [ -a an_argument_name_that_is_much_longer" ) );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "options without argument",
	 strstr(
	  buffer,
	  "\n                   [ -c ]" ) );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "fixed position argument",
	 strstr(
	  buffer,
	  "\n                   source\n" ) );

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

	VSHADOW_TEST_RUN(
	 "vshadowtools_getopt_get_options_string",
	 vshadow_test_tools_getopt_get_options_string );

	VSHADOW_TEST_RUN(
	 "vshadowtools_getopt_wrapped_fprint",
	 vshadow_test_tools_getopt_wrapped_fprint );

	VSHADOW_TEST_RUN(
	 "vshadowtools_getopt_usage_fprint",
	 vshadow_test_tools_getopt_usage_fprint );

	VSHADOW_TEST_RUN(
	 "vshadowtools_getopt_usage_fprint with line wrapping",
	 vshadow_test_tools_getopt_usage_fprint_line_wrapping );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
