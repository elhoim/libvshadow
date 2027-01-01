/*
 * Tools info_handle type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vshadow_test_data.h"
#include "vshadow_test_libcerror.h"
#include "vshadow_test_macros.h"
#include "vshadow_test_memory.h"
#include "vshadow_test_rwlock.h"
#include "vshadow_test_tools_data.h"
#include "vshadow_test_unused.h"

#include "../vshadowtools/info_handle.h"

/* Tests the vshadowtools_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_info_handle_system_string_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = vshadowtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345" ),
	          6,
	          &value_64bit,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 12345 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vshadowtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+42" ),
	          4,
	          &value_64bit,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 42 );

	result = vshadowtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "-1" ),
	          3,
	          &value_64bit,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) -1 );

	/* Test error cases
	 */
	result = vshadowtools_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          6,
	          &value_64bit,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = vshadowtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = vshadowtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345" ),
	          6,
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = vshadowtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1234567890123456789012" ),
	          23,
	          &value_64bit,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = vshadowtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12a4" ),
	          5,
	          &value_64bit,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

#if defined( HAVE_VSHADOW_TEST_MEMORY )
	int number_of_malloc_fail_tests = 8;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSHADOW_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		vshadow_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( vshadow_test_malloc_attempts_before_fail != -1 )
		{
			vshadow_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			VSHADOW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSHADOW_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		vshadow_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( vshadow_test_memset_attempts_before_fail != -1 )
		{
			vshadow_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			VSHADOW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSHADOW_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = info_handle_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the info_handle_signal_abort, info_handle_set_volume_offset,
 * info_handle_open_input, info_handle_close, info_handle_block_fprint,
 * info_handle_store_fprint, and info_handle_volume_fprint functions
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_info_handle_operations(
     void )
{
	FILE *file_stream          = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	libvshadow_store_t *store  = NULL;
	int result                 = 0;

#if defined( HAVE_VSHADOW_TEST_MEMORY )
	int test_number            = 0;
#endif

	/* Create synthetic volume and non-VSS files
	 */
	result = vshadow_test_tools_create_volume_file(
	          _SYSTEM_STRING( "vshadow_test_tools_info_volume.raw" ) );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vshadow_test_tools_create_non_vss_file(
	          _SYSTEM_STRING( "vshadow_test_tools_info_non_vss.raw" ) );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal_abort
	 */
	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_signal_abort(
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_volume_offset
	 */
	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_volume_offset(
	          NULL,
	          _SYSTEM_STRING( "0" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "invalid" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open_input error cases and non-VSS file
	 */
	result = info_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "vshadow_test_tools_info_volume.raw" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "vshadow_test_tools_info_non_vss.raw" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "vshadow_test_tools_missing_file.raw" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Open valid synthetic VSS volume
	 */
	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "vshadow_test_tools_info_volume.raw" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Redirect notify_stream to a log file
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "vshadow_test_tools_info_handle.log" ),
	               FILE_STREAM_OPEN_WRITE );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	info_handle->notify_stream = file_stream;

	/* Test volume_fprint without and with show_allocation_information
	 */
	info_handle->show_allocation_information = 0;

	result = info_handle_volume_fprint(
	          info_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test volume_fprint with show_allocation_information = 1 on store 0 (no in-volume data -> error)
	 */
	info_handle->show_allocation_information = 1;

	result = info_handle_volume_fprint(
	          info_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test store_fprint with show_allocation_information = 1 on store 1 (has in-volume data & blocks)
	 */
	result = libvshadow_volume_get_store(
	          info_handle->input_volume,
	          1,
	          &store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_store_fprint(
	          info_handle,
	          1,
	          store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvshadow_store_free(
	          &store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->show_allocation_information = 0;

#if defined( HAVE_VSHADOW_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		vshadow_test_malloc_attempts_before_fail = test_number;

		result = info_handle_volume_fprint(
		          info_handle,
		          &error );

		if( vshadow_test_malloc_attempts_before_fail != -1 )
		{
			vshadow_test_malloc_attempts_before_fail = -1;

			break;
		}
		else
		{
			VSHADOW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

	/* Test fprint error cases
	 */
	result = info_handle_block_fprint(
	          NULL,
	          0,
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_block_fprint(
	          info_handle,
	          0,
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_store_fprint(
	          NULL,
	          0,
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_store_fprint(
	          info_handle,
	          0,
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_volume_fprint(
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test close
	 */
	result = info_handle_close(
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close(
	          info_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test close on already-closed volume
	 */
	result = info_handle_close(
	          info_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	info_handle->notify_stream = stdout;

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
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
	if( store != NULL )
	{
		libvshadow_store_free(
		 &store,
		 NULL );
	}
	if( info_handle != NULL )
	{
		info_handle->notify_stream = stdout;

		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

#if defined( HAVE_VSHADOW_TEST_MEMORY )

/* Performs an operation on the info handle
 * Returns 1 if successful or -1 on error
 */
int vshadow_test_tools_info_handle_perform_operation(
     info_handle_t **info_handle,
     int operation,
     libcerror_error_t **error )
{
	libvshadow_store_t *store = NULL;
	int result                = 0;

	switch( operation )
	{
		case 0:
			return( info_handle_initialize(
			         info_handle,
			         error ) );

		case 1:
			return( info_handle_open_input(
			         *info_handle,
			         _SYSTEM_STRING( "vshadow_test_tools_info_handle_faults.raw" ),
			         error ) );

		case 2:
			return( info_handle_volume_fprint(
			         *info_handle,
			         error ) );

		/* Store 1 has in-volume data
		 */
		case 3:
			if( libvshadow_volume_get_store(
			     ( *info_handle )->input_volume,
			     1,
			     &store,
			     error ) != 1 )
			{
				if( store != NULL )
				{
					libvshadow_store_free(
					 &store,
					 NULL );
				}
				return( -1 );
			}
			( *info_handle )->show_allocation_information = 1;

			result = info_handle_store_fprint(
			          *info_handle,
			          1,
			          store,
			          error );

			if( libvshadow_store_free(
			     &store,
			     ( result == 1 ) ? error : NULL ) != 1 )
			{
				result = -1;
			}
			return( result );

		case 4:
			if( info_handle_close(
			     *info_handle,
			     error ) != 0 )
			{
				return( -1 );
			}
			return( 1 );

		case 5:
			return( info_handle_free(
			         info_handle,
			         error ) );
	}
	return( -1 );
}

/* Tests the info handle functions with failing memory and read/write lock functions
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_info_handle_failing_functions(
     void )
{
	libcerror_error_t *error   = NULL;
	info_handle_t *info_handle = NULL;
	FILE *file_stream          = NULL;
	int *fault_counter         = NULL;
	int fault_triggered        = 0;
	int fault_type             = 0;
	int operation              = 0;
	int result                 = 0;
	int test_number            = 0;

	result = vshadow_test_tools_create_volume_file(
	          _SYSTEM_STRING( "vshadow_test_tools_info_handle_faults.raw" ) );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream = file_stream_open(
	               "vshadow_test_tools_info_handle_faults.log",
	               FILE_STREAM_OPEN_WRITE );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	/* Make sure the stream buffer is allocated before the failure tests
	 */
	fprintf(
	 file_stream,
	 "\n" );

	for( operation = 0;
	     operation < 6;
	     operation++ )
	{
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
				if( operation != 0 )
				{
					result = info_handle_initialize(
					          &info_handle,
					          &error );

					VSHADOW_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					info_handle->notify_stream = file_stream;
				}
				if( operation >= 2 )
				{
					result = info_handle_open_input(
					          info_handle,
					          _SYSTEM_STRING( "vshadow_test_tools_info_handle_faults.raw" ),
					          &error );

					VSHADOW_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				*fault_counter = test_number;

				result = vshadow_test_tools_info_handle_perform_operation(
				          &info_handle,
				          operation,
				          &error );

				fault_triggered = ( *fault_counter == -1 );
				*fault_counter  = -1;

				if( fault_triggered != 0 )
				{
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
				else
				{
					VSHADOW_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					VSHADOW_TEST_ASSERT_IS_NULL(
					 "error",
					 error );
				}
				if( info_handle != NULL )
				{
					info_handle->notify_stream = stdout;

					result = info_handle_free(
					          &info_handle,
					          &error );

					VSHADOW_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				test_number++;
			}
			while( fault_triggered != 0 );
		}
	}
	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle->notify_stream = stdout;

		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

/* Tests the info_handle_signal_abort function with a volume that cannot be signalled
 * and info_handle_open_input with a negative volume offset
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_info_handle_signal_abort_failing(
     void )
{
	/* A volume without an IO handle
	 */
	uint64_t volume_data[ 128 ];

	libcerror_error_t *error    = NULL;
	libvshadow_volume_t *volume = NULL;
	info_handle_t *info_handle  = NULL;
	int result                  = 0;

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  volume_data,
	  0,
	  1024 ) );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	volume                    = info_handle->input_volume;
	info_handle->input_volume = (libvshadow_volume_t *) volume_data;

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	info_handle->input_volume = volume;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test opening with a negative volume offset
	 */
	info_handle->volume_offset = -1;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "vshadow_test_tools_missing_file.raw" ),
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

	result = info_handle_free(
	          &info_handle,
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function with an input file IO handle that cannot be freed
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_info_handle_free_failing(
     void )
{
	libcerror_error_t *error   = NULL;
	info_handle_t *info_handle = NULL;
	int result                 = 0;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &( info_handle->input_file_io_handle ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vshadow_test_data_create_failing_file_io_handle(
	          &( info_handle->input_file_io_handle ),
	          1,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_free(
	          &info_handle,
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

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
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
	 "info_handle_free with failing file IO handle",
	 vshadow_test_tools_info_handle_free_failing );

	VSHADOW_TEST_RUN(
	 "vshadowtools_system_string_copy_from_64_bit_in_decimal",
	 vshadow_test_tools_info_handle_system_string_copy_from_64_bit_in_decimal );

	VSHADOW_TEST_RUN(
	 "info_handle_initialize",
	 vshadow_test_tools_info_handle_initialize );

	VSHADOW_TEST_RUN(
	 "info_handle_free",
	 vshadow_test_tools_info_handle_free );

	VSHADOW_TEST_RUN(
	 "info_handle_operations",
	 vshadow_test_tools_info_handle_operations );

#if defined( HAVE_VSHADOW_TEST_MEMORY )

	VSHADOW_TEST_RUN(
	 "info_handle_failing_functions",
	 vshadow_test_tools_info_handle_failing_functions );

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

	VSHADOW_TEST_RUN(
	 "info_handle_signal_abort with failing volume",
	 vshadow_test_tools_info_handle_signal_abort_failing );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
