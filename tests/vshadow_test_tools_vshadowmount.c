/*
 * Tools vshadowmount program test program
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
#include "vshadow_test_tools_data.h"
#include "vshadow_test_unused.h"

#include "../vshadowtools/mount_file_system.h"
#include "../vshadowtools/mount_fuse.h"
#include "../vshadowtools/mount_handle.h"
#include "../vshadowtools/vshadowtools_getopt.h"
#include "../vshadowtools/vshadowtools_signal.h"

/* The fuse library functions are replaced by the test, which is only
 * supported for libfuse3 on platforms other than Mac OS, Cygwin and Windows
 * Note that libfuse 3.17 and later define fuse_new as an inline function
 */
#if defined( HAVE_LIBFUSE3 ) && ( FUSE_VERSION < 317 ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ ) && !defined( WINAPI )
#define VSHADOW_TEST_VSHADOWMOUNT	1
#endif

/* The main function of vshadowmount is renamed by the build to vshadow_test_vshadowmount_main
 * so that it can be called by the tests
 */
#undef main
#undef wmain

int vshadow_test_vshadowmount_main(
     int argc,
     system_character_t * const argv[] );

void vshadowmount_signal_handler(
      vshadowtools_signal_t signal );

extern int vshadowmount_abort;

/* Runs the main function of vshadowmount
 * Returns the exit status of the main function
 */
int vshadow_test_tools_vshadowmount_run(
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
	return( vshadow_test_vshadowmount_main(
	         argc,
	         argv ) );
}

#if defined( VSHADOW_TEST_VSHADOWMOUNT )

extern mount_handle_t *vshadowmount_mount_handle;

/* The fuse function that fails
 */
enum VSHADOW_TEST_FUSE_FAILURES
{
	VSHADOW_TEST_FUSE_FAILURE_NONE,
	VSHADOW_TEST_FUSE_FAILURE_ADD_ARGUMENT,
	VSHADOW_TEST_FUSE_FAILURE_NEW,
	VSHADOW_TEST_FUSE_FAILURE_MOUNT,
	VSHADOW_TEST_FUSE_FAILURE_DAEMONIZE,
	VSHADOW_TEST_FUSE_FAILURE_LOOP
};

static int vshadow_test_fuse_failure                    = VSHADOW_TEST_FUSE_FAILURE_NONE;
static int vshadow_test_fuse_add_argument_calls         = 0;
static int vshadow_test_fuse_failing_add_argument       = 0;
static int vshadow_test_fuse_daemonize_calls            = 0;
static int vshadow_test_fuse_loop_calls                 = 0;
static int vshadow_test_fuse_destroy_calls              = 0;
static int vshadow_test_fuse_unmount_calls              = 0;
static int vshadow_test_fuse_mount_point_matches        = 0;
static int vshadow_test_fuse_get_attributes_result      = -1;
static struct fuse_operations vshadow_test_fuse_operations;
static char vshadow_test_fuse_arguments[ 3 ][ 16 ];

/* Used to have a valid address for the fuse handle
 */
static int vshadow_test_fuse_handle                     = 0;

/* The input of the mount handle, which is not freed by vshadowmount when it fails
 */
static libbfio_handle_t *vshadow_test_file_io_handle    = NULL;
static libvshadow_volume_t *vshadow_test_volume         = NULL;
static libvshadow_store_t *vshadow_test_stores[ 2 ]     = { NULL, NULL };

/* Keeps track of the input of the mount handle
 */
void vshadow_test_tools_vshadowmount_record_input(
      void )
{
	int number_of_stores = 0;
	int store_index      = 0;

	if( vshadowmount_mount_handle == NULL )
	{
		return;
	}
	vshadow_test_file_io_handle = vshadowmount_mount_handle->file_io_handle;

	mount_file_system_get_volume(
	 vshadowmount_mount_handle->file_system,
	 &vshadow_test_volume,
	 NULL );

	mount_file_system_get_number_of_stores(
	 vshadowmount_mount_handle->file_system,
	 &number_of_stores,
	 NULL );

	for( store_index = 0;
	     ( store_index < number_of_stores ) && ( store_index < 2 );
	     store_index++ )
	{
		mount_file_system_get_store_by_index(
		 vshadowmount_mount_handle->file_system,
		 store_index,
		 &( vshadow_test_stores[ store_index ] ),
		 NULL );
	}
}

