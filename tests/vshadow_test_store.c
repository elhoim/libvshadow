/*
 * Library store type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vshadow_test_data.h"
#include "vshadow_test_functions.h"
#include "vshadow_test_getopt.h"
#include "vshadow_test_libcdata.h"
#include "vshadow_test_libcerror.h"
#include "vshadow_test_libvshadow.h"
#include "vshadow_test_macros.h"
#include "vshadow_test_memory.h"
#include "vshadow_test_rwlock.h"
#include "vshadow_test_unused.h"

#include "../libvshadow/libvshadow_store.h"
#include "../libvshadow/libvshadow_store_descriptor.h"
#include "../libvshadow/libvshadow_volume.h"

#if !defined( LIBVSHADOW_HAVE_BFIO )

LIBVSHADOW_EXTERN \
int libvshadow_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBVSHADOW_EXTERN \
int libvshadow_volume_open_file_io_handle(
     libvshadow_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libvshadow_error_t **error );

LIBVSHADOW_EXTERN \
ssize_t libvshadow_store_read_buffer_from_file_io_handle(
         libvshadow_store_t *store,
         libbfio_handle_t *file_io_handle,
         void *buffer,
         size_t buffer_size,
         libvshadow_error_t **error );

#endif /* !defined( LIBVSHADOW_HAVE_BFIO ) */

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make vshadow_test_store generate verbose output
#define VSHADOW_TEST_STORE_VERBOSE
 */

/* Creates and opens a source volume
 * Returns 1 if successful or -1 on error
 */
int vshadow_test_volume_open_source(
     libvshadow_volume_t **volume,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "vshadow_test_volume_open_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libvshadow_volume_initialize(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize volume.",
		 function );

		goto on_error;
	}
	result = libvshadow_volume_open_file_io_handle(
	          *volume,
	          file_io_handle,
	          LIBVSHADOW_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open volume.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *volume != NULL )
	{
		libvshadow_volume_free(
		 volume,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source volume
 * Returns 1 if successful or -1 on error
 */
int vshadow_test_volume_close_source(
     libvshadow_volume_t **volume,
     libcerror_error_t **error )
{
	static char *function = "vshadow_test_volume_close_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( libvshadow_volume_close(
	     *volume,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close volume.",
		 function );

		result = -1;
	}
	if( libvshadow_volume_free(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free volume.",
		 function );

		result = -1;
	}
	return( result );
}


#if defined( __GNUC__ ) && !defined( LIBVSHADOW_DLL_IMPORT )

