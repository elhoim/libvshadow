/*
 * Tools test data functions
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

#include "vshadow_test_tools_data.h"

static const uint8_t vshadow_test_tools_vss_identifier[ 16 ] = {
	0x6b, 0x87, 0x08, 0x38, 0x76, 0xc1, 0x48, 0x4e,
	0xb7, 0xae, 0x04, 0x04, 0x6e, 0x6c, 0xc7, 0x52
};

/* Populates a 512-byte NTFS volume header buffer
 * Returns 1 if successful or 0 if not
 */
static int vshadow_test_tools_fill_ntfs_header(
            uint8_t *header_data,
            uint64_t total_sectors )
{
	void *memcpy_result = NULL;
	void *memset_result = NULL;

	memset_result = memory_set(
	                 header_data,
	                 0,
	                 512 );

	if( memset_result == NULL )
	{
		return( 0 );
	}
	memcpy_result = memory_copy(
	                 &( header_data[ 3 ] ),
	                 "NTFS    ",
	                 8 );

	if( memcpy_result == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( header_data[ 11 ] ),
	 512 );

	header_data[ 13 ] = 8;

	byte_stream_copy_from_uint64_little_endian(
	 &( header_data[ 40 ] ),
	 total_sectors );

	byte_stream_copy_from_uint32_little_endian(
	 &( header_data[ 64 ] ),
	 246 );

	byte_stream_copy_from_uint32_little_endian(
	 &( header_data[ 68 ] ),
	 1 );

	header_data[ 510 ] = 0x55;
	header_data[ 511 ] = 0xaa;

	return( 1 );
}

/* Populates a 128-byte VSS block header
 * Returns 1 if successful or 0 if not
 */
static int vshadow_test_tools_fill_block_header(
            uint8_t *block_data,
            uint32_t record_type,
            uint64_t next_offset )
{
	void *memcpy_result = NULL;

	memcpy_result = memory_copy(
	                 block_data,
	                 vshadow_test_tools_vss_identifier,
	                 16 );

	if( memcpy_result == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 16 ] ),
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 20 ] ),
	 record_type );

	byte_stream_copy_from_uint64_little_endian(
	 &( block_data[ 40 ] ),
	 next_offset );

	return( 1 );
}