/* Frees the input of the mount handle if it was not closed
 */
void vshadow_test_tools_vshadowmount_free_input(
      void )
{
	int store_index = 0;

	for( store_index = 0;
	     store_index < 2;
	     store_index++ )
	{
		if( vshadow_test_stores[ store_index ] != NULL )
		{
			libvshadow_store_free(
			 &( vshadow_test_stores[ store_index ] ),
			 NULL );
		}
	}
	if( vshadow_test_volume != NULL )
	{
		libvshadow_volume_free(
		 &vshadow_test_volume,
		 NULL );
	}
	if( vshadow_test_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &vshadow_test_file_io_handle,
		 NULL );
	}
}

/* Replacement of fuse_opt_add_arg
 * Returns 0 if successful or -1 on error
 */
int fuse_opt_add_arg(
     struct fuse_args *arguments VSHADOW_TEST_ATTRIBUTE_UNUSED,
     const char *argument )
{
	VSHADOW_TEST_UNREFERENCED_PARAMETER( arguments )

	vshadow_test_tools_vshadowmount_record_input();

	vshadow_test_fuse_add_argument_calls++;

	if( ( vshadow_test_fuse_failure == VSHADOW_TEST_FUSE_FAILURE_ADD_ARGUMENT )
	 && ( vshadow_test_fuse_add_argument_calls == vshadow_test_fuse_failing_add_argument ) )
	{
		return( -1 );
	}
	if( vshadow_test_fuse_add_argument_calls <= 3 )
	{
		narrow_string_copy(
		 vshadow_test_fuse_arguments[ vshadow_test_fuse_add_argument_calls - 1 ],
		 argument,
		 narrow_string_length(
		  argument ) + 1 );
	}
	return( 0 );
}

/* Replacement of fuse_opt_free_args
 */
void fuse_opt_free_args(
      struct fuse_args *arguments VSHADOW_TEST_ATTRIBUTE_UNUSED )
{
	VSHADOW_TEST_UNREFERENCED_PARAMETER( arguments )
}

/* Replacement of fuse_new
 * Returns the fuse handle or NULL on error
 */
struct fuse *fuse_new(
              struct fuse_args *arguments VSHADOW_TEST_ATTRIBUTE_UNUSED,
              const struct fuse_operations *operations,
              size_t operations_size VSHADOW_TEST_ATTRIBUTE_UNUSED,
              void *private_data VSHADOW_TEST_ATTRIBUTE_UNUSED )
{
	VSHADOW_TEST_UNREFERENCED_PARAMETER( arguments )
	VSHADOW_TEST_UNREFERENCED_PARAMETER( operations_size )
	VSHADOW_TEST_UNREFERENCED_PARAMETER( private_data )

	vshadow_test_tools_vshadowmount_record_input();

	if( vshadow_test_fuse_failure == VSHADOW_TEST_FUSE_FAILURE_NEW )
	{
		return( NULL );
	}
	vshadow_test_fuse_operations = *operations;

	return( (struct fuse *) &vshadow_test_fuse_handle );
}

/* Replacement of fuse_mount
 * Returns 0 if successful or -1 on error
 */
int fuse_mount(
     struct fuse *handle VSHADOW_TEST_ATTRIBUTE_UNUSED,
     const char *mount_point )
{
	VSHADOW_TEST_UNREFERENCED_PARAMETER( handle )

	vshadow_test_fuse_mount_point_matches = ( narrow_string_compare(
	                                           mount_point,
	                                           "mount_point",
	                                           12 ) == 0 );

	if( vshadow_test_fuse_failure == VSHADOW_TEST_FUSE_FAILURE_MOUNT )
	{
		return( -1 );
	}
	return( 0 );
}

/* Replacement of fuse_daemonize
 * Returns 0 if successful or -1 on error
 */
int fuse_daemonize(
     int foreground VSHADOW_TEST_ATTRIBUTE_UNUSED )
{
	VSHADOW_TEST_UNREFERENCED_PARAMETER( foreground )

	vshadow_test_fuse_daemonize_calls++;

	if( vshadow_test_fuse_failure == VSHADOW_TEST_FUSE_FAILURE_DAEMONIZE )
	{
		return( -1 );
	}
	return( 0 );
}

