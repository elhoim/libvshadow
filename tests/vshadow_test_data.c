/*
 * Test data functions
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
#include <types.h>

#include "vshadow_test_data.h"
#include "vshadow_test_unused.h"

static const uint8_t vshadow_test_data_vss_identifier[ 16 ] = {
	0x6b, 0x87, 0x08, 0x38, 0x76, 0xc1, 0x48, 0x4e,
	0xb7, 0xae, 0x04, 0x04, 0x6e, 0x6c, 0xc7, 0x52
};

/* Used as the IO handle of the file IO handle that cannot be freed
 */
static int vshadow_test_data_io_handle = 0;

/* Determines if the IO handle is open, which it never is
 * Returns 0
 */
static int vshadow_test_data_is_open(
            intptr_t *io_handle VSHADOW_TEST_ATTRIBUTE_UNUSED,
            libcerror_error_t **error VSHADOW_TEST_ATTRIBUTE_UNUSED )
{
	VSHADOW_TEST_UNREFERENCED_PARAMETER( io_handle )
	VSHADOW_TEST_UNREFERENCED_PARAMETER( error )

	return( 0 );
}

/* Closes the IO handle
 * Returns 0
 */
static int vshadow_test_data_close(
            intptr_t *io_handle VSHADOW_TEST_ATTRIBUTE_UNUSED,
            libcerror_error_t **error VSHADOW_TEST_ATTRIBUTE_UNUSED )
{
	VSHADOW_TEST_UNREFERENCED_PARAMETER( io_handle )
	VSHADOW_TEST_UNREFERENCED_PARAMETER( error )

	return( 0 );
}

/* Fails to free the IO handle
 * Returns -1
 */
static int vshadow_test_data_free_io_handle(
            intptr_t **io_handle VSHADOW_TEST_ATTRIBUTE_UNUSED,
            libcerror_error_t **error )
{
	VSHADOW_TEST_UNREFERENCED_PARAMETER( io_handle )

	libcerror_error_set(
	 error,
	 LIBCERROR_ERROR_DOMAIN_RUNTIME,
	 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
	 "unable to free IO handle." );

	return( -1 );
}

/* Creates a file IO handle of which the IO handle cannot be freed
 * Closing the handle fails if close_fails is not 0
 * libbfio_handle_free still frees the handle itself
 * Returns 1 if successful or -1 on error
 */
int vshadow_test_data_create_failing_file_io_handle(
     libbfio_handle_t **file_io_handle,
     int close_fails,
     libcerror_error_t **error )
{
	return( libbfio_handle_initialize(
	         file_io_handle,
	         (intptr_t *) &vshadow_test_data_io_handle,
	         &vshadow_test_data_free_io_handle,
	         NULL,
	         NULL,
	         ( close_fails != 0 ) ? NULL : &vshadow_test_data_close,
	         NULL,
	         NULL,
	         NULL,
	         NULL,
	         &vshadow_test_data_is_open,
	         NULL,
	         LIBBFIO_FLAG_IO_HANDLE_MANAGED,
	         error ) );
}

/* Sets a NTFS volume header
 */
static void vshadow_test_data_set_ntfs_header(
             uint8_t *data )
{
	(void) memory_copy(
	        &( data[ 3 ] ),
	        "NTFS    ",
	        8 );

	byte_stream_copy_from_uint16_little_endian(
	 &( data[ 11 ] ),
	 512 );

	data[ 13 ] = 8;

	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 40 ] ),
	 (uint64_t) ( VSHADOW_TEST_DATA_VOLUME_SIZE / 512 ) - 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 64 ] ),
	 246 );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 68 ] ),
	 1 );

	data[ 510 ] = 0x55;
	data[ 511 ] = 0xaa;
}

/* Sets a VSS block header
 */
static void vshadow_test_data_set_block_header(
             uint8_t *data,
             uint32_t record_type )
{
	(void) memory_copy(
	        data,
	        vshadow_test_data_vss_identifier,
	        16 );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 16 ] ),
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 20 ] ),
	 record_type );
}

/* Sets a store block list entry
 */
static void vshadow_test_data_set_block_list_entry(
             uint8_t *data,
             uint64_t original_offset,
             uint64_t relative_offset,
             uint64_t offset,
             uint32_t flags,
             uint32_t bitmap )
{
	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 0 ] ),
	 original_offset );

	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 8 ] ),
	 relative_offset );

	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 16 ] ),
	 offset );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 24 ] ),
	 flags );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 28 ] ),
	 bitmap );
}

