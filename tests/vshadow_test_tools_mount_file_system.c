/*
 * Tools mount_file_system type test program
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

#include "vshadow_test_function_hooks.h"
#include "vshadow_test_libcerror.h"
#include "vshadow_test_libvshadow.h"
#include "vshadow_test_macros.h"
#include "vshadow_test_memory.h"
#include "vshadow_test_tools_data.h"
#include "vshadow_test_unused.h"

#include "../vshadowtools/mount_file_system.h"

/* Tests the mount_file_system_initialize function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_file_system_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_VSHADOW_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 4;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "file_system",
	 file_system );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

	/* Test error cases
	 */
	result = mount_file_system_initialize(
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	file_system = (mount_file_system_t *) 0x12345678UL;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	file_system = NULL;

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

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( vshadow_test_malloc_attempts_before_fail != -1 )
		{
			vshadow_test_malloc_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		vshadow_test_memset_attempts_before_fail = test_number;

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( vshadow_test_memset_attempts_before_fail != -1 )
		{
			vshadow_test_memset_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system_free function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_file_system_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = mount_file_system_free(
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

/* Tests the mount_file_system getters, setters, store and path operations
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_file_system_operations(
     void )
{
	system_character_t path[ 32 ];

	libcerror_error_t *error             = NULL;
	libvshadow_store_t *retrieved_store  = NULL;
	libvshadow_store_t *store0           = NULL;
	libvshadow_store_t *store1           = NULL;
	libvshadow_volume_t *retrieved_vol   = NULL;
	libvshadow_volume_t *volume          = NULL;
	mount_file_system_t *file_system     = NULL;
	uint64_t mounted_timestamp           = 0;
	int compare_result                   = 0;
	int number_of_stores                 = 0;
	int result                           = 0;

	result = vshadow_test_tools_create_volume_file(
	          _SYSTEM_STRING( "vshadow_test_tools_mfs_volume.raw" ) );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvshadow_volume_initialize(
	          &volume,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvshadow_volume_open_wide(
	          volume,
	          _SYSTEM_STRING( "vshadow_test_tools_mfs_volume.raw" ),
	          LIBVSHADOW_OPEN_READ,
	          &error );
#else
	result = libvshadow_volume_open(
	          volume,
	          "vshadow_test_tools_mfs_volume.raw",
	          LIBVSHADOW_OPEN_READ,
	          &error );
#endif
	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvshadow_volume_get_store(
	          volume,
	          0,
	          &store0,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvshadow_volume_get_store(
	          volume,
	          1,
	          &store1,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal_abort without volume, with volume, and with NULL
	 */
	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_signal_abort(
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_volume and get_volume
	 */
	result = mount_file_system_set_volume(
	          file_system,
	          volume,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_set_volume(
	          NULL,
	          volume,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_volume(
	          file_system,
	          &retrieved_vol,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "retrieved_vol",
	 retrieved_vol );

	result = mount_file_system_get_volume(
	          NULL,
	          &retrieved_vol,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_volume(
	          file_system,
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_mounted_timestamp
	 */
	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          &mounted_timestamp,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_mounted_timestamp(
	          NULL,
	          &mounted_timestamp,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_store_by_path and get_path_from_store_index before path_prefix is set
	 */
	result = mount_file_system_get_store_by_path(
	          file_system,
	          _SYSTEM_STRING( "/vss1" ),
	          5,
	          &retrieved_store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_path_from_store_index(
	          file_system,
	          0,
	          path,
	          32,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_path_prefix error cases and regular case
	 */
	result = mount_file_system_set_path_prefix(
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

	result = mount_file_system_set_path_prefix(
	          file_system,
	          NULL,
	          5,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/vss" ),
	          0,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/vss" ),
	          (size_t) ( SSIZE_MAX / sizeof( system_character_t ) ) + 1,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSHADOW_TEST_MEMORY )
	vshadow_test_malloc_attempts_before_fail = 0;

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/vss" ),
	          5,
	          &error );

	if( vshadow_test_malloc_attempts_before_fail != -1 )
	{
		vshadow_test_malloc_attempts_before_fail = -1;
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
#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/vss" ),
	          5,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Setting path_prefix a second time fails
	 */
	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/vss" ),
	          5,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test append_store, get_number_of_stores, get_store_by_index
	 */
	result = mount_file_system_append_store(
	          NULL,
	          store0,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_append_store(
	          file_system,
	          store0,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_append_store(
	          file_system,
	          store1,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_number_of_stores(
	          file_system,
	          &number_of_stores,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "number_of_stores",
	 number_of_stores,
	 2 );

	result = mount_file_system_get_number_of_stores(
	          NULL,
	          &number_of_stores,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_number_of_stores(
	          file_system,
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_store_by_index(
	          file_system,
	          0,
	          &retrieved_store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_store_by_index(
	          NULL,
	          0,
	          &retrieved_store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_store_by_index(
	          file_system,
	          99,
	          &retrieved_store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_store_by_path: root, valid store, invalid/missing paths, errors
	 */
	result = mount_file_system_get_store_by_path(
	          file_system,
	          _SYSTEM_STRING( "/" ),
	          1,
	          &retrieved_store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "retrieved_store",
	 retrieved_store );

	result = mount_file_system_get_store_by_path(
	          file_system,
	          _SYSTEM_STRING( "/vss1" ),
	          5,
	          &retrieved_store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "retrieved_store",
	 retrieved_store );

	result = mount_file_system_get_store_by_path(
	          file_system,
	          _SYSTEM_STRING( "/vss" ),
	          4,
	          &retrieved_store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_system_get_store_by_path(
	          file_system,
	          _SYSTEM_STRING( "/vss12345" ),
	          9,
	          &retrieved_store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_system_get_store_by_path(
	          file_system,
	          _SYSTEM_STRING( "/foo1" ),
	          5,
	          &retrieved_store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_system_get_store_by_path(
	          file_system,
	          _SYSTEM_STRING( "/vssx" ),
	          5,
	          &retrieved_store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_system_get_store_by_path(
	          file_system,
	          _SYSTEM_STRING( "/vss99" ),
	          6,
	          &retrieved_store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_store_by_path(
	          NULL,
	          _SYSTEM_STRING( "/vss1" ),
	          5,
	          &retrieved_store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_store_by_path(
	          file_system,
	          NULL,
	          5,
	          &retrieved_store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_store_by_path(
	          file_system,
	          _SYSTEM_STRING( "/vss1" ),
	          (size_t) SSIZE_MAX,
	          &retrieved_store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_store_by_path(
	          file_system,
	          _SYSTEM_STRING( "/vss1" ),
	          5,
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_path_from_store_index regular and error cases
	 */
	result = mount_file_system_get_path_from_store_index(
	          file_system,
	          0,
	          path,
	          32,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	compare_result = system_string_compare(
	                  path,
	                  _SYSTEM_STRING( "/vss1" ),
	                  5 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	result = mount_file_system_get_path_from_store_index(
	          NULL,
	          0,
	          path,
	          32,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_path_from_store_index(
	          file_system,
	          0,
	          NULL,
	          32,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_path_from_store_index(
	          file_system,
	          0,
	          path,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_path_from_store_index(
	          file_system,
	          0,
	          path,
	          4,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = mount_file_system_free(
	          &file_system,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvshadow_store_free(
	          &store1,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvshadow_store_free(
	          &store0,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvshadow_volume_close(
	          volume,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libvshadow_volume_free(
	          &volume,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( store1 != NULL )
	{
		libvshadow_store_free(
		 &store1,
		 NULL );
	}
	if( store0 != NULL )
	{
		libvshadow_store_free(
		 &store0,
		 NULL );
	}
	if( volume != NULL )
	{
		libvshadow_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the error cases of the mount file system functions
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_file_system_errors(
     void )
{
	/* A volume without an IO handle
	 */
	uint64_t volume_data[ 128 ];

	libcerror_error_t *error         = NULL;
	libcdata_array_t *stores_array   = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_VSHADOW_TEST_MEMORY )
	int number_of_stores             = 0;
	int store_index                  = 0;
#endif
#if defined( HAVE_VSHADOW_TEST_MEMORY ) && !defined( __OPTIMIZE__ )
	system_character_t path[ 32 ];
#endif

	/* Initialize test
	 */
	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  volume_data,
	  0,
	  1024 ) );

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal abort with a volume that cannot be signalled
	 */
	file_system->vshadow_volume = (libvshadow_volume_t *) volume_data;

	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

	file_system->vshadow_volume = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test functions with a missing stores array
	 */
	stores_array              = file_system->stores_array;
	file_system->stores_array = NULL;

	result = mount_file_system_append_store(
	          file_system,
	          (libvshadow_store_t *) volume_data,
	          &error );

	file_system->stores_array = stores_array;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSHADOW_TEST_MEMORY )

	/* Test append store with realloc failing
	 */
	for( store_index = 0;
	     store_index < 64;
	     store_index++ )
	{
		vshadow_test_realloc_attempts_before_fail = 0;

		result = mount_file_system_append_store(
		          file_system,
		          (libvshadow_store_t *) volume_data,
		          &error );

		if( vshadow_test_realloc_attempts_before_fail == -1 )
		{
			break;
		}
		vshadow_test_realloc_attempts_before_fail = -1;

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* The realloc failure cannot be triggered in every build
	 */
	if( error != NULL )
	{
		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
	result = mount_file_system_get_number_of_stores(
	          file_system,
	          &number_of_stores,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

#if defined( HAVE_VSHADOW_TEST_MEMORY ) && !defined( __OPTIMIZE__ )

	/* Test copying the path prefix with memcpy failing
	 */
	vshadow_test_memcpy_attempts_before_fail = 0;

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/vss" ),
	          5,
	          &error );

	if( vshadow_test_memcpy_attempts_before_fail != -1 )
	{
		vshadow_test_memcpy_attempts_before_fail = -1;
	}
	else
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

		result = mount_file_system_set_path_prefix(
		          file_system,
		          _SYSTEM_STRING( "/vss" ),
		          5,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}

	vshadow_test_memcpy_attempts_before_fail = 0;

	result = mount_file_system_get_path_from_store_index(
	          file_system,
	          0,
	          path,
	          32,
	          &error );

	if( vshadow_test_memcpy_attempts_before_fail != -1 )
	{
		vshadow_test_memcpy_attempts_before_fail = -1;
	}
	else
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

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) && !defined( __OPTIMIZE__ ) */

	/* Clean up
	 */
	result = mount_file_system_free(
	          &file_system,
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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

#if defined( VSHADOW_TEST_FUNCTION_HOOKS ) && defined( HAVE_CLOCK_GETTIME )

/* Tests the mount_file_system_initialize function with clock_gettime failing
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_file_system_initialize_failing_clock_gettime(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

	vshadow_test_clock_gettime_attempts_before_fail = 0;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	if( vshadow_test_clock_gettime_attempts_before_fail != -1 )
	{
		vshadow_test_clock_gettime_attempts_before_fail = -1;

		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	else
	{
		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "file_system",
		 file_system );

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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( VSHADOW_TEST_FUNCTION_HOOKS ) && defined( HAVE_CLOCK_GETTIME ) */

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
	 "mount_file_system_initialize",
	 vshadow_test_tools_mount_file_system_initialize );

	VSHADOW_TEST_RUN(
	 "mount_file_system_free",
	 vshadow_test_tools_mount_file_system_free );

	VSHADOW_TEST_RUN(
	 "mount_file_system_operations",
	 vshadow_test_tools_mount_file_system_operations );

	VSHADOW_TEST_RUN(
	 "mount_file_system_errors",
	 vshadow_test_tools_mount_file_system_errors );

#if defined( VSHADOW_TEST_FUNCTION_HOOKS ) && defined( HAVE_CLOCK_GETTIME )

	VSHADOW_TEST_RUN(
	 "mount_file_system_initialize with clock_gettime failing",
	 vshadow_test_tools_mount_file_system_initialize_failing_clock_gettime );

#endif /* defined( VSHADOW_TEST_FUNCTION_HOOKS ) && defined( HAVE_CLOCK_GETTIME ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