/* Creates a synthetic 112 KiB NTFS+VSS volume file with 2 stores:
 * store 0 without in-volume data, and store 1 with in-volume data, store header,
 * 1 direct block descriptor, bitmap, and data block
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_create_volume_file(
     const system_character_t *filename )
{
	FILE *file_stream       = NULL;
	uint8_t *volume_data    = NULL;
	void *memcpy_result     = NULL;
	void *memset_result     = NULL;
	size_t volume_data_size = 0x1c000;
	size_t write_count      = 0;

	volume_data = (uint8_t *) memory_allocate(
	                           volume_data_size );

	if( volume_data == NULL )
	{
		return( 0 );
	}
	memset_result = memory_set(
	                 volume_data,
	                 0,
	                 volume_data_size );

	if( memset_result == NULL )
	{
		goto on_error;
	}
	/* Primary NTFS header at 0x00000 and backup at 0x1be00 (total_sectors = 223 -> 0x1c000)
	 */
	if( vshadow_test_tools_fill_ntfs_header(
	     volume_data,
	     223ULL ) != 1 )
	{
		goto on_error;
	}
	if( vshadow_test_tools_fill_ntfs_header(
	     &( volume_data[ 0x1be00 ] ),
	     223ULL ) != 1 )
	{
		goto on_error;
	}
	/* VSS volume header at 0x01e00 pointing catalog_offset to 0x04000
	 */
	memcpy_result = memory_copy(
	                 &( volume_data[ 0x01e00 ] ),
	                 vshadow_test_tools_vss_identifier,
	                 16 );

	if( memcpy_result == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( volume_data[ 0x01e00 + 16 ] ),
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( volume_data[ 0x01e00 + 20 ] ),
	 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x01e00 + 48 ] ),
	 0x04000ULL );

	/* VSS catalog block at 0x04000 (record_type = 2)
	 */
	if( vshadow_test_tools_fill_block_header(
	     &( volume_data[ 0x04000 ] ),
	     2,
	     0 ) != 1 )
	{
		goto on_error;
	}
	/* Catalog entry 0 (0x04080): type 2 store descriptor #0 (no in-volume data)
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x04080 ] ),
	 2ULL );

	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x04080 + 8 ] ),
	 (uint64_t) volume_data_size );

	volume_data[ 0x04080 + 16 ] = 0x11;

	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x04080 + 48 ] ),
	 130000000000000000ULL );

	/* Catalog entry 1 (0x04100): type 2 store descriptor #1
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x04100 ] ),
	 2ULL );

	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x04100 + 8 ] ),
	 (uint64_t) volume_data_size );

	volume_data[ 0x04100 + 16 ] = 0x22;

	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x04100 + 48 ] ),
	 130000000000000001ULL );

	/* Catalog entry 2 (0x04180): type 3 store descriptor #1 (in-volume data)
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x04180 ] ),
	 3ULL );

	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x04180 + 8 ] ),
	 0x0c000ULL );

	volume_data[ 0x04180 + 16 ] = 0x22;

	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x04180 + 32 ] ),
	 0x08000ULL );

	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x04180 + 48 ] ),
	 0x10000ULL );

	/* Store header at 0x08000 (record_type = 4)
	 */
	if( vshadow_test_tools_fill_block_header(
	     &( volume_data[ 0x08000 ] ),
	     4,
	     0 ) != 1 )
	{
		goto on_error;
	}
	volume_data[ 0x08000 + 144 ] = 0xaa;
	volume_data[ 0x08000 + 160 ] = 0xbb;

	byte_stream_copy_from_uint32_little_endian(
	 &( volume_data[ 0x08000 + 184 ] ),
	 0x00000001UL );

	byte_stream_copy_from_uint16_little_endian(
	 &( volume_data[ 0x08000 + 192 ] ),
	 4 );

	volume_data[ 0x08000 + 194 ] = 'A';

	byte_stream_copy_from_uint16_little_endian(
	 &( volume_data[ 0x08000 + 198 ] ),
	 4 );

	volume_data[ 0x08000 + 200 ] = 'B';

	/* Store block list at 0x0c000 (record_type = 3): 1 direct block descriptor
	 */
	if( vshadow_test_tools_fill_block_header(
	     &( volume_data[ 0x0c000 ] ),
	     3,
	     0 ) != 1 )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x0c000 + 128 ] ),
	 0x00000ULL );

	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x0c000 + 128 + 8 ] ),
	 0x04000ULL );

	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 0x0c000 + 128 + 16 ] ),
	 0x14000ULL );

	/* Store bitmap at 0x10000 (record_type = 6)
	 */
	if( vshadow_test_tools_fill_block_header(
	     &( volume_data[ 0x10000 ] ),
	     6,
	     0 ) != 1 )
	{
		goto on_error;
	}
	volume_data[ 0x10000 + 128 ] = 0x01;

	/* Data block at 0x14000 filled with 0x55
	 */
	memset_result = memory_set(
	                 &( volume_data[ 0x14000 ] ),
	                 0x55,
	                 0x4000 );

	if( memset_result == NULL )
	{
		goto on_error;
	}
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_WRITE );

	if( file_stream == NULL )
	{
		goto on_error;
	}
	write_count = file_stream_write(
	               file_stream,
	               volume_data,
	               volume_data_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		file_stream = NULL;

		goto on_error;
	}
	file_stream = NULL;

	memory_free(
	 volume_data );

	if( write_count != volume_data_size )
	{
		return( 0 );
	}
	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

/* Creates a 16 KiB zeroed file without a VSS signature
 * Returns 1 if successful or 0 if not
 */
int vshadow_test_tools_create_non_vss_file(
     const system_character_t *filename )
{
	FILE *file_stream    = NULL;
	uint8_t *file_data   = NULL;
	void *memset_result  = NULL;
	size_t file_size     = 0x4000;
	size_t write_count   = 0;

	file_data = (uint8_t *) memory_allocate(
	                         file_size );

	if( file_data == NULL )
	{
		return( 0 );
	}
	memset_result = memory_set(
	                 file_data,
	                 0,
	                 file_size );

	if( memset_result == NULL )
	{
		goto on_error;
	}
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_WRITE );

	if( file_stream == NULL )
	{
		goto on_error;
	}
	write_count = file_stream_write(
	               file_stream,
	               file_data,
	               file_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		file_stream = NULL;

		goto on_error;
	}
	file_stream = NULL;

	memory_free(
	 file_data );

	if( write_count != file_size )
	{
		return( 0 );
	}
	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	return( 0 );
}