/* Tests the libvshadow_store_initialize function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_initialize(
     void )
{
	libcerror_error_t *error                        = NULL;
	libvshadow_internal_volume_t *internal_volume   = NULL;
	libvshadow_store_descriptor_t *store_descriptor = NULL;
	libvshadow_store_t *store                       = NULL;
	libvshadow_volume_t *volume                     = NULL;
	int entry_index                                 = 0;
	int result                                      = 0;

#if defined( HAVE_VSHADOW_TEST_MEMORY )
	int number_of_malloc_fail_tests                 = 2;
	int number_of_memset_fail_tests                 = 1;
	int test_number                                 = 0;
#endif

	/* Initialize test
	 */
	result = libvshadow_volume_initialize(
	          &volume,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_volume = (libvshadow_internal_volume_t *) volume;

	result = libvshadow_store_descriptor_initialize(
	          &store_descriptor,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "store_descriptor",
	 store_descriptor );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_append_entry(
	          internal_volume->store_descriptors_array,
	          &entry_index,
	          (intptr_t *) store_descriptor,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	store_descriptor = NULL;

	/* Test store initialization
	 */
	result = libvshadow_store_initialize(
	          &store,
	          internal_volume->io_handle,
	          NULL,
	          internal_volume,
	          0,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "store",
	 store );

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

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "store",
	 store );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvshadow_store_initialize(
	          NULL,
	          internal_volume->io_handle,
	          NULL,
	          internal_volume,
	          0,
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

	store = (libvshadow_store_t *) 0x12345678UL;

	result = libvshadow_store_initialize(
	          &store,
	          internal_volume->io_handle,
	          NULL,
	          internal_volume,
	          0,
	          &error );

	store = NULL;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvshadow_store_initialize(
	          &store,
	          NULL,
	          NULL,
	          internal_volume,
	          0,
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

	result = libvshadow_store_initialize(
	          &store,
	          internal_volume->io_handle,
	          NULL,
	          NULL,
	          0,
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

	result = libvshadow_store_initialize(
	          &store,
	          internal_volume->io_handle,
	          NULL,
	          internal_volume,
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

#if defined( HAVE_VSHADOW_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvshadow_store_initialize with malloc failing
		 */
		vshadow_test_malloc_attempts_before_fail = test_number;

		result = libvshadow_store_initialize(
		          &store,
		          internal_volume->io_handle,
		          NULL,
		          internal_volume,
		          0,
		          &error );

		if( vshadow_test_malloc_attempts_before_fail != -1 )
		{
			vshadow_test_malloc_attempts_before_fail = -1;

			if( store != NULL )
			{
				libvshadow_store_free(
				 &store,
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
			 "store",
			 store );

			VSHADOW_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libvshadow_store_initialize with memset failing
		 */
		vshadow_test_memset_attempts_before_fail = test_number;

		result = libvshadow_store_initialize(
		          &store,
		          internal_volume->io_handle,
		          NULL,
		          internal_volume,
		          0,
		          &error );

		if( vshadow_test_memset_attempts_before_fail != -1 )
		{
			vshadow_test_memset_attempts_before_fail = -1;

			if( store != NULL )
			{
				libvshadow_store_free(
				 &store,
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
			 "store",
			 store );

			VSHADOW_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libvshadow_volume_free(
	          &volume,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	if( store_descriptor != NULL )
	{
		libvshadow_store_descriptor_free(
		 &store_descriptor,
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

#endif /* defined( __GNUC__ ) && !defined( LIBVSHADOW_DLL_IMPORT ) */

/* Tests the libvshadow_store_free function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvshadow_store_free(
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

/* Tests the libvshadow_store_read_buffer function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_read_buffer(
     libvshadow_store_t *store )
{
	uint8_t buffer[ 16 ];

	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	int result               = 0;

	/* Determine size
	 */
	result = libvshadow_store_get_volume_size(
	          store,
	          &size,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libvshadow_store_seek_offset(
	          store,
	          0,
	          SEEK_SET,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	if( size > 16 )
	{
		read_count = libvshadow_store_read_buffer(
		              store,
		              buffer,
		              16,
		              &error );

		VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 16 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read 0 bytes
		 */
		read_count = libvshadow_store_read_buffer(
		              store,
		              buffer,
		              0,
		              &error );

		VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read on size boundary
		 */
		offset = libvshadow_store_seek_offset(
		          store,
		          (off64_t) ( size - 8 ),
		          SEEK_SET,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) ( size - 8 ) );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_count = libvshadow_store_read_buffer(
		              store,
		              buffer,
		              16,
		              &error );

		VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read beyond size boundary
		 */
		read_count = libvshadow_store_read_buffer(
		              store,
		              buffer,
		              16,
		              &error );

		VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}

	/* Reset offset to 0
	 */
	offset = libvshadow_store_seek_offset(
	          store,
	          0,
	          SEEK_SET,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libvshadow_store_read_buffer(
	              NULL,
	              buffer,
	              16,
	              &error );

	VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvshadow_store_read_buffer(
	              store,
	              NULL,
	              16,
	              &error );

	VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvshadow_store_read_buffer(
	              store,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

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

/* Tests the libvshadow_store_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_seek_offset(
     libvshadow_store_t *store )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	off64_t offset           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvshadow_store_get_volume_size(
	          store,
	          &size,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libvshadow_store_seek_offset(
	          store,
	          1024,
	          SEEK_SET,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1024 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libvshadow_store_seek_offset(
	          store,
	          -512,
	          SEEK_CUR,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 512 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libvshadow_store_seek_offset(
	          store,
	          0,
	          SEEK_END,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) size );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libvshadow_store_seek_offset(
	          store,
	          (off64_t) ( size + 512 ),
	          SEEK_SET,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) ( size + 512 ) );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libvshadow_store_seek_offset(
	          store,
	          0,
	          SEEK_SET,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libvshadow_store_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libvshadow_store_seek_offset(
	          store,
	          -1,
	          SEEK_SET,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libvshadow_store_seek_offset(
	          store,
	          -1,
	          SEEK_CUR,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	offset = libvshadow_store_seek_offset(
	          store,
	          (off64_t) ( -1 * ( size + 1 ) ),
	          SEEK_END,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libvshadow_store_seek_offset(
	          store,
	          0,
	          -1,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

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

/* Tests the libvshadow_store_get_offset function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_get_offset(
     libvshadow_store_t *store )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvshadow_store_get_offset(
	          store,
	          &offset,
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
	result = libvshadow_store_get_offset(
	          NULL,
	          &offset,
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

	result = libvshadow_store_get_offset(
	          store,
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

/* Tests the libvshadow_store_get_size function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_get_size(
     libvshadow_store_t *store )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvshadow_store_get_size(
	          store,
	          &size,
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
	result = libvshadow_store_get_size(
	          NULL,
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

	result = libvshadow_store_get_size(
	          store,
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

/* Tests the libvshadow_store_get_volume_size function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_get_volume_size(
     libvshadow_store_t *store )
{
	libcerror_error_t *error = NULL;
	size64_t volume_size     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvshadow_store_get_volume_size(
	          store,
	          &volume_size,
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
	result = libvshadow_store_get_volume_size(
	          NULL,
	          &volume_size,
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

	result = libvshadow_store_get_volume_size(
	          store,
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

/* Tests the libvshadow_store_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_get_identifier(
     libvshadow_store_t *store )
{
	uint8_t guid_data[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvshadow_store_get_identifier(
	          store,
	          guid_data,
	          16,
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
	result = libvshadow_store_get_identifier(
	          NULL,
	          guid_data,
	          16,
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

	result = libvshadow_store_get_identifier(
	          store,
	          NULL,
	          16,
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

	result = libvshadow_store_get_identifier(
	          store,
	          guid_data,
	          0,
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

	result = libvshadow_store_get_identifier(
	          store,
	          guid_data,
	          (size_t) SSIZE_MAX + 1,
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

/* Tests the libvshadow_store_get_creation_time function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_get_creation_time(
     libvshadow_store_t *store )
{
	libcerror_error_t *error = NULL;
	uint64_t filetime        = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvshadow_store_get_creation_time(
	          store,
	          &filetime,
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
	result = libvshadow_store_get_creation_time(
	          NULL,
	          &filetime,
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

	result = libvshadow_store_get_creation_time(
	          store,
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

/* Tests the libvshadow_store_get_copy_identifier function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_get_copy_identifier(
     libvshadow_store_t *store )
{
	uint8_t guid_data[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvshadow_store_get_copy_identifier(
	          store,
	          guid_data,
	          16,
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
	result = libvshadow_store_get_copy_identifier(
	          NULL,
	          guid_data,
	          16,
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

	result = libvshadow_store_get_copy_identifier(
	          store,
	          NULL,
	          16,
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

	result = libvshadow_store_get_copy_identifier(
	          store,
	          guid_data,
	          0,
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

	result = libvshadow_store_get_copy_identifier(
	          store,
	          guid_data,
	          (size_t) SSIZE_MAX + 1,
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

/* Tests the libvshadow_store_get_copy_set_identifier function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_get_copy_set_identifier(
     libvshadow_store_t *store )
{
	uint8_t guid_data[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvshadow_store_get_copy_set_identifier(
	          store,
	          guid_data,
	          16,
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
	result = libvshadow_store_get_copy_set_identifier(
	          NULL,
	          guid_data,
	          16,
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

	result = libvshadow_store_get_copy_set_identifier(
	          store,
	          NULL,
	          16,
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

	result = libvshadow_store_get_copy_set_identifier(
	          store,
	          guid_data,
	          0,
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

	result = libvshadow_store_get_copy_set_identifier(
	          store,
	          guid_data,
	          (size_t) SSIZE_MAX + 1,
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

/* Tests the libvshadow_store_get_number_of_blocks function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_get_number_of_blocks(
     libvshadow_store_t *store )
{
	libcerror_error_t *error = NULL;
	int number_of_blocks     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvshadow_store_get_number_of_blocks(
	          store,
	          &number_of_blocks,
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
	result = libvshadow_store_get_number_of_blocks(
	          NULL,
	          &number_of_blocks,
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

	result = libvshadow_store_get_number_of_blocks(
	          store,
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

/* Tests the libvshadow_store_has_in_volume_data function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_has_in_volume_data(
     libvshadow_store_t *store )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvshadow_store_has_in_volume_data(
	          store,
	          &error );

	VSHADOW_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvshadow_store_has_in_volume_data(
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

/* Tests the libvshadow_store_read_buffer_from_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_read_buffer_from_file_io_handle(
     libvshadow_store_t *store,
     libbfio_handle_t *file_io_handle )
{
	uint8_t buffer[ 16 ];

	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	int result               = 0;

	/* Determine size
	 */
	result = libvshadow_store_get_volume_size(
	          store,
	          &size,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libvshadow_store_seek_offset(
	          store,
	          0,
	          SEEK_SET,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	if( size > 16 )
	{
		read_count = libvshadow_store_read_buffer_from_file_io_handle(
		              store,
		              file_io_handle,
		              buffer,
		              16,
		              &error );

		VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 16 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Reset offset to 0
	 */
	offset = libvshadow_store_seek_offset(
	          store,
	          0,
	          SEEK_SET,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libvshadow_store_read_buffer_from_file_io_handle(
	              NULL,
	              file_io_handle,
	              buffer,
	              16,
	              &error );

	VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvshadow_store_read_buffer_from_file_io_handle(
	              store,
	              file_io_handle,
	              NULL,
	              16,
	              &error );

	VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvshadow_store_read_buffer_from_file_io_handle(
	              store,
	              file_io_handle,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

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

/* Tests the libvshadow_store_read_buffer_at_offset function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_read_buffer_at_offset(
     libvshadow_store_t *store )
{
	uint8_t buffer[ 16 ];

	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	int result               = 0;

	/* Determine size
	 */
	result = libvshadow_store_get_volume_size(
	          store,
	          &size,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	if( size > 16 )
	{
		read_count = libvshadow_store_read_buffer_at_offset(
		              store,
		              buffer,
		              16,
		              0,
		              &error );

		VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 16 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_count = libvshadow_store_read_buffer_at_offset(
		              store,
		              buffer,
		              16,
		              (off64_t) ( size - 8 ),
		              &error );

		VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_count = libvshadow_store_read_buffer_at_offset(
		              store,
		              buffer,
		              16,
		              (off64_t) size,
		              &error );

		VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Reset offset to 0
	 */
	offset = libvshadow_store_seek_offset(
	          store,
	          0,
	          SEEK_SET,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libvshadow_store_read_buffer_at_offset(
	              NULL,
	              buffer,
	              16,
	              0,
	              &error );

	VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvshadow_store_read_buffer_at_offset(
	              store,
	              NULL,
	              16,
	              0,
	              &error );

	VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvshadow_store_read_buffer_at_offset(
	              store,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              &error );

	VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libvshadow_store_read_buffer_at_offset(
	              store,
	              buffer,
	              16,
	              -1,
	              &error );

	VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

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

/* Tests the libvshadow_store_get_attribute_flags function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_get_attribute_flags(
     libvshadow_store_t *store )
{
	libcerror_error_t *error = NULL;
	uint32_t attribute_flags = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvshadow_store_get_attribute_flags(
	          store,
	          &attribute_flags,
	          &error );

	VSHADOW_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvshadow_store_get_attribute_flags(
	          NULL,
	          &attribute_flags,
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

	result = libvshadow_store_get_attribute_flags(
	          store,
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

/* Tests the libvshadow_store_get_block_by_index function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_get_block_by_index(
     libvshadow_store_t *store )
{
	libcerror_error_t *error  = NULL;
	libvshadow_block_t *block = NULL;
	int number_of_blocks      = 0;
	int result                = 0;

	/* Determine number of blocks
	 */
	result = libvshadow_store_get_number_of_blocks(
	          store,
	          &number_of_blocks,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	if( number_of_blocks > 0 )
	{
		result = libvshadow_store_get_block_by_index(
		          store,
		          0,
		          &block,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_IS_NOT_NULL(
		 "block",
		 block );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test error case where *block is already set
		 */
		result = libvshadow_store_get_block_by_index(
		          store,
		          0,
		          &block,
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

		result = libvshadow_block_free(
		          &block,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "block",
		 block );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libvshadow_store_get_block_by_index(
	          NULL,
	          0,
	          &block,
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

	result = libvshadow_store_get_block_by_index(
	          store,
	          -1,
	          &block,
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

	result = libvshadow_store_get_block_by_index(
	          store,
	          0,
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
	if( block != NULL )
	{
		libvshadow_block_free(
		 &block,
		 NULL );
	}
	return( 0 );
}

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

/* Opens a synthetic volume stored in memory
 * Returns 1 if successful or -1 on error
 */
int vshadow_test_store_open_synthetic_volume(
     uint8_t *volume_data,
     libbfio_handle_t **file_io_handle,
     libvshadow_volume_t **volume,
     libcerror_error_t **error )
{
	if( vshadow_test_data_create_volume(
	     volume_data,
	     VSHADOW_TEST_DATA_VOLUME_SIZE ) != 1 )
	{
		return( -1 );
	}
	if( libbfio_memory_range_initialize(
	     file_io_handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libbfio_memory_range_set(
	     *file_io_handle,
	     volume_data,
	     VSHADOW_TEST_DATA_VOLUME_SIZE,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libvshadow_volume_initialize(
	     volume,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libvshadow_volume_open_file_io_handle(
	     *volume,
	     *file_io_handle,
	     LIBVSHADOW_OPEN_READ,
	     error ) != 1 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests reading the values and data of the stores of a synthetic volume
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_synthetic_volume(
     void )
{
	/* The first byte of the data of the blocks at 0x30000 up to 0x40000
	 */
	uint8_t expected_data[ 2 ][ 4 ] = {
		{ 0x55, 0x66, 0x66, 0xa3 },
		{ 0xa0, 0x00, 0x66, 0x77 } };

	uint8_t buffer[ 2048 ];
	uint8_t identifier[ 16 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvshadow_block_t *block        = NULL;
	libvshadow_store_t *store        = NULL;
	libvshadow_volume_t *volume      = NULL;
	uint8_t *volume_data             = NULL;
	size64_t size                    = 0;
	ssize_t read_count               = 0;
	off64_t offset                   = 0;
	off64_t original_offset          = 0;
	off64_t relative_offset          = 0;
	uint64_t creation_time           = 0;
	uint32_t attribute_flags         = 0;
	uint32_t bitmap                  = 0;
	uint32_t flags                   = 0;
	int block_index                  = 0;
	int number_of_blocks             = 0;
	int result                       = 0;
	int store_index                  = 0;

	volume_data = (uint8_t *) memory_allocate(
	                           VSHADOW_TEST_DATA_VOLUME_SIZE );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	result = vshadow_test_store_open_synthetic_volume(
	          volume_data,
	          &file_io_handle,
	          &volume,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( store_index = 0;
	     store_index < 2;
	     store_index++ )
	{
		result = libvshadow_volume_get_store(
		          volume,
		          store_index,
		          &store,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvshadow_store_has_in_volume_data(
		          store,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvshadow_store_get_size(
		          store,
		          &size,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_EQUAL_UINT64(
		 "size",
		 size,
		 (uint64_t) VSHADOW_TEST_DATA_VOLUME_SIZE );

		result = libvshadow_store_get_volume_size(
		          store,
		          &size,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_EQUAL_UINT64(
		 "size",
		 size,
		 (uint64_t) VSHADOW_TEST_DATA_VOLUME_SIZE );

		result = libvshadow_store_get_identifier(
		          store,
		          identifier,
		          16,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_EQUAL_UINT8(
		 "identifier[ 0 ]",
		 identifier[ 0 ],
		 (uint8_t) ( 0x11 + ( store_index * 0x10 ) ) );

		result = libvshadow_store_get_creation_time(
		          store,
		          &creation_time,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_EQUAL_UINT64(
		 "creation_time",
		 creation_time,
		 (uint64_t) 130000000000000000ULL + store_index );

		result = libvshadow_store_get_copy_identifier(
		          store,
		          identifier,
		          16,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_EQUAL_UINT8(
		 "identifier[ 0 ]",
		 identifier[ 0 ],
		 (uint8_t) ( 0x12 + ( store_index * 0x10 ) ) );

		result = libvshadow_store_get_copy_set_identifier(
		          store,
		          identifier,
		          16,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_EQUAL_UINT8(
		 "identifier[ 0 ]",
		 identifier[ 0 ],
		 (uint8_t) ( 0x13 + ( store_index * 0x10 ) ) );

		result = libvshadow_store_get_attribute_flags(
		          store,
		          &attribute_flags,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_EQUAL_UINT32(
		 "attribute_flags",
		 attribute_flags,
		 (uint32_t) 0x0042000dUL );

		result = libvshadow_store_get_number_of_blocks(
		          store,
		          &number_of_blocks,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "number_of_blocks",
		 number_of_blocks,
		 2 );

		result = libvshadow_store_get_block_by_index(
		          store,
		          1,
		          &block,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvshadow_block_get_values(
		          block,
		          &original_offset,
		          &relative_offset,
		          &offset,
		          &flags,
		          &bitmap,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_EQUAL_INT64(
		 "original_offset",
		 (int64_t) original_offset,
		 (int64_t) ( ( store_index == 0 ) ? 0x34000 : 0x3c000 ) );

		VSHADOW_TEST_ASSERT_EQUAL_INT64(
		 "relative_offset",
		 (int64_t) relative_offset,
		 (int64_t) ( ( store_index == 0 ) ? 0x38000 : 0 ) );

		VSHADOW_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) ( ( store_index == 0 ) ? 0 : 0x2c000 ) );

		VSHADOW_TEST_ASSERT_EQUAL_UINT32(
		 "flags",
		 flags,
		 (uint32_t) ( ( store_index == 0 ) ? 1 : 2 ) );

		VSHADOW_TEST_ASSERT_EQUAL_UINT32(
		 "bitmap",
		 bitmap,
		 (uint32_t) ( ( store_index == 0 ) ? 0 : 3 ) );

		result = libvshadow_block_free(
		          &block,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		for( block_index = 0;
		     block_index < 4;
		     block_index++ )
		{
			read_count = libvshadow_store_read_buffer_at_offset(
			              store,
			              buffer,
			              2048,
			              (off64_t) 0x30000 + ( block_index * 0x4000 ),
			              &error );

			VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
			 "read_count",
			 read_count,
			 (ssize_t) 2048 );

			VSHADOW_TEST_ASSERT_EQUAL_UINT8(
			 "buffer[ 0 ]",
			 buffer[ 0 ],
			 expected_data[ store_index ][ block_index ] );

			VSHADOW_TEST_ASSERT_EQUAL_UINT8(
			 "buffer[ 1023 ]",
			 buffer[ 1023 ],
			 expected_data[ store_index ][ block_index ] );

			/* Only the first 1024 bytes of the block at 0x3c000 are overlayed
			 */
			VSHADOW_TEST_ASSERT_EQUAL_UINT8(
			 "buffer[ 1024 ]",
			 buffer[ 1024 ],
			 (uint8_t) ( ( ( store_index == 1 ) && ( block_index == 3 ) ) ? 0xa3 : expected_data[ store_index ][ block_index ] ) );
		}
		result = libvshadow_store_get_offset(
		          store,
		          &offset,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) 0x3c800 );

		result = libvshadow_store_free(
		          &store,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libvshadow_volume_free(
	          &volume,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( block != NULL )
	{
		libvshadow_block_free(
		 &block,
		 NULL );
	}
	if( store != NULL )
	{
		libvshadow_store_free(
		 &store,
		 NULL );
	}
	if( volume != NULL )
	{
		libvshadow_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBVSHADOW_DLL_IMPORT )

/* Tests the functions of a store that is missing its internal volume
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_missing_internal_volume(
     void )
{
	uint8_t data[ 16 ];

	libbfio_handle_t *file_io_handle            = NULL;
	libcerror_error_t *error                    = NULL;
	libvshadow_block_t *block                   = NULL;
	libvshadow_internal_store_t *internal_store = NULL;
	libvshadow_internal_volume_t *volume        = NULL;
	libvshadow_store_t *store                   = NULL;
	libvshadow_volume_t *safe_volume            = NULL;
	uint8_t *volume_data                        = NULL;
	size64_t size                               = 0;
	off64_t offset                              = 0;
	uint64_t value_64bit                        = 0;
	uint32_t value_32bit                        = 0;
	ssize_t read_count                          = 0;
	int number_of_blocks                        = 0;
	int result                                  = 0;

	volume_data = (uint8_t *) memory_allocate(
	                           VSHADOW_TEST_DATA_VOLUME_SIZE );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	result = vshadow_test_store_open_synthetic_volume(
	          volume_data,
	          &file_io_handle,
	          &safe_volume,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvshadow_volume_get_store(
	          safe_volume,
	          0,
	          &store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_store = (libvshadow_internal_store_t *) store;

	/* Test reading with a current offset out of bounds
	 */
	internal_store->current_offset = -1;

	read_count = libvshadow_internal_store_read_buffer_from_file_io_handle(
	              internal_store,
	              file_io_handle,
	              data,
	              16,
	              &error );

	VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_store->current_offset = 0;

	/* Test reading and seeking without a store
	 */
	read_count = libvshadow_internal_store_read_buffer_from_file_io_handle(
	              NULL,
	              file_io_handle,
	              data,
	              16,
	              &error );

	VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libvshadow_internal_store_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test the functions with a missing internal volume
	 */
	volume                          = internal_store->internal_volume;
	internal_store->internal_volume = NULL;

	read_count = libvshadow_internal_store_read_buffer_from_file_io_handle(
	              internal_store,
	              file_io_handle,
	              data,
	              16,
	              &error );

	VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libvshadow_internal_store_seek_offset(
	          internal_store,
	          0,
	          SEEK_SET,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvshadow_store_has_in_volume_data(
	          store,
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

	result = libvshadow_store_get_volume_size(
	          store,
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

	result = libvshadow_store_get_identifier(
	          store,
	          data,
	          16,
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

	result = libvshadow_store_get_creation_time(
	          store,
	          &value_64bit,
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

	result = libvshadow_store_get_copy_identifier(
	          store,
	          data,
	          16,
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

	result = libvshadow_store_get_copy_set_identifier(
	          store,
	          data,
	          16,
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

	result = libvshadow_store_get_attribute_flags(
	          store,
	          &value_32bit,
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

	result = libvshadow_store_get_number_of_blocks(
	          store,
	          &number_of_blocks,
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

	result = libvshadow_store_get_block_by_index(
	          store,
	          0,
	          &block,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "block",
	 block );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_store->internal_volume = volume;

	/* Clean up
	 */
	result = libvshadow_store_free(
	          &store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvshadow_volume_free(
	          &safe_volume,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 volume_data );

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
	if( safe_volume != NULL )
	{
		libvshadow_volume_free(
		 &safe_volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

/* Tests reading the newest store of a synthetic volume with different overlay bitmaps
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_overlay_bitmap(
     void )
{
	uint32_t bitmaps[ 3 ]        = { 0xffffffffUL, 0x00000001UL, 0x80000000UL };
	uint8_t expected_first[ 3 ]  = { 0x77, 0x77, 0xa3 };
	uint8_t expected_second[ 3 ] = { 0x77, 0xa3, 0xa3 };
	uint8_t expected_last[ 3 ]   = { 0x77, 0xa3, 0x77 };
	uint8_t buffer[ 0x4000 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvshadow_store_t *store        = NULL;
	libvshadow_volume_t *volume      = NULL;
	uint8_t *volume_data             = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;
	int test_number                  = 0;

	volume_data = (uint8_t *) memory_allocate(
	                           VSHADOW_TEST_DATA_VOLUME_SIZE );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		result = vshadow_test_store_open_synthetic_volume(
		          volume_data,
		          &file_io_handle,
		          &volume,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* The block list is read on the first access of the store
		 */
		byte_stream_copy_from_uint32_little_endian(
		 &( volume_data[ 0x18000 + 160 + 28 ] ),
		 bitmaps[ test_number ] );

		result = libvshadow_volume_get_store(
		          volume,
		          1,
		          &store,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		read_count = libvshadow_store_read_buffer_at_offset(
		              store,
		              buffer,
		              0x4000,
		              0x3c000,
		              &error );

		VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0x4000 );

		VSHADOW_TEST_ASSERT_EQUAL_UINT8(
		 "buffer[ 0 ]",
		 buffer[ 0 ],
		 expected_first[ test_number ] );

		VSHADOW_TEST_ASSERT_EQUAL_UINT8(
		 "buffer[ 512 ]",
		 buffer[ 512 ],
		 expected_second[ test_number ] );

		VSHADOW_TEST_ASSERT_EQUAL_UINT8(
		 "buffer[ 0x3dff ]",
		 buffer[ 0x3dff ],
		 (uint8_t) ( ( test_number == 0 ) ? 0x77 : 0xa3 ) );

		VSHADOW_TEST_ASSERT_EQUAL_UINT8(
		 "buffer[ 0x3e00 ]",
		 buffer[ 0x3e00 ],
		 expected_last[ test_number ] );

		result = libvshadow_store_free(
		          &store,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libvshadow_volume_free(
		          &volume,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	memory_free(
	 volume_data );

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
	if( volume != NULL )
	{
		libvshadow_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

/* Tests the store functions with missing store descriptor values
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_missing_descriptor_values(
     void )
{
	uint8_t buffer[ 16 ];

	libbfio_handle_t *file_io_handle                = NULL;
	libcdata_range_list_t *range_list               = NULL;
	libcerror_error_t *error                        = NULL;
	libvshadow_internal_store_t *internal_store     = NULL;
	libvshadow_store_descriptor_t *store_descriptor = NULL;
	libvshadow_store_t *store                       = NULL;
	libvshadow_volume_t *volume                     = NULL;
	uint8_t *volume_data                            = NULL;
	ssize_t read_count                              = 0;
	int result                                      = 0;

	volume_data = (uint8_t *) memory_allocate(
	                           VSHADOW_TEST_DATA_VOLUME_SIZE );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	result = vshadow_test_store_open_synthetic_volume(
	          volume_data,
	          &file_io_handle,
	          &volume,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvshadow_volume_get_store(
	          volume,
	          1,
	          &store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libvshadow_store_read_buffer_at_offset(
	              store,
	              buffer,
	              16,
	              0x30000,
	              &error );

	VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	internal_store   = (libvshadow_internal_store_t *) store;
	store_descriptor = internal_store->store_descriptor;

	/* Test reading with a missing block offset list
	 */
	range_list                          = store_descriptor->block_offset_list;
	store_descriptor->block_offset_list = NULL;

	read_count = libvshadow_store_read_buffer_at_offset(
	              store,
	              buffer,
	              16,
	              0x30000,
	              &error );

	store_descriptor->block_offset_list = range_list;

	VSHADOW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test with a missing store descriptor
	 */
	internal_store->store_descriptor = NULL;

	result = libvshadow_store_has_in_volume_data(
	          store,
	          &error );

	internal_store->store_descriptor = store_descriptor;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvshadow_store_free(
	          &store,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvshadow_volume_free(
	          &volume,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 volume_data );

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
	if( volume != NULL )
	{
		libvshadow_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBVSHADOW_DLL_IMPORT ) */

#if defined( HAVE_VSHADOW_TEST_MEMORY )

/* Performs an operation on a store
 * Returns 1 if successful or -1 on error
 */
int vshadow_test_store_perform_operation(
     libvshadow_volume_t *volume,
     libvshadow_store_t **store,
     int operation,
     libcerror_error_t **error )
{
	uint8_t buffer[ 16 ];

	libvshadow_block_t *block = NULL;
	size64_t size             = 0;
	off64_t offset            = 0;
	int number_of_blocks      = 0;
	int result                = -1;

	switch( operation )
	{
		case 0:
			result = libvshadow_volume_get_store(
			          volume,
			          0,
			          store,
			          error );

			break;

		case 1:
		case 12:
			result = libvshadow_store_get_number_of_blocks(
			          *store,
			          &number_of_blocks,
			          error );

			break;

		case 2:
			result = libvshadow_store_get_block_by_index(
			          *store,
			          0,
			          &block,
			          error );

			if( block != NULL )
			{
				libvshadow_block_free(
				 &block,
				 NULL );
			}
			break;

		/* Read a block that is forwarded to the next store
		 */
		case 3:
			if( libvshadow_store_read_buffer_at_offset(
			     *store,
			     buffer,
			     16,
			     0x34000,
			     error ) == 16 )
			{
				result = 1;
			}
			break;

		/* Read a block that is not defined by either of the stores
		 */
		case 4:
			if( libvshadow_store_read_buffer_at_offset(
			     *store,
			     buffer,
			     16,
			     0x3c000,
			     error ) == 16 )
			{
				result = 1;
			}
			break;

		case 5:
			if( libvshadow_store_read_buffer(
			     *store,
			     buffer,
			     16,
			     error ) == 16 )
			{
				result = 1;
			}
			break;

		case 6:
			if( libvshadow_store_seek_offset(
			     *store,
			     0,
			     SEEK_SET,
			     error ) == 0 )
			{
				result = 1;
			}
			break;

		case 7:
			result = libvshadow_store_get_offset(
			          *store,
			          &offset,
			          error );

			break;

		case 8:
			result = libvshadow_store_get_size(
			          *store,
			          &size,
			          error );

			break;

		case 9:
			result = libvshadow_store_free(
			          store,
			          error );

			break;

		case 10:
			if( libvshadow_store_read_buffer_from_file_io_handle(
			     *store,
			     ( (libvshadow_internal_store_t *) *store )->file_io_handle,
			     buffer,
			     16,
			     error ) == 16 )
			{
				result = 1;
			}
			break;

		/* Read a block of the newest store that is filled with 0-byte values
		 */
		case 11:
			if( libvshadow_store_read_buffer_at_offset(
			     *store,
			     buffer,
			     16,
			     0x34000,
			     error ) == 16 )
			{
				result = 1;
			}
			break;
	}
	return( result );
}

/* Tests the store functions with failing memory and read/write lock functions
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_store_failing_functions(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvshadow_store_t *store        = NULL;
	libvshadow_volume_t *volume      = NULL;
	uint8_t *volume_data             = NULL;
	int *fault_counter               = NULL;
	int fault_triggered              = 0;
	int fault_type                   = 0;
	int operation                    = 0;
	int result                       = 0;
	int test_number                  = 0;

	volume_data = (uint8_t *) memory_allocate(
	                           VSHADOW_TEST_DATA_VOLUME_SIZE );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	for( operation = 0;
	     operation < 13;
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
				/* Use a new volume so that the block descriptors are read again
				 */
				result = vshadow_test_store_open_synthetic_volume(
				          volume_data,
				          &file_io_handle,
				          &volume,
				          &error );

				VSHADOW_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				if( operation != 0 )
				{
					/* Operations 11 and 12 use the newest store
					 */
					result = libvshadow_volume_get_store(
					          volume,
					          ( operation >= 11 ) ? 1 : 0,
					          &store,
					          &error );

					VSHADOW_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				*fault_counter = test_number;

				result = vshadow_test_store_perform_operation(
				          volume,
				          &store,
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
				if( store != NULL )
				{
					result = libvshadow_store_free(
					          &store,
					          &error );

					VSHADOW_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				result = libvshadow_volume_free(
				          &volume,
				          &error );

				VSHADOW_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = libbfio_handle_free(
				          &file_io_handle,
				          &error );

				VSHADOW_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				test_number++;
			}
			while( fault_triggered != 0 );
		}
	}
	memory_free(
	 volume_data );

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
	if( volume != NULL )
	{
		libvshadow_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libvshadow_store_t *store         = NULL;
	libvshadow_volume_t *volume       = NULL;
	system_character_t *option_offset = NULL;
	system_character_t *source        = NULL;
	system_integer_t option           = 0;
	size_t string_length              = 0;
	off64_t volume_offset             = 0;
	int number_of_stores              = 0;
	int result                        = 0;

	while( ( option = vshadow_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "o:" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );

			case (system_integer_t) 'o':
				option_offset = optarg;

				break;
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	if( option_offset != NULL )
	{
		string_length = system_string_length(
		                 option_offset );

		result = vshadow_test_system_string_copy_from_64_bit_in_decimal(
		          option_offset,
		          string_length + 1,
		          (uint64_t *) &volume_offset,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( VSHADOW_TEST_STORE_VERBOSE )
	libvshadow_notify_set_verbose(
	 1 );
	libvshadow_notify_set_stream(
	 stderr,
	 NULL );
#endif

#if defined( __GNUC__ ) && !defined( LIBVSHADOW_DLL_IMPORT )

	VSHADOW_TEST_RUN(
	 "libvshadow_store_initialize",
	 vshadow_test_store_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBVSHADOW_DLL_IMPORT ) */

	VSHADOW_TEST_RUN(
	 "libvshadow_store_free",
	 vshadow_test_store_free );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	VSHADOW_TEST_RUN(
	 "libvshadow_store_synthetic_volume",
	 vshadow_test_store_synthetic_volume );

#if defined( __GNUC__ ) && !defined( LIBVSHADOW_DLL_IMPORT )

	VSHADOW_TEST_RUN(
	 "libvshadow_store_missing_internal_volume",
	 vshadow_test_store_missing_internal_volume );

	VSHADOW_TEST_RUN(
	 "libvshadow_store_overlay_bitmap",
	 vshadow_test_store_overlay_bitmap );

	VSHADOW_TEST_RUN(
	 "libvshadow_store_missing_descriptor_values",
	 vshadow_test_store_missing_descriptor_values );

#endif /* defined( __GNUC__ ) && !defined( LIBVSHADOW_DLL_IMPORT ) */

#if defined( HAVE_VSHADOW_TEST_MEMORY )

	VSHADOW_TEST_RUN(
	 "libvshadow_store_failing_functions",
	 vshadow_test_store_failing_functions );

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */
	if( source != NULL )
	{
		result = libbfio_file_range_initialize(
		          &file_io_handle,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_range_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_range_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_file_range_set(
		          file_io_handle,
		          volume_offset,
		          0,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libvshadow_check_volume_signature_file_io_handle(
		          file_io_handle,
		          &error );

		VSHADOW_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( result != 0 )
	{
		/* Initialize volume for tests
		 */
		result = vshadow_test_volume_open_source(
		          &volume,
		          file_io_handle,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_IS_NOT_NULL(
		 "volume",
		 volume );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libvshadow_volume_get_number_of_stores(
		          volume,
		          &number_of_stores,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		if( number_of_stores > 0 )
		{
			/* Initialize store for tests
			 */
			result = libvshadow_volume_get_store(
			          volume,
			          number_of_stores - 1,
			          &store,
			          &error );

			VSHADOW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			VSHADOW_TEST_ASSERT_IS_NOT_NULL(
			 "store",
			 store );

			VSHADOW_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			VSHADOW_TEST_RUN_WITH_ARGS(
			 "libvshadow_store_has_in_volume_data",
			 vshadow_test_store_has_in_volume_data,
			 store );

			VSHADOW_TEST_RUN_WITH_ARGS(
			 "libvshadow_store_read_buffer",
			 vshadow_test_store_read_buffer,
			 store );

			VSHADOW_TEST_RUN_WITH_ARGS(
			 "libvshadow_store_read_buffer_from_file_io_handle",
			 vshadow_test_store_read_buffer_from_file_io_handle,
			 store,
			 file_io_handle );

			VSHADOW_TEST_RUN_WITH_ARGS(
			 "libvshadow_store_read_buffer_at_offset",
			 vshadow_test_store_read_buffer_at_offset,
			 store );

			VSHADOW_TEST_RUN_WITH_ARGS(
			 "libvshadow_store_seek_offset",
			 vshadow_test_store_seek_offset,
			 store );

			VSHADOW_TEST_RUN_WITH_ARGS(
			 "libvshadow_store_get_offset",
			 vshadow_test_store_get_offset,
			 store );

			VSHADOW_TEST_RUN_WITH_ARGS(
			 "libvshadow_store_get_size",
			 vshadow_test_store_get_size,
			 store );

			VSHADOW_TEST_RUN_WITH_ARGS(
			 "libvshadow_store_get_volume_size",
			 vshadow_test_store_get_volume_size,
			 store );

			VSHADOW_TEST_RUN_WITH_ARGS(
			 "libvshadow_store_get_identifier",
			 vshadow_test_store_get_identifier,
			 store );

			VSHADOW_TEST_RUN_WITH_ARGS(
			 "libvshadow_store_get_creation_time",
			 vshadow_test_store_get_creation_time,
			 store );

			VSHADOW_TEST_RUN_WITH_ARGS(
			 "libvshadow_store_get_copy_identifier",
			 vshadow_test_store_get_copy_identifier,
			 store );

			VSHADOW_TEST_RUN_WITH_ARGS(
			 "libvshadow_store_get_copy_set_identifier",
			 vshadow_test_store_get_copy_set_identifier,
			 store );

			VSHADOW_TEST_RUN_WITH_ARGS(
			 "libvshadow_store_get_attribute_flags",
			 vshadow_test_store_get_attribute_flags,
			 store );

			VSHADOW_TEST_RUN_WITH_ARGS(
			 "libvshadow_store_get_number_of_blocks",
			 vshadow_test_store_get_number_of_blocks,
			 store );

			VSHADOW_TEST_RUN_WITH_ARGS(
			 "libvshadow_store_get_block_by_index",
			 vshadow_test_store_get_block_by_index,
			 store );

			result = libvshadow_store_free(
			          &store,
			          &error );

			VSHADOW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			VSHADOW_TEST_ASSERT_IS_NULL(
		         "store",
		         store );

		        VSHADOW_TEST_ASSERT_IS_NULL(
		         "error",
		         error );
		}
		/* Clean up
		 */
		result = vshadow_test_volume_close_source(
		          &volume,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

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
	if( volume != NULL )
	{
		libvshadow_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

