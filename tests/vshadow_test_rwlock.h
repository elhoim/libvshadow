/*
 * Read/write lock functions for testing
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

#if !defined( _VSHADOW_TEST_RWLOCK_H )
#define _VSHADOW_TEST_RWLOCK_H

#include <common.h>

#include "vshadow_test_memory.h"

#if defined( __cplusplus )
extern "C" {
#endif

/* Read/write lock tests require dlsym and POSIX threads
 */
#if defined( HAVE_VSHADOW_TEST_MEMORY ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) && !defined( __APPLE__ )
#define HAVE_VSHADOW_TEST_RWLOCK	1
#endif

#if defined( HAVE_VSHADOW_TEST_RWLOCK )

extern int vshadow_test_pthread_rwlock_init_attempts_before_fail;

extern int vshadow_test_pthread_rwlock_destroy_attempts_before_fail;

extern int vshadow_test_pthread_rwlock_rdlock_attempts_before_fail;

extern int vshadow_test_pthread_rwlock_wrlock_attempts_before_fail;

extern int vshadow_test_pthread_rwlock_unlock_attempts_before_fail;

#endif /* defined( HAVE_VSHADOW_TEST_RWLOCK ) */

#if defined( HAVE_VSHADOW_TEST_MEMORY )

/* The types of faults, where the failing memory functions come first
 */
enum VSHADOW_TEST_FAULT_TYPES
{
	VSHADOW_TEST_FAULT_TYPE_MALLOC,
	VSHADOW_TEST_FAULT_TYPE_MEMCPY,
	VSHADOW_TEST_FAULT_TYPE_MEMSET,
	VSHADOW_TEST_FAULT_TYPE_REALLOC,
	VSHADOW_TEST_FAULT_TYPE_RWLOCK_INIT,
	VSHADOW_TEST_FAULT_TYPE_RWLOCK_RDLOCK,
	VSHADOW_TEST_FAULT_TYPE_RWLOCK_WRLOCK,
	VSHADOW_TEST_FAULT_TYPE_RWLOCK_UNLOCK,
	VSHADOW_TEST_FAULT_TYPE_RWLOCK_DESTROY
};

#define VSHADOW_TEST_NUMBER_OF_MEMORY_FAULT_TYPES	4

#define VSHADOW_TEST_NUMBER_OF_FAULT_TYPES		9

int *vshadow_test_get_fault_counter(
      int fault_type );

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _VSHADOW_TEST_RWLOCK_H ) */