/* Sets the catalog entries of a store
 */
static void vshadow_test_data_set_catalog_entries(
             uint8_t *data,
             uint8_t identifier,
             uint64_t creation_time,
             uint64_t block_list_offset,
             uint64_t header_offset,
             uint64_t block_range_list_offset,
             uint64_t bitmap_offset,
             uint64_t previous_bitmap_offset )
{
	/* Catalog entry type 2
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 0 ] ),
	 (uint64_t) 2 );

	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 8 ] ),
	 (uint64_t) VSHADOW_TEST_DATA_VOLUME_SIZE );

	data[ 16 ] = identifier;

	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 48 ] ),
	 creation_time );

	/* Catalog entry type 3
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 128 ] ),
	 (uint64_t) 3 );

	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 128 + 8 ] ),
	 block_list_offset );

	data[ 128 + 16 ] = identifier;

	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 128 + 32 ] ),
	 header_offset );

	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 128 + 40 ] ),
	 block_range_list_offset );

	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 128 + 48 ] ),
	 bitmap_offset );

	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 128 + 72 ] ),
	 previous_bitmap_offset );
}

/* Sets a store header
 */
static void vshadow_test_data_set_store_header(
             uint8_t *data,
             uint8_t identifier )
{
	vshadow_test_data_set_block_header(
	 data,
	 4 );

	/* The copy identifier, copy set identifier and attribute flags
	 */
	data[ 128 + 16 ] = (uint8_t) ( identifier + 1 );
	data[ 128 + 32 ] = (uint8_t) ( identifier + 2 );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 128 + 56 ] ),
	 0x0042000dUL );

	/* The operating and service machine strings
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( data[ 128 + 64 ] ),
	 4 );

	data[ 128 + 66 ] = 'A';

	byte_stream_copy_from_uint16_little_endian(
	 &( data[ 128 + 70 ] ),
	 4 );

	data[ 128 + 72 ] = 'B';
}

/* Creates a synthetic NTFS volume with 2 VSS stores
 *
 * Store 0 (the oldest):
 *   block at 0x30000 stored at 0x24000
 *   block at 0x34000 forwarded to 0x38000
 * Store 1 (the newest):
 *   block at 0x38000 stored at 0x28000
 *   block at 0x3c000 with an overlay of the first 1024 bytes stored at 0x2c000
 *   block at 0x34000 set in the current and previous bitmap
 *
 * Store 0 also has a block range list at 0x40000
 *
 * The blocks at 0x24000, 0x28000 and 0x2c000 are filled with 0x55, 0x66 and 0x77
 * and the blocks at 0x30000 up to 0x40000 with 0xa0 up to 0xa3
 *
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_data_create_volume(
     uint8_t *volume_data,
     size_t volume_data_size )
{
	int block_index = 0;

	if( ( volume_data == NULL )
	 || ( volume_data_size != (size_t) VSHADOW_TEST_DATA_VOLUME_SIZE ) )
	{
		return( 0 );
	}
	if( memory_set(
	     volume_data,
	     0,
	     volume_data_size ) == NULL )
	{
		return( 0 );
	}
	vshadow_test_data_set_ntfs_header(
	 volume_data );

	vshadow_test_data_set_ntfs_header(
	 &( volume_data[ VSHADOW_TEST_DATA_VOLUME_SIZE - 512 ] ) );

	/* VSS volume header
	 */
	vshadow_test_data_set_block_header(
	 &( volume_data[ 0x1e00 ] ),
	 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x1e00 + 48 ] ),
	 (uint64_t) 0x4000 );

	/* Catalog
	 */
	vshadow_test_data_set_block_header(
	 &( volume_data[ 0x4000 ] ),
	 2 );

	vshadow_test_data_set_catalog_entries(
	 &( volume_data[ 0x4080 ] ),
	 0x11,
	 (uint64_t) 130000000000000000ULL,
	 0x0c000,
	 0x08000,
	 0x40000,
	 0x10000,
	 0 );

	vshadow_test_data_set_catalog_entries(
	 &( volume_data[ 0x4180 ] ),
	 0x21,
	 (uint64_t) 130000000000000001ULL,
	 0x18000,
	 0x14000,
	 0,
	 0x1c000,
	 0x20000 );

	/* Store 0
	 */
	vshadow_test_data_set_store_header(
	 &( volume_data[ 0x08000 ] ),
	 0x11 );

	vshadow_test_data_set_block_header(
	 &( volume_data[ 0x0c000 ] ),
	 3 );

	vshadow_test_data_set_block_list_entry(
	 &( volume_data[ 0x0c000 + 128 ] ),
	 0x30000,
	 0,
	 0x24000,
	 0,
	 0 );

	vshadow_test_data_set_block_list_entry(
	 &( volume_data[ 0x0c000 + 160 ] ),
	 0x34000,
	 0x38000,
	 0,
	 1,
	 0 );

	vshadow_test_data_set_block_header(
	 &( volume_data[ 0x10000 ] ),
	 6 );

	vshadow_test_data_set_block_header(
	 &( volume_data[ 0x40000 ] ),
	 5 );

	/* Store block range list entry: offset, relative offset and size
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x40000 + 128 ] ),
	 (uint64_t) 0x24000 );

	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x40000 + 136 ] ),
	 (uint64_t) 0 );

	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x40000 + 144 ] ),
	 (uint64_t) 0x4000 );

	/* Store 1
	 */
	vshadow_test_data_set_store_header(
	 &( volume_data[ 0x14000 ] ),
	 0x21 );

	vshadow_test_data_set_block_header(
	 &( volume_data[ 0x18000 ] ),
	 3 );

	vshadow_test_data_set_block_list_entry(
	 &( volume_data[ 0x18000 + 128 ] ),
	 0x38000,
	 0,
	 0x28000,
	 0,
	 0 );

	vshadow_test_data_set_block_list_entry(
	 &( volume_data[ 0x18000 + 160 ] ),
	 0x3c000,
	 0,
	 0x2c000,
	 2,
	 0x00000003UL );

	/* Bit 13 of the bitmaps represents the block at 0x34000
	 */
	vshadow_test_data_set_block_header(
	 &( volume_data[ 0x1c000 ] ),
	 6 );

	volume_data[ 0x1c000 + 129 ] = 0x20;

	vshadow_test_data_set_block_header(
	 &( volume_data[ 0x20000 ] ),
	 6 );

	volume_data[ 0x20000 + 129 ] = 0x20;

	/* Data blocks
	 */
	if( ( memory_set(
	       &( volume_data[ 0x24000 ] ),
	       0x55,
	       0x4000 ) == NULL )
	 || ( memory_set(
	       &( volume_data[ 0x28000 ] ),
	       0x66,
	       0x4000 ) == NULL )
	 || ( memory_set(
	       &( volume_data[ 0x2c000 ] ),
	       0x77,
	       0x4000 ) == NULL ) )
	{
		return( 0 );
	}
	for( block_index = 0;
	     block_index < 4;
	     block_index++ )
	{
		if( memory_set(
		     &( volume_data[ 0x30000 + ( block_index * 0x4000 ) ] ),
		     0xa0 + block_index,
		     0x4000 ) == NULL )
		{
			return( 0 );
		}
	}
	return( 1 );
}

/* Writes data to a file
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_data_write_file(
     const char *filename,
     const uint8_t *data,
     size_t data_size )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	write_count = file_stream_write(
	               file_stream,
	               data,
	               data_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( 0 );
	}
	if( write_count != data_size )
	{
		return( 0 );
	}
	return( 1 );
}

/* Writes the synthetic NTFS volume with 2 VSS stores to a file
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_data_create_volume_file(
     const char *filename )
{
	uint8_t *volume_data = NULL;
	int result           = 0;

	volume_data = (uint8_t *) memory_allocate(
	                           VSHADOW_TEST_DATA_VOLUME_SIZE );

	if( volume_data == NULL )
	{
		return( 0 );
	}
	result = vshadow_test_data_create_volume(
	          volume_data,
	          VSHADOW_TEST_DATA_VOLUME_SIZE );

	if( result == 1 )
	{
		result = vshadow_test_data_write_file(
		          filename,
		          volume_data,
		          VSHADOW_TEST_DATA_VOLUME_SIZE );
	}
	memory_free(
	 volume_data );

	return( result );
}

