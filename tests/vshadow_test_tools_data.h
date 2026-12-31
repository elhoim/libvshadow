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

#if !defined( _VSHADOW_TEST_TOOLS_DATA_H )
#define _VSHADOW_TEST_TOOLS_DATA_H

#include <common.h>
#include <types.h>

#if defined( __cplusplus )
extern "C" {
#endif

int vshadow_test_tools_create_volume_file(
     const system_character_t *filename );

int vshadow_test_tools_create_non_vss_file(
     const system_character_t *filename );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _VSHADOW_TEST_TOOLS_DATA_H ) */
