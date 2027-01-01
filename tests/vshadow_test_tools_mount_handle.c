/*
 * Tools mount_handle type test program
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
#include "vshadow_test_libcdata.h"
#include "vshadow_test_libcerror.h"
#include "vshadow_test_macros.h"
#include "vshadow_test_memory.h"
#include "vshadow_test_rwlock.h"
#include "vshadow_test_tools_data.h"
#include "vshadow_test_unused.h"

#include "../vshadowtools/mount_file_entry.h"
#include "../vshadowtools/mount_handle.h"

/* Tests the mount_handle_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_handle_system_string_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+42" ),
	          4,
	          &value_64bit,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "-1" ),
	          3,
	          &value_64bit,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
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

/* Tests the mount_handle_initialize and mount_handle_free functions
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	mount_handle_t *mount_handle    = NULL;
	int result                      = 0;

#if defined( HAVE_VSHADOW_TEST_MEMORY )
	int number_of_malloc_fail_tests = 5;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = mount_handle_initialize(
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	mount_handle = (mount_handle_t *) 0x12345678UL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	mount_handle = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          NULL,
	          &error );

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

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( vshadow_test_malloc_attempts_before_fail != -1 )
		{
			vshadow_test_malloc_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
				 NULL );
			}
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
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		vshadow_test_memset_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( vshadow_test_memset_attempts_before_fail != -1 )
		{
			vshadow_test_memset_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
				 NULL );
			}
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests mount_handle_signal_abort, set_offset, set_path_prefix, open,
 * get_file_entry_by_path, and close
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_handle_operations(
     void )
{
	libcerror_error_t *error        = NULL;
	mount_file_entry_t *file_entry  = NULL;
	mount_handle_t *mount_handle    = NULL;
	int result                      = 0;

#if defined( HAVE_VSHADOW_TEST_MEMORY )
	int test_number                 = 0;
#endif

	result = vshadow_test_tools_create_volume_file(
	          _SYSTEM_STRING( "vshadow_test_tools_mh_volume.raw" ) );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vshadow_test_tools_create_non_vss_file(
	          _SYSTEM_STRING( "vshadow_test_tools_mh_non_vss.raw" ) );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal_abort
	 */
	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_signal_abort(
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_offset
	 */
	result = mount_handle_set_offset(
	          mount_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_offset(
	          NULL,
	          _SYSTEM_STRING( "0" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_offset(
	          mount_handle,
	          _SYSTEM_STRING( "invalid" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_path_prefix
	 */
	result = mount_handle_set_path_prefix(
	          NULL,
	          _SYSTEM_STRING( "/vss" ),
	          5,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/vss" ),
	          5,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/vss" ),
	          5,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open error cases and non-VSS file
	 */
	result = mount_handle_open(
	          NULL,
	          _SYSTEM_STRING( "vshadow_test_tools_mh_volume.raw" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "vshadow_test_tools_mh_non_vss.raw" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "vshadow_test_tools_missing_file.raw" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSHADOW_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		vshadow_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_open(
		          mount_handle,
		          _SYSTEM_STRING( "vshadow_test_tools_mh_volume.raw" ),
		          &error );

		if( vshadow_test_malloc_attempts_before_fail != -1 )
		{
			vshadow_test_malloc_attempts_before_fail = -1;

			mount_handle_close(
			 mount_handle,
			 NULL );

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

	/* Open valid synthetic VSS volume
	 */
	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "vshadow_test_tools_mh_volume.raw" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_file_entry_by_path: root, store, trailing separator, non-existent, errors
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/vss2" ),
	          &file_entry,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/vss2/" ),
	          &file_entry,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/nonexistent" ),
	          &file_entry,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_get_file_entry_by_path(
	          NULL,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          NULL,
	          &file_entry,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "" ),
	          &file_entry,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/vss99" ),
	          &file_entry,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/vss1" ),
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
	result = mount_handle_close(
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &mount_handle,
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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_VSHADOW_TEST_MEMORY )

/* Performs an operation on the mount handle
 * Returns 1 if successful or -1 on error
 */
int vshadow_test_tools_mount_handle_perform_operation(
     mount_handle_t **mount_handle,
     int operation,
     libcerror_error_t **error )
{
	mount_file_entry_t *file_entry = NULL;
	int result                     = 0;

	switch( operation )
	{
		case 0:
			return( mount_handle_initialize(
			         mount_handle,
			         error ) );

		/* Open a file without a VSS signature
		 */
		case 1:
			if( mount_handle_open(
			     *mount_handle,
			     _SYSTEM_STRING( "vshadow_test_tools_mount_handle_non_vss.raw" ),
			     error ) != 0 )
			{
				return( -1 );
			}
			return( 1 );

		case 2:
			result = mount_handle_get_file_entry_by_path(
			          *mount_handle,
#if defined( WINAPI )
			          _SYSTEM_STRING( "\\vss2" ),
#else
			          _SYSTEM_STRING( "/vss2" ),
#endif
			          &file_entry,
			          error );

			break;

		case 3:
			result = mount_handle_get_file_entry_by_path(
			          *mount_handle,
#if defined( WINAPI )
			          _SYSTEM_STRING( "\\" ),
#else
			          _SYSTEM_STRING( "/" ),
#endif
			          &file_entry,
			          error );

			break;

		default:
			return( -1 );
	}
	if( file_entry != NULL )
	{
		if( mount_file_entry_free(
		     &file_entry,
		     ( result == 1 ) ? error : NULL ) != 1 )
		{
			result = -1;
		}
	}
	return( result );
}

/* Tests the mount handle functions with failing memory and read/write lock functions
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_handle_failing_functions(
     void )
{
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int *fault_counter           = NULL;
	int fault_triggered          = 0;
	int fault_type               = 0;
	int operation                = 0;
	int result                   = 0;
	int test_number              = 0;

	result = vshadow_test_tools_create_volume_file(
	          _SYSTEM_STRING( "vshadow_test_tools_mount_handle_faults.raw" ) );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vshadow_test_tools_create_non_vss_file(
	          _SYSTEM_STRING( "vshadow_test_tools_mount_handle_non_vss.raw" ) );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( operation = 0;
	     operation < 4;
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
					result = mount_handle_initialize(
					          &mount_handle,
					          &error );

					VSHADOW_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

#if defined( WINAPI )
					result = mount_handle_set_path_prefix(
					          mount_handle,
					          _SYSTEM_STRING( "\\vss" ),
					          5,
					          &error );

#else
					result = mount_handle_set_path_prefix(
					          mount_handle,
					          _SYSTEM_STRING( "/vss" ),
					          5,
					          &error );

#endif
					VSHADOW_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				if( operation >= 2 )
				{
					result = mount_handle_open(
					          mount_handle,
					          _SYSTEM_STRING( "vshadow_test_tools_mount_handle_faults.raw" ),
					          &error );

					VSHADOW_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				*fault_counter = test_number;

				result = vshadow_test_tools_mount_handle_perform_operation(
				          &mount_handle,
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
				if( mount_handle != NULL )
				{
					if( operation >= 2 )
					{
						result = mount_handle_close(
						          mount_handle,
						          &error );

						VSHADOW_TEST_ASSERT_EQUAL_INT(
						 "result",
						 result,
						 0 );
					}
					result = mount_handle_free(
					          &mount_handle,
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
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

/* Tests the mount_handle_signal_abort function with a volume that cannot be signalled
 * and mount_handle_open with a negative volume offset
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_handle_signal_abort_failing(
     void )
{
	/* A volume without an IO handle
	 */
	uint64_t volume_data[ 128 ];

	libcerror_error_t *error     = NULL;
	libvshadow_volume_t *volume  = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  volume_data,
	  0,
	  1024 ) );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	volume                                    = mount_handle->file_system->vshadow_volume;
	mount_handle->file_system->vshadow_volume = (libvshadow_volume_t *) volume_data;

	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	mount_handle->file_system->vshadow_volume = volume;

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
	mount_handle->volume_offset = -1;

	result = mount_handle_open(
	          mount_handle,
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

	result = mount_handle_free(
	          &mount_handle,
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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the error paths of the mount_handle_open and mount_handle_close functions
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_handle_open_close_errors(
     void )
{
	libbfio_handle_t *original_file_io_handle = NULL;
	libcdata_array_t *stores_array            = NULL;
	libcerror_error_t *error                  = NULL;
	mount_file_system_t *file_system          = NULL;
	mount_handle_t *mount_handle              = NULL;
	uint8_t *volume_data                      = NULL;
	int result                                = 0;

	result = vshadow_test_tools_create_volume_file(
	          _SYSTEM_STRING( "vshadow_test_tools_mh_errors.raw" ) );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Create a volume with a damaged catalog
	 */
	volume_data = (uint8_t *) memory_allocate(
	                           VSHADOW_TEST_DATA_VOLUME_SIZE );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	result = vshadow_test_data_create_volume(
	          volume_data,
	          VSHADOW_TEST_DATA_VOLUME_SIZE );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	volume_data[ 0x4000 ] = 0;

	result = vshadow_test_data_write_file(
	          "vshadow_test_tools_mh_errors_damaged.raw",
	          volume_data,
	          VSHADOW_TEST_DATA_VOLUME_SIZE );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 volume_data );

	volume_data = NULL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test opening with a missing file system
	 */
	file_system               = mount_handle->file_system;
	mount_handle->file_system = NULL;

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "vshadow_test_tools_mh_errors.raw" ),
	          &error );

	mount_handle->file_system = file_system;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test opening a volume with a damaged catalog
	 */
	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "vshadow_test_tools_mh_errors_damaged.raw" ),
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

	/* Test closing with a file IO handle that cannot be closed or freed
	 */
	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "vshadow_test_tools_mh_errors.raw" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	original_file_io_handle      = mount_handle->file_io_handle;
	mount_handle->file_io_handle = NULL;

	result = vshadow_test_data_create_failing_file_io_handle(
	          &( mount_handle->file_io_handle ),
	          1,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_close(
	          mount_handle,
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

	/* The file IO handle that cannot be closed remains in the mount handle
	 */
	result = libbfio_handle_free(
	          &( mount_handle->file_io_handle ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbfio_handle_free(
	          &original_file_io_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test closing with a file IO handle that can be closed but not freed
	 */
	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "vshadow_test_tools_mh_errors.raw" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	original_file_io_handle      = mount_handle->file_io_handle;
	mount_handle->file_io_handle = NULL;

	result = vshadow_test_data_create_failing_file_io_handle(
	          &( mount_handle->file_io_handle ),
	          0,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "mount_handle->file_io_handle",
	 mount_handle->file_io_handle );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfio_handle_free(
	          &original_file_io_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test closing with a missing stores array
	 */
	stores_array                            = mount_handle->file_system->stores_array;
	mount_handle->file_system->stores_array = NULL;

	result = mount_handle_close(
	          mount_handle,
	          &error );

	mount_handle->file_system->stores_array = stores_array;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          &mount_handle,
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
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	if( original_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &original_file_io_handle,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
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
	 "mount_handle_open and mount_handle_close errors",
	 vshadow_test_tools_mount_handle_open_close_errors );

	VSHADOW_TEST_RUN(
	 "mount_handle_system_string_copy_from_64_bit_in_decimal",
	 vshadow_test_tools_mount_handle_system_string_copy_from_64_bit_in_decimal );

	VSHADOW_TEST_RUN(
	 "mount_handle_initialize",
	 vshadow_test_tools_mount_handle_initialize );

	VSHADOW_TEST_RUN(
	 "mount_handle_operations",
	 vshadow_test_tools_mount_handle_operations );

#if defined( HAVE_VSHADOW_TEST_MEMORY )

	VSHADOW_TEST_RUN(
	 "mount_handle_failing_functions",
	 vshadow_test_tools_mount_handle_failing_functions );

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

	VSHADOW_TEST_RUN(
	 "mount_handle_signal_abort with failing volume",
	 vshadow_test_tools_mount_handle_signal_abort_failing );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
