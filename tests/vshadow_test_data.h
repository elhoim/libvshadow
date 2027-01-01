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

#if !defined( _VSHADOW_TEST_DATA_H )
#define _VSHADOW_TEST_DATA_H

#include <common.h>
#include <types.h>

#include "vshadow_test_libbfio.h"
#include "vshadow_test_libcerror.h"

#if defined( __cplusplus )
extern "C" {
#endif

/* The size of the synthetic volume
 */
#define VSHADOW_TEST_DATA_VOLUME_SIZE	0x48000

int vshadow_test_data_create_volume(
     uint8_t *volume_data,
     size_t volume_data_size );

int vshadow_test_data_write_file(
     const char *filename,
     const uint8_t *data,
     size_t data_size );

int vshadow_test_data_create_volume_file(
     const char *filename );

int vshadow_test_data_create_failing_file_io_handle(
     libbfio_handle_t **file_io_handle,
     int close_fails,
     libcerror_error_t **error );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _VSHADOW_TEST_DATA_H ) */
