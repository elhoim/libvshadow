/*
 * Tools mount_fuse functions test program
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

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

#include "../vshadowtools/mount_fuse.h"
#include "../vshadowtools/mount_handle.h"

/* The mount handle used by the mount_fuse functions
 */
mount_handle_t *vshadowmount_mount_handle = NULL;

/* The stat info and directory entry types differ on Mac OS and Cygwin
 */
#if ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ ) && !defined( WINAPI )
#define VSHADOW_TEST_MOUNT_FUSE		1
#endif

#if defined( VSHADOW_TEST_MOUNT_FUSE )

/* The names of the directory entries passed to the filler function
 */
static char vshadow_test_tools_mount_fuse_names[ 8 ][ 16 ];

static int vshadow_test_tools_mount_fuse_number_of_names = 0;

/* The number of filler function calls before it fails, -1 represents never
 */
static int vshadow_test_tools_mount_fuse_filler_calls_before_fail = -1;

/* Directory entry filler function
 * Returns 0 if successful or 1 if the buffer is full
 */
#if defined( HAVE_LIBFUSE3 )
int vshadow_test_tools_mount_fuse_filler(
     void *buffer VSHADOW_TEST_ATTRIBUTE_UNUSED,
     const char *name,
     const struct stat *stat_info VSHADOW_TEST_ATTRIBUTE_UNUSED,
     off_t offset VSHADOW_TEST_ATTRIBUTE_UNUSED,
     enum fuse_fill_dir_flags flags VSHADOW_TEST_ATTRIBUTE_UNUSED )
#else
int vshadow_test_tools_mount_fuse_filler(
     void *buffer VSHADOW_TEST_ATTRIBUTE_UNUSED,
     const char *name,
     const struct stat *stat_info VSHADOW_TEST_ATTRIBUTE_UNUSED,
     off_t offset VSHADOW_TEST_ATTRIBUTE_UNUSED )
#endif
{
	size_t name_index = 0;

	VSHADOW_TEST_UNREFERENCED_PARAMETER( buffer )
	VSHADOW_TEST_UNREFERENCED_PARAMETER( stat_info )
	VSHADOW_TEST_UNREFERENCED_PARAMETER( offset )
#if defined( HAVE_LIBFUSE3 )
	VSHADOW_TEST_UNREFERENCED_PARAMETER( flags )
#endif
	if( vshadow_test_tools_mount_fuse_filler_calls_before_fail == 0 )
	{
		return( 1 );
	}
	else if( vshadow_test_tools_mount_fuse_filler_calls_before_fail > 0 )
	{
		vshadow_test_tools_mount_fuse_filler_calls_before_fail--;
	}
	if( vshadow_test_tools_mount_fuse_number_of_names < 8 )
	{
		for( name_index = 0;
		     ( name_index < 15 ) && ( name[ name_index ] != 0 );
		     name_index++ )
		{
			vshadow_test_tools_mount_fuse_names[ vshadow_test_tools_mount_fuse_number_of_names ][ name_index ] = name[ name_index ];
		}
		vshadow_test_tools_mount_fuse_names[ vshadow_test_tools_mount_fuse_number_of_names ][ name_index ] = 0;

		vshadow_test_tools_mount_fuse_number_of_names++;
	}
	return( 0 );
}

/* Creates and opens the mount handle used by the mount_fuse functions
 * Returns 1 if successful or -1 on error
 */
