/*
 * Tools byte_size_string functions test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vshadow_test_libcerror.h"
#include "vshadow_test_macros.h"
#include "vshadow_test_unused.h"

#include "../vshadowtools/byte_size_string.h"

/* Tests the byte_size_string_create function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_byte_size_string_create(
     void )
{
	system_character_t byte_size_string[ 32 ];

	libcerror_error_t *error = NULL;
	int compare_result       = 0;
	int result               = 0;

	/* Test regular cases: bytes, KiB, MiB, GiB, TiB, PiB, EiB, and decimal units
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          512,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compare_result = system_string_compare(
	                  byte_size_string,
	                  _SYSTEM_STRING( "512 B" ),
	                  5 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* KiB with remainder > 9 clamping (1024 + 999 = 2023)
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          2023,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* KiB >= 10 (no decimal remainder)
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          20480,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* MiB, GiB, TiB, PiB, EiB
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 1048576ULL * 2ULL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 1073741824ULL * 3ULL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 1099511627776ULL * 4ULL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 1125899906842624ULL * 5ULL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          (uint64_t) 1152921504606846976ULL * 6ULL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A remainder larger than 9 is limited to 9 (2047 = 1.999 KiB)
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          2047,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The 2nd character is the locale dependent decimal point
	 */
	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "byte_size_string[ 0 ]",
	 (int) byte_size_string[ 0 ],
	 (int) '1' );

	result = system_string_compare(
	          &( byte_size_string[ 2 ] ),
	          _SYSTEM_STRING( "9 KiB" ),
	          6 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Decimal units (BYTE_SIZE_STRING_UNIT_MEGABYTE)
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          1500,
	          BYTE_SIZE_STRING_UNIT_MEGABYTE,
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
	result = byte_size_string_create(
	          NULL,
	          32,
	          512,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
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

	result = byte_size_string_create(
	          byte_size_string,
	          8,
	          512,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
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

	/* Factor > 8 (units = 2, size = 1024 -> factor = 10)
	 */
	result = byte_size_string_create(
	          byte_size_string,
	          32,
	          1024,
	          2,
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

/* Tests the byte_size_string_convert function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_byte_size_string_convert(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t size            = 0;
	int result               = 0;

	/* Test plain bytes with and without unit suffix
	 */
	result = byte_size_string_convert(
	          _SYSTEM_STRING( "512" ),
	          3,
	          &size,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 512 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "512 B" ),
	          5,
	          &size,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 512 );

	/* Test MB / MiB / GB / GiB / TB / TiB / PB / PiB / EB / ZB / YB and decimal digits
	 */
	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 MB" ),
	          4,
	          &size,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 2000000ULL );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 MiB" ),
	          5,
	          &size,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 2097152ULL );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1.500 GiB" ),
	          9,
	          &size,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1.5 TB" ),
	          6,
	          &size,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 PB" ),
	          4,
	          &size,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 EB" ),
	          4,
	          &size,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 ZB" ),
	          4,
	          &size,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 YB" ),
	          4,
	          &size,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "10 k" ),
	          4,
	          &size,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test error cases
	 */
	result = byte_size_string_convert(
	          NULL,
	          4,
	          &size,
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

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "512 B" ),
	          5,
	          NULL,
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

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "512 X" ),
	          5,
	          &size,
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
	 "byte_size_string_create",
	 vshadow_test_tools_byte_size_string_create );

	VSHADOW_TEST_RUN(
	 "byte_size_string_convert",
	 vshadow_test_tools_byte_size_string_convert );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