/* Replacement of fuse_loop, which retrieves the attributes of the first store
 * Returns 0 if successful or -1 on error
 */
int fuse_loop(
     struct fuse *handle VSHADOW_TEST_ATTRIBUTE_UNUSED )
{
	struct stat stat_info;

	VSHADOW_TEST_UNREFERENCED_PARAMETER( handle )

	vshadow_test_fuse_loop_calls++;

	vshadow_test_fuse_get_attributes_result = vshadow_test_fuse_operations.getattr(
	                                           "/vss1",
	                                           &stat_info,
	                                           NULL );

	if( vshadow_test_fuse_failure == VSHADOW_TEST_FUSE_FAILURE_LOOP )
	{
		return( -1 );
	}
	return( 0 );
}

/* Replacement of fuse_unmount
 */
void fuse_unmount(
      struct fuse *handle VSHADOW_TEST_ATTRIBUTE_UNUSED )
{
	VSHADOW_TEST_UNREFERENCED_PARAMETER( handle )

	vshadow_test_fuse_unmount_calls++;
}

/* Replacement of fuse_destroy, which calls the destroy operation like libfuse does
 */
void fuse_destroy(
      struct fuse *handle VSHADOW_TEST_ATTRIBUTE_UNUSED )
{
	VSHADOW_TEST_UNREFERENCED_PARAMETER( handle )

	vshadow_test_fuse_destroy_calls++;

	if( vshadow_test_fuse_operations.destroy != NULL )
	{
		vshadow_test_fuse_operations.destroy(
		 NULL );
	}
}

/* Runs vshadowmount and frees the input it did not free itself
 * Returns the exit status of the main function
 */
int vshadow_test_tools_vshadowmount_run_with_failure(
     int fuse_failure,
     int argc,
     system_character_t * const argv[] )
{
	int result = 0;

	vshadow_test_fuse_failure               = fuse_failure;
	vshadow_test_fuse_add_argument_calls    = 0;
	vshadow_test_fuse_daemonize_calls       = 0;
	vshadow_test_fuse_loop_calls            = 0;
	vshadow_test_fuse_destroy_calls         = 0;
	vshadow_test_fuse_unmount_calls         = 0;
	vshadow_test_fuse_mount_point_matches   = 0;
	vshadow_test_fuse_get_attributes_result = -1;
	vshadow_test_file_io_handle             = NULL;
	vshadow_test_volume                     = NULL;
	vshadow_test_stores[ 0 ]                = NULL;
	vshadow_test_stores[ 1 ]                = NULL;

	vshadow_test_fuse_operations.destroy = NULL;

	result = vshadow_test_tools_vshadowmount_run(
	          argc,
	          argv );

	/* The destroy operation closes the input
	 */
	if( ( vshadow_test_fuse_destroy_calls == 0 )
	 || ( vshadow_test_fuse_operations.destroy == NULL ) )
	{
		vshadow_test_tools_vshadowmount_free_input();
	}
	return( result );
}