int vshadow_test_tools_mount_fuse_open_mount_handle(
     const system_character_t *filename,
     libcerror_error_t **error )
{
	if( mount_handle_initialize(
	     &vshadowmount_mount_handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( mount_handle_set_path_prefix(
	     vshadowmount_mount_handle,
	     _SYSTEM_STRING( "/vss" ),
	     5,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( mount_handle_open(
	     vshadowmount_mount_handle,
	     filename,
	     error ) != 1 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Closes and frees the mount handle used by the mount_fuse functions
 * Returns 1 if successful or -1 on error
 */
int vshadow_test_tools_mount_fuse_close_mount_handle(
     libcerror_error_t **error )
{
	int result = 1;

	if( mount_handle_close(
	     vshadowmount_mount_handle,
	     error ) != 0 )
	{
		result = -1;
	}
	if( mount_handle_free(
	     &vshadowmount_mount_handle,
	     ( result == 1 ) ? error : NULL ) != 1 )
	{
		result = -1;
	}
	return( result );
}

/* Performs mount_fuse_getattr
 * Returns 0 if successful or a negative errno value otherwise
 */
int vshadow_test_tools_mount_fuse_get_attributes(
     const char *path,
     struct stat *stat_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_getattr(
	         path,
	         stat_info,
	         NULL ) );
#else
	return( mount_fuse_getattr(
	         path,
	         stat_info ) );
#endif
}

/* Tests the mount_fuse_set_stat_info and mount_fuse_filldir functions
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_fuse_set_stat_info(
     void )
{
	struct stat stat_info;

	uint64_t store_data[ 64 ];

	libcerror_error_t *error       = NULL;
	mount_file_entry_t *file_entry = NULL;
	int result                     = 0;

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          1234,
	          0x8124,
	          (int64_t) 1000000000,
	          (int64_t) 2000000000,
	          (int64_t) 3000000000,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VSHADOW_TEST_ASSERT_EQUAL_UINT64(
	 "stat_info.st_size",
	 (uint64_t) stat_info.st_size,
	 (uint64_t) 1234 );

	VSHADOW_TEST_ASSERT_EQUAL_UINT32(
	 "stat_info.st_mode",
	 (uint32_t) stat_info.st_mode,
	 (uint32_t) 0x8124 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_atime",
	 (int64_t) stat_info.st_atime,
	 (int64_t) 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_ctime",
	 (int64_t) stat_info.st_ctime,
	 (int64_t) 2 );

	VSHADOW_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime",
	 (int64_t) stat_info.st_mtime,
	 (int64_t) 3 );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          0,
	          0x416d,
	          0,
	          0,
	          0,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 2 );

	/* Test error cases
	 */
	result = mount_fuse_set_stat_info(
	          NULL,
	          0,
	          0,
	          0,
	          0,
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

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) INT64_MAX + 1,
	          0,
	          0,
	          0,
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

	/* Test filldir with and without a file entry
	 */
	result = mount_fuse_filldir(
	          NULL,
	          &vshadow_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_fuse_filldir(
	          NULL,
	          NULL,
	          "name",
	          &stat_info,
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

	vshadow_test_tools_mount_fuse_filler_calls_before_fail = 0;

	result = mount_fuse_filldir(
	          NULL,
	          &vshadow_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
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

	vshadow_test_tools_mount_fuse_filler_calls_before_fail = -1;

#if defined( HAVE_VSHADOW_TEST_MEMORY ) && !defined( __OPTIMIZE__ )
	vshadow_test_memset_attempts_before_fail = 0;

	result = mount_fuse_filldir(
	          NULL,
	          &vshadow_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          NULL,
	          &error );

	if( vshadow_test_memset_attempts_before_fail != -1 )
	{
		vshadow_test_memset_attempts_before_fail = -1;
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

	/* Test filldir with a file entry of an invalid store
	 */
	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  store_data,
	  0,
	  512 ) );

	result = mount_file_entry_initialize(
	          &file_entry,
	          NULL,
	          _SYSTEM_STRING( "" ),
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

	result = vshadow_test_tools_mount_fuse_open_mount_handle(
	          _SYSTEM_STRING( "vshadow_test_tools_mount_fuse.raw" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &file_entry,
	          vshadowmount_mount_handle->file_system,
	          _SYSTEM_STRING( "vss1" ),
	          4,
	          (libvshadow_store_t *) store_data,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_fuse_filldir(
	          NULL,
	          &vshadow_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          file_entry,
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

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vshadow_test_tools_mount_fuse_close_mount_handle(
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
	if( vshadowmount_mount_handle != NULL )
	{
		vshadow_test_tools_mount_fuse_close_mount_handle(
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_fuse_open, mount_fuse_read and mount_fuse_release functions
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_fuse_read(
     void )
{
	struct fuse_file_info file_info;

	char buffer[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	result = vshadow_test_tools_mount_fuse_open_mount_handle(
	          _SYSTEM_STRING( "vshadow_test_tools_mount_fuse.raw" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  &file_info,
	  0,
	  sizeof( struct fuse_file_info ) ) );

	file_info.flags = O_RDWR;

	result = mount_fuse_open(
	          "/vss2",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  &file_info,
	  0,
	  sizeof( struct fuse_file_info ) ) );

	file_info.flags = O_RDONLY;

	result = mount_fuse_open(
	          NULL,
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/vss2",
	          NULL );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/bogus",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_read(
	          "/vss2",
	          buffer,
	          16,
	          0,
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/vss2",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_open(
	          "/vss2",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/vss2",
	          buffer,
	          16,
	          0,
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 16 );

	VSHADOW_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 (uint8_t) buffer[ 0 ],
	 0x55 );

	VSHADOW_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 15 ]",
	 (uint8_t) buffer[ 15 ],
	 0x55 );

	result = mount_fuse_read(
	          NULL,
	          buffer,
	          16,
	          0,
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/vss2",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/vss2",
	          buffer,
	          16,
	          0,
	          NULL );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/vss2",
	          buffer,
	          16,
	          -1,
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_release(
	          NULL,
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/vss2",
	          NULL );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/vss2",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSHADOW_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_release(
	          "/vss2",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vshadow_test_tools_mount_fuse_close_mount_handle(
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
	if( vshadowmount_mount_handle != NULL )
	{
		vshadow_test_tools_mount_fuse_close_mount_handle(
		 NULL );
	}
	return( 0 );
}

/* Performs mount_fuse_readdir on the root directory
 * Returns 0 if successful or a negative errno value otherwise
 */
int vshadow_test_tools_mount_fuse_read_root(
     const char *path,
     struct fuse_file_info *file_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_readdir(
	         path,
	         NULL,
	         &vshadow_test_tools_mount_fuse_filler,
	         0,
	         file_info,
	         (enum fuse_readdir_flags) 0 ) );
#else
	return( mount_fuse_readdir(
	         path,
	         NULL,
	         &vshadow_test_tools_mount_fuse_filler,
	         0,
	         file_info ) );
#endif
}

/* Tests the mount_fuse_opendir, mount_fuse_readdir and mount_fuse_releasedir functions
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_fuse_readdir(
     void )
{
	struct fuse_file_info file_info;

	libcerror_error_t *error = NULL;
	int result               = 0;
	int test_number          = 0;

	result = vshadow_test_tools_mount_fuse_open_mount_handle(
	          _SYSTEM_STRING( "vshadow_test_tools_mount_fuse.raw" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  &file_info,
	  0,
	  sizeof( struct fuse_file_info ) ) );

	file_info.flags = O_RDONLY;

	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/bogus",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = vshadow_test_tools_mount_fuse_read_root(
	          "/",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	vshadow_test_tools_mount_fuse_number_of_names = 0;

	result = vshadow_test_tools_mount_fuse_read_root(
	          "/",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "number_of_names",
	 vshadow_test_tools_mount_fuse_number_of_names,
	 4 );

	result = narrow_string_compare(
	          vshadow_test_tools_mount_fuse_names[ 0 ],
	          ".",
	          2 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          vshadow_test_tools_mount_fuse_names[ 1 ],
	          "..",
	          3 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          vshadow_test_tools_mount_fuse_names[ 2 ],
	          "vss1",
	          5 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          vshadow_test_tools_mount_fuse_names[ 3 ],
	          "vss2",
	          5 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vshadow_test_tools_mount_fuse_read_root(
	          NULL,
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = vshadow_test_tools_mount_fuse_read_root(
	          "/",
	          NULL );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test with the filler function failing for each of the directory entries
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		vshadow_test_tools_mount_fuse_filler_calls_before_fail = test_number;

		result = vshadow_test_tools_mount_fuse_read_root(
		          "/",
		          &file_info );

		vshadow_test_tools_mount_fuse_filler_calls_before_fail = -1;

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
#if defined( HAVE_VSHADOW_TEST_MEMORY )

	/* Test with malloc failing, starting after the allocation of the stat info
	 */
	for( test_number = 1;
	     test_number < 32;
	     test_number++ )
	{
		vshadow_test_malloc_attempts_before_fail = test_number;

		result = vshadow_test_tools_mount_fuse_read_root(
		          "/",
		          &file_info );

		if( vshadow_test_malloc_attempts_before_fail != -1 )
		{
			vshadow_test_malloc_attempts_before_fail = -1;

			break;
		}
		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSHADOW_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vshadow_test_tools_mount_fuse_close_mount_handle(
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
	if( vshadowmount_mount_handle != NULL )
	{
		vshadow_test_tools_mount_fuse_close_mount_handle(
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_fuse_getattr and mount_fuse_destroy functions
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_fuse_getattr(
     void )
{
	struct stat stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;

#if defined( HAVE_VSHADOW_TEST_MEMORY )
	int test_number          = 0;
#endif

	result = vshadow_test_tools_mount_fuse_open_mount_handle(
	          _SYSTEM_STRING( "vshadow_test_tools_mount_fuse.raw" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vshadow_test_tools_mount_fuse_get_attributes(
	          "/",
	          &stat_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 2 );

	result = vshadow_test_tools_mount_fuse_get_attributes(
	          "/vss2",
	          &stat_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_UINT64(
	 "stat_info.st_size",
	 (uint64_t) stat_info.st_size,
	 (uint64_t) 0x1c000 );

	result = vshadow_test_tools_mount_fuse_get_attributes(
	          "/bogus",
	          &stat_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = vshadow_test_tools_mount_fuse_get_attributes(
	          NULL,
	          &stat_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = vshadow_test_tools_mount_fuse_get_attributes(
	          "/",
	          NULL );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

#if defined( HAVE_VSHADOW_TEST_MEMORY )

	/* Test with malloc failing
	 */
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		vshadow_test_malloc_attempts_before_fail = test_number;

		result = vshadow_test_tools_mount_fuse_get_attributes(
		          "/vss2",
		          &stat_info );

		if( vshadow_test_malloc_attempts_before_fail != -1 )
		{
			vshadow_test_malloc_attempts_before_fail = -1;

			break;
		}
		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -ENOENT );
	}
	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

	/* Test destroy, which closes and frees the mount handle
	 */
	mount_fuse_destroy(
	 NULL );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	mount_fuse_destroy(
	 NULL );

	/* Test destroy with a mount handle that cannot be closed
	 */
	result = mount_handle_initialize(
	          &vshadowmount_mount_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	mount_fuse_destroy(
	 NULL );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	result = mount_handle_free(
	          &vshadowmount_mount_handle,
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
	if( vshadowmount_mount_handle != NULL )
	{
		vshadow_test_tools_mount_fuse_close_mount_handle(
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_fuse_readdir and mount_fuse_getattr functions with failing functions
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_fuse_failing_functions(
     void )
{
	struct fuse_file_info file_info;
	struct stat stat_info;

	uint64_t store_data[ 64 ];

	libcdata_array_t *stores_array = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;
	int store_index                = 0;

#if defined( HAVE_VSHADOW_TEST_MEMORY )
	int test_number                = 0;
#endif

	result = vshadow_test_tools_mount_fuse_open_mount_handle(
	          _SYSTEM_STRING( "vshadow_test_tools_mount_fuse.raw" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  &file_info,
	  0,
	  sizeof( struct fuse_file_info ) ) );

	result = mount_fuse_opendir(
	          "/vss2",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_VSHADOW_TEST_MEMORY )

	/* Test reading a directory with retrieving the parent file entry failing
	 */
	vshadow_test_malloc_attempts_before_fail = 1;

	result = vshadow_test_tools_mount_fuse_read_root(
	          "/vss2",
	          &file_info );

	if( vshadow_test_malloc_attempts_before_fail != -1 )
	{
		vshadow_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

#if defined( HAVE_VSHADOW_TEST_RWLOCK )

	/* Test retrieving the stat info with a read/write lock failing
	 */
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		vshadow_test_pthread_rwlock_rdlock_attempts_before_fail = test_number;

		result = vshadow_test_tools_mount_fuse_get_attributes(
		          "/vss2",
		          &stat_info );

		if( vshadow_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
		{
			vshadow_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

			break;
		}
		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#endif /* defined( HAVE_VSHADOW_TEST_RWLOCK ) */

	result = mount_fuse_releasedir(
	          "/vss2",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_VSHADOW_TEST_MEMORY ) && !defined( __OPTIMIZE__ )

	/* Test reading a directory with copying a name failing
	 */
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		vshadow_test_memcpy_attempts_before_fail = test_number;

		result = vshadow_test_tools_mount_fuse_read_root(
		          "/",
		          &file_info );

		if( vshadow_test_memcpy_attempts_before_fail != -1 )
		{
			vshadow_test_memcpy_attempts_before_fail = -1;

			break;
		}
		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) && !defined( __OPTIMIZE__ ) */

	/* Test with a store that cannot be read
	 */
	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  store_data,
	  0,
	  512 ) );

	stores_array = vshadowmount_mount_handle->file_system->stores_array;

	vshadowmount_mount_handle->file_system->stores_array = NULL;

	result = libcdata_array_initialize(
	          &( vshadowmount_mount_handle->file_system->stores_array ),
	          0,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_append_store(
	          vshadowmount_mount_handle->file_system,
	          (libvshadow_store_t *) store_data,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vshadow_test_tools_mount_fuse_get_attributes(
	          "/vss1",
	          &stat_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = vshadow_test_tools_mount_fuse_read_root(
	          "/",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Test reading a directory with more than 999 stores
	 */
	for( store_index = 1;
	     store_index < 1000;
	     store_index++ )
	{
		result = mount_file_system_append_store(
		          vshadowmount_mount_handle->file_system,
		          (libvshadow_store_t *) store_data,
		          &error );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = vshadow_test_tools_mount_fuse_read_root(
	          "/",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = libcdata_array_free(
	          &( vshadowmount_mount_handle->file_system->stores_array ),
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vshadowmount_mount_handle->file_system->stores_array = stores_array;
	stores_array                                         = NULL;

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vshadow_test_tools_mount_fuse_close_mount_handle(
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
	if( stores_array != NULL )
	{
		libcdata_array_free(
		 &( vshadowmount_mount_handle->file_system->stores_array ),
		 NULL,
		 NULL );

		vshadowmount_mount_handle->file_system->stores_array = stores_array;
	}
	if( vshadowmount_mount_handle != NULL )
	{
		vshadow_test_tools_mount_fuse_close_mount_handle(
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_fuse functions with values that cannot be set in the stat info
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_mount_fuse_invalid_values(
     void )
{
	struct fuse_file_info file_info;
	struct stat stat_info;

	libcerror_error_t *error       = NULL;
	mount_file_entry_t *file_entry = NULL;
	uint8_t *volume_data           = NULL;
	int result                     = 0;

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

	/* The volume size of the first store is larger than a signed 64-bit integer
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x4080 + 8 ] ),
	 (uint64_t) UINT64_MAX );

	result = vshadow_test_data_write_file(
	          "vshadow_test_tools_mount_fuse_size.raw",
	          volume_data,
	          VSHADOW_TEST_DATA_VOLUME_SIZE );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vshadow_test_tools_mount_fuse_open_mount_handle(
	          _SYSTEM_STRING( "vshadow_test_tools_mount_fuse_size.raw" ),
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vshadow_test_tools_mount_fuse_get_attributes(
	          "/vss1",
	          &stat_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	VSHADOW_TEST_ASSERT_IS_NOT_NULL(
	 "memset",
	 memory_set(
	  &file_info,
	  0,
	  sizeof( struct fuse_file_info ) ) );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vshadow_test_tools_mount_fuse_read_root(
	          "/",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test filldir with a file entry that has no file system
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          vshadowmount_mount_handle->file_system,
	          _SYSTEM_STRING( "" ),
	          0,
	          NULL,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_entry->file_system = NULL;

	result = mount_fuse_filldir(
	          NULL,
	          &vshadow_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          file_entry,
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

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vshadow_test_tools_mount_fuse_close_mount_handle(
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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( vshadowmount_mount_handle != NULL )
	{
		vshadow_test_tools_mount_fuse_close_mount_handle(
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

#endif /* defined( VSHADOW_TEST_MOUNT_FUSE ) */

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

#if defined( VSHADOW_TEST_MOUNT_FUSE )

	if( vshadow_test_tools_create_volume_file(
	     _SYSTEM_STRING( "vshadow_test_tools_mount_fuse.raw" ) ) != 1 )
	{
		return( EXIT_FAILURE );
	}
	VSHADOW_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 vshadow_test_tools_mount_fuse_set_stat_info );

	VSHADOW_TEST_RUN(
	 "mount_fuse_read",
	 vshadow_test_tools_mount_fuse_read );

	VSHADOW_TEST_RUN(
	 "mount_fuse_readdir",
	 vshadow_test_tools_mount_fuse_readdir );

	VSHADOW_TEST_RUN(
	 "mount_fuse_getattr",
	 vshadow_test_tools_mount_fuse_getattr );

	VSHADOW_TEST_RUN(
	 "mount_fuse_failing_functions",
	 vshadow_test_tools_mount_fuse_failing_functions );

	VSHADOW_TEST_RUN(
	 "mount_fuse_invalid_values",
	 vshadow_test_tools_mount_fuse_invalid_values );

#endif /* defined( VSHADOW_TEST_MOUNT_FUSE ) */

	return( EXIT_SUCCESS );

#if defined( VSHADOW_TEST_MOUNT_FUSE )
on_error:
	return( EXIT_FAILURE );
#endif
}