/* Tests the main function of vshadowmount
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_vshadowmount_main(
     void )
{
	system_character_t *argv[ 8 ] = {
		_SYSTEM_STRING( "vshadowmount" ), NULL, NULL, NULL, NULL, NULL, NULL, NULL };

	int result = 0;

	/* Test help
	 */
	argv[ 1 ] = _SYSTEM_STRING( "-h" );

	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_NONE,
	          2,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	/* Test print version
	 */
	argv[ 1 ] = _SYSTEM_STRING( "-V" );

	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_NONE,
	          2,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	/* Test an invalid option
	 */
	argv[ 1 ] = _SYSTEM_STRING( "-Z" );

	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_NONE,
	          2,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	/* Test without a source
	 */
	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_NONE,
	          1,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	/* Test without a mount point
	 */
	argv[ 1 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowmount_volume.raw" );

	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_NONE,
	          2,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	/* Test mounting
	 */
	argv[ 1 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowmount_volume.raw" );
	argv[ 2 ] = _SYSTEM_STRING( "mount_point" );

	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_NONE,
	          3,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "mount_point_matches",
	 vshadow_test_fuse_mount_point_matches,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "daemonize_calls",
	 vshadow_test_fuse_daemonize_calls,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "loop_calls",
	 vshadow_test_fuse_loop_calls,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "unmount_calls",
	 vshadow_test_fuse_unmount_calls,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "destroy_calls",
	 vshadow_test_fuse_destroy_calls,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "get_attributes_result",
	 vshadow_test_fuse_get_attributes_result,
	 0 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "add_argument_calls",
	 vshadow_test_fuse_add_argument_calls,
	 0 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "open",
	 (int) ( vshadow_test_fuse_operations.open == &mount_fuse_open ),
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "read",
	 (int) ( vshadow_test_fuse_operations.read == &mount_fuse_read ),
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "release",
	 (int) ( vshadow_test_fuse_operations.release == &mount_fuse_release ),
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "opendir",
	 (int) ( vshadow_test_fuse_operations.opendir == &mount_fuse_opendir ),
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "readdir",
	 (int) ( vshadow_test_fuse_operations.readdir == &mount_fuse_readdir ),
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "releasedir",
	 (int) ( vshadow_test_fuse_operations.releasedir == &mount_fuse_releasedir ),
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "getattr",
	 (int) ( vshadow_test_fuse_operations.getattr == &mount_fuse_getattr ),
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "destroy",
	 (int) ( vshadow_test_fuse_operations.destroy == &mount_fuse_destroy ),
	 1 );

	/* Test verbose, which remains in the foreground
	 */
	argv[ 1 ] = _SYSTEM_STRING( "-v" );
	argv[ 2 ] = _SYSTEM_STRING( "-o" );
	argv[ 3 ] = _SYSTEM_STRING( "0" );
	argv[ 4 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowmount_synthetic.raw" );
	argv[ 5 ] = _SYSTEM_STRING( "mount_point" );

	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_NONE,
	          6,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "daemonize_calls",
	 vshadow_test_fuse_daemonize_calls,
	 0 );

	/* Test extended options
	 */
	argv[ 1 ] = _SYSTEM_STRING( "-X" );
	argv[ 2 ] = _SYSTEM_STRING( "allow_other" );
	argv[ 3 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowmount_volume.raw" );
	argv[ 4 ] = _SYSTEM_STRING( "mount_point" );

	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_NONE,
	          5,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "add_argument_calls",
	 vshadow_test_fuse_add_argument_calls,
	 3 );

	result = narrow_string_compare(
	          vshadow_test_fuse_arguments[ 0 ],
	          "",
	          1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          vshadow_test_fuse_arguments[ 1 ],
	          "-o",
	          3 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          vshadow_test_fuse_arguments[ 2 ],
	          "allow_other",
	          12 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test an unsupported volume offset
	 */
	argv[ 1 ] = _SYSTEM_STRING( "-o" );
	argv[ 2 ] = _SYSTEM_STRING( "x" );
	argv[ 3 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowmount_volume.raw" );
	argv[ 4 ] = _SYSTEM_STRING( "mount_point" );

	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_NONE,
	          5,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	/* Test a volume offset at which there is no volume
	 */
	argv[ 1 ] = _SYSTEM_STRING( "-o" );
	argv[ 2 ] = _SYSTEM_STRING( "512" );
	argv[ 3 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowmount_volume.raw" );
	argv[ 4 ] = _SYSTEM_STRING( "mount_point" );

	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_NONE,
	          5,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	/* Test a file without a VSS signature
	 */
	argv[ 1 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowmount_non_vss.raw" );
	argv[ 2 ] = _SYSTEM_STRING( "mount_point" );

	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_NONE,
	          3,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	/* Test a file that does not exist
	 */
	argv[ 1 ] = _SYSTEM_STRING( "vshadow_test_tools_missing_file.raw" );
	argv[ 2 ] = _SYSTEM_STRING( "mount_point" );

	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_NONE,
	          3,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	/* Test with each of the fuse_opt_add_arg calls failing
	 */
	for( vshadow_test_fuse_failing_add_argument = 1;
	     vshadow_test_fuse_failing_add_argument <= 3;
	     vshadow_test_fuse_failing_add_argument++ )
	{
		/* The extended options cannot be added
		 */
		argv[ 1 ] = _SYSTEM_STRING( "-X" );
		argv[ 2 ] = _SYSTEM_STRING( "allow_other" );
		argv[ 3 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowmount_volume.raw" );
		argv[ 4 ] = _SYSTEM_STRING( "mount_point" );

		result = vshadow_test_tools_vshadowmount_run_with_failure(
		          VSHADOW_TEST_FUSE_FAILURE_ADD_ARGUMENT,
		          5,
		          argv );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "vshadowmount_mount_handle",
		 vshadowmount_mount_handle );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "loop_calls",
		 vshadow_test_fuse_loop_calls,
		 0 );
	}
	/* Test with fuse_new failing
	 */
	argv[ 1 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowmount_volume.raw" );
	argv[ 2 ] = _SYSTEM_STRING( "mount_point" );

	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_NEW,
	          3,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "loop_calls",
	 vshadow_test_fuse_loop_calls,
	 0 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "destroy_calls",
	 vshadow_test_fuse_destroy_calls,
	 0 );

	/* Test with fuse_mount failing
	 */
	argv[ 1 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowmount_volume.raw" );
	argv[ 2 ] = _SYSTEM_STRING( "mount_point" );

	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_MOUNT,
	          3,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "loop_calls",
	 vshadow_test_fuse_loop_calls,
	 0 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "destroy_calls",
	 vshadow_test_fuse_destroy_calls,
	 1 );

	/* Test with fuse_daemonize failing
	 */
	argv[ 1 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowmount_volume.raw" );
	argv[ 2 ] = _SYSTEM_STRING( "mount_point" );

	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_DAEMONIZE,
	          3,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "loop_calls",
	 vshadow_test_fuse_loop_calls,
	 0 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "destroy_calls",
	 vshadow_test_fuse_destroy_calls,
	 1 );

	/* Test with fuse_loop failing
	 */
	argv[ 1 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowmount_volume.raw" );
	argv[ 2 ] = _SYSTEM_STRING( "mount_point" );

	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_LOOP,
	          3,
	          argv );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	VSHADOW_TEST_ASSERT_IS_NULL(
	 "vshadowmount_mount_handle",
	 vshadowmount_mount_handle );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "loop_calls",
	 vshadow_test_fuse_loop_calls,
	 1 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "destroy_calls",
	 vshadow_test_fuse_destroy_calls,
	 1 );

	return( 1 );

on_error:
	return( 0 );
}

#if defined( HAVE_VSHADOW_TEST_MEMORY )

/* Tests the main function of vshadowmount with malloc failing while the mount handle is initialized
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_vshadowmount_failing_initialize(
     void )
{
	system_character_t *argv[ 3 ] = {
		_SYSTEM_STRING( "vshadowmount" ), NULL, NULL };

	libcerror_error_t *error      = NULL;
	int number_of_allocations     = 0;
	int result                    = 0;
	int test_number               = 0;

	/* Determine the number of allocations needed to initialize the mount handle
	 */
	vshadow_test_malloc_attempts_before_fail = 1024;

	result = mount_handle_initialize(
	          &vshadowmount_mount_handle,
	          &error );

	number_of_allocations = 1024 - vshadow_test_malloc_attempts_before_fail;

	vshadow_test_malloc_attempts_before_fail = -1;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_free(
	          &vshadowmount_mount_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	argv[ 1 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowmount_volume.raw" );
	argv[ 2 ] = _SYSTEM_STRING( "mount_point" );

	for( test_number = 0;
	     test_number < number_of_allocations;
	     test_number++ )
	{
		vshadow_test_malloc_attempts_before_fail = test_number;

		result = vshadow_test_tools_vshadowmount_run_with_failure(
		          VSHADOW_TEST_FUSE_FAILURE_NONE,
		          3,
		          argv );

		vshadow_test_malloc_attempts_before_fail = -1;

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		VSHADOW_TEST_ASSERT_IS_NULL(
		 "vshadowmount_mount_handle",
		 vshadowmount_mount_handle );

		VSHADOW_TEST_ASSERT_EQUAL_INT(
		 "loop_calls",
		 vshadow_test_fuse_loop_calls,
		 0 );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( vshadowmount_mount_handle != NULL )
	{
		mount_handle_free(
		 &vshadowmount_mount_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

#if defined( VSHADOW_TEST_FUNCTION_HOOKS )

/* Tests the main function of vshadowmount with setvbuf failing
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_vshadowmount_failing_setvbuf(
     void )
{
	system_character_t *argv[ 3 ] = {
		_SYSTEM_STRING( "vshadowmount" ), NULL, NULL };

	int result = 0;

	/* Test with setting the IO mode of stdout failing
	 */
	argv[ 1 ] = _SYSTEM_STRING( "vshadow_test_tools_vshadowmount_volume.raw" );
	argv[ 2 ] = _SYSTEM_STRING( "mount_point" );

	vshadow_test_setvbuf_attempts_before_fail = 0;

	result = vshadow_test_tools_vshadowmount_run_with_failure(
	          VSHADOW_TEST_FUSE_FAILURE_NONE,
	          3,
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

/* Tests the vshadowmount_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_vshadowmount_signal_handler(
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

	/* Test without a mount handle
	 */
	vshadowmount_abort = 0;

	vshadowmount_signal_handler(
	 0 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "vshadowmount_abort",
	 vshadowmount_abort,
	 1 );

	/* Test with a mount handle, stdin has already been closed
	 */
	result = mount_handle_initialize(
	          &vshadowmount_mount_handle,
	          &error );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	vshadowmount_abort = 0;

	vshadowmount_signal_handler(
	 0 );

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "vshadowmount_abort",
	 vshadowmount_abort,
	 1 );

	/* Test with a volume that cannot be signalled to abort
	 */
	volume                                                 = vshadowmount_mount_handle->file_system->vshadow_volume;
	vshadowmount_mount_handle->file_system->vshadow_volume = (libvshadow_volume_t *) volume_data;

	vshadowmount_abort = 0;

	vshadowmount_signal_handler(
	 0 );

	vshadowmount_mount_handle->file_system->vshadow_volume = volume;

	VSHADOW_TEST_ASSERT_EQUAL_INT(
	 "vshadowmount_abort",
	 vshadowmount_abort,
	 1 );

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
		mount_handle_free(
		 &vshadowmount_mount_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( VSHADOW_TEST_VSHADOWMOUNT ) */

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

#if defined( VSHADOW_TEST_VSHADOWMOUNT )

	/* The tool writes to stdout and stderr, which are redirected to a log file
	 * since the test suite expects no output
	 */
	if( ( freopen(
	       "vshadow_test_tools_vshadowmount.log",
	       "w",
	       stdout ) == NULL )
	 || ( freopen(
	       "vshadow_test_tools_vshadowmount_error.log",
	       "w",
	       stderr ) == NULL ) )
	{
		return( EXIT_FAILURE );
	}
	if( vshadow_test_tools_create_volume_file(
	     _SYSTEM_STRING( "vshadow_test_tools_vshadowmount_volume.raw" ) ) != 1 )
	{
		return( EXIT_FAILURE );
	}
	if( vshadow_test_tools_create_non_vss_file(
	     _SYSTEM_STRING( "vshadow_test_tools_vshadowmount_non_vss.raw" ) ) != 1 )
	{
		return( EXIT_FAILURE );
	}
	if( vshadow_test_data_create_volume_file(
	     "vshadow_test_tools_vshadowmount_synthetic.raw" ) != 1 )
	{
		return( EXIT_FAILURE );
	}
	VSHADOW_TEST_RUN(
	 "vshadowmount main",
	 vshadow_test_tools_vshadowmount_main );

#if defined( HAVE_VSHADOW_TEST_MEMORY )

	VSHADOW_TEST_RUN(
	 "vshadowmount main with initialize failing",
	 vshadow_test_tools_vshadowmount_failing_initialize );

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

#if defined( VSHADOW_TEST_FUNCTION_HOOKS )

	VSHADOW_TEST_RUN(
	 "vshadowmount main with setvbuf failing",
	 vshadow_test_tools_vshadowmount_failing_setvbuf );

#endif /* defined( VSHADOW_TEST_FUNCTION_HOOKS ) */

	VSHADOW_TEST_RUN(
	 "vshadowmount_signal_handler",
	 vshadow_test_tools_vshadowmount_signal_handler );

#endif /* defined( VSHADOW_TEST_VSHADOWMOUNT ) */

	return( EXIT_SUCCESS );

#if defined( VSHADOW_TEST_VSHADOWMOUNT )
on_error:
	return( EXIT_FAILURE );
#endif
}

