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

#include <common.h>
#include <types.h>

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define VSHADOW_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( VSHADOW_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef VSHADOW_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "vshadow_test_rwlock.h"

#if defined( HAVE_VSHADOW_TEST_RWLOCK )

#include <errno.h>
#include <pthread.h>

static int (*vshadow_test_real_pthread_rwlock_init)(pthread_rwlock_t *, const pthread_rwlockattr_t *) = NULL;
int vshadow_test_pthread_rwlock_init_attempts_before_fail = -1;

/* Custom pthread_rwlock_init for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_init(
     pthread_rwlock_t *rwlock,
     const pthread_rwlockattr_t *attributes )
{
	int result = 0;

	if( vshadow_test_real_pthread_rwlock_init == NULL )
	{
		vshadow_test_real_pthread_rwlock_init = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_rwlock_init" );

		if( vshadow_test_real_pthread_rwlock_init == NULL )
		{
			return( EINVAL );
		}
	}
	if( vshadow_test_pthread_rwlock_init_attempts_before_fail == 0 )
	{
		vshadow_test_pthread_rwlock_init_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( vshadow_test_pthread_rwlock_init_attempts_before_fail > 0 )
	{
		vshadow_test_pthread_rwlock_init_attempts_before_fail--;
	}
	result = vshadow_test_real_pthread_rwlock_init(
	          rwlock,
	          attributes );

	return( result );
}

static int (*vshadow_test_real_pthread_rwlock_destroy)(pthread_rwlock_t *) = NULL;
int vshadow_test_pthread_rwlock_destroy_attempts_before_fail = -1;

/* Custom pthread_rwlock_destroy for testing error cases
 * Note the lock is changed before the error is returned, to prevent dead locks
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_destroy(
     pthread_rwlock_t *rwlock )
{
	int result = 0;

	if( vshadow_test_real_pthread_rwlock_destroy == NULL )
	{
		vshadow_test_real_pthread_rwlock_destroy = dlsym(
		                                           RTLD_NEXT,
		                                           "pthread_rwlock_destroy" );

		if( vshadow_test_real_pthread_rwlock_destroy == NULL )
		{
			return( EINVAL );
		}
	}
	result = vshadow_test_real_pthread_rwlock_destroy(
	          rwlock );

	if( vshadow_test_pthread_rwlock_destroy_attempts_before_fail == 0 )
	{
		vshadow_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( vshadow_test_pthread_rwlock_destroy_attempts_before_fail > 0 )
	{
		vshadow_test_pthread_rwlock_destroy_attempts_before_fail--;
	}
	return( result );
}

static int (*vshadow_test_real_pthread_rwlock_rdlock)(pthread_rwlock_t *) = NULL;
int vshadow_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

/* Custom pthread_rwlock_rdlock for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_rdlock(
     pthread_rwlock_t *rwlock )
{
	int result = 0;

	if( vshadow_test_real_pthread_rwlock_rdlock == NULL )
	{
		vshadow_test_real_pthread_rwlock_rdlock = dlsym(
		                                          RTLD_NEXT,
		                                          "pthread_rwlock_rdlock" );

		if( vshadow_test_real_pthread_rwlock_rdlock == NULL )
		{
			return( EINVAL );
		}
	}
	if( vshadow_test_pthread_rwlock_rdlock_attempts_before_fail == 0 )
	{
		vshadow_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( vshadow_test_pthread_rwlock_rdlock_attempts_before_fail > 0 )
	{
		vshadow_test_pthread_rwlock_rdlock_attempts_before_fail--;
	}
	result = vshadow_test_real_pthread_rwlock_rdlock(
	          rwlock );

	return( result );
}

static int (*vshadow_test_real_pthread_rwlock_wrlock)(pthread_rwlock_t *) = NULL;
int vshadow_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

/* Custom pthread_rwlock_wrlock for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_wrlock(
     pthread_rwlock_t *rwlock )
{
	int result = 0;

	if( vshadow_test_real_pthread_rwlock_wrlock == NULL )
	{
		vshadow_test_real_pthread_rwlock_wrlock = dlsym(
		                                          RTLD_NEXT,
		                                          "pthread_rwlock_wrlock" );

		if( vshadow_test_real_pthread_rwlock_wrlock == NULL )
		{
			return( EINVAL );
		}
	}
	if( vshadow_test_pthread_rwlock_wrlock_attempts_before_fail == 0 )
	{
		vshadow_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( vshadow_test_pthread_rwlock_wrlock_attempts_before_fail > 0 )
	{
		vshadow_test_pthread_rwlock_wrlock_attempts_before_fail--;
	}
	result = vshadow_test_real_pthread_rwlock_wrlock(
	          rwlock );

	return( result );
}

static int (*vshadow_test_real_pthread_rwlock_unlock)(pthread_rwlock_t *) = NULL;
int vshadow_test_pthread_rwlock_unlock_attempts_before_fail = -1;

/* Custom pthread_rwlock_unlock for testing error cases
 * Note the lock is changed before the error is returned, to prevent dead locks
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_unlock(
     pthread_rwlock_t *rwlock )
{
	int result = 0;

	if( vshadow_test_real_pthread_rwlock_unlock == NULL )
	{
		vshadow_test_real_pthread_rwlock_unlock = dlsym(
		                                          RTLD_NEXT,
		                                          "pthread_rwlock_unlock" );

		if( vshadow_test_real_pthread_rwlock_unlock == NULL )
		{
			return( EINVAL );
		}
	}
	result = vshadow_test_real_pthread_rwlock_unlock(
	          rwlock );

	if( vshadow_test_pthread_rwlock_unlock_attempts_before_fail == 0 )
	{
		vshadow_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( vshadow_test_pthread_rwlock_unlock_attempts_before_fail > 0 )
	{
		vshadow_test_pthread_rwlock_unlock_attempts_before_fail--;
	}
	return( result );
}

#endif /* defined( HAVE_VSHADOW_TEST_RWLOCK ) */

#if defined( HAVE_VSHADOW_TEST_MEMORY )

/* Retrieves the attempts before fail counter of a specific type of fault
 * Returns the counter or NULL if not supported
 */
int *vshadow_test_get_fault_counter(
      int fault_type )
{
	switch( fault_type )
	{
		case VSHADOW_TEST_FAULT_TYPE_MALLOC:
			return( &vshadow_test_malloc_attempts_before_fail );

/* An optimizing compiler removes the checks of the result of memcpy and memset
 */
#if !defined( __OPTIMIZE__ )
		case VSHADOW_TEST_FAULT_TYPE_MEMCPY:
			return( &vshadow_test_memcpy_attempts_before_fail );

		case VSHADOW_TEST_FAULT_TYPE_MEMSET:
			return( &vshadow_test_memset_attempts_before_fail );

#endif

		case VSHADOW_TEST_FAULT_TYPE_REALLOC:
			return( &vshadow_test_realloc_attempts_before_fail );

#if defined( HAVE_VSHADOW_TEST_RWLOCK )
		case VSHADOW_TEST_FAULT_TYPE_RWLOCK_INIT:
			return( &vshadow_test_pthread_rwlock_init_attempts_before_fail );

		case VSHADOW_TEST_FAULT_TYPE_RWLOCK_RDLOCK:
			return( &vshadow_test_pthread_rwlock_rdlock_attempts_before_fail );

		case VSHADOW_TEST_FAULT_TYPE_RWLOCK_WRLOCK:
			return( &vshadow_test_pthread_rwlock_wrlock_attempts_before_fail );

		case VSHADOW_TEST_FAULT_TYPE_RWLOCK_UNLOCK:
			return( &vshadow_test_pthread_rwlock_unlock_attempts_before_fail );

		case VSHADOW_TEST_FAULT_TYPE_RWLOCK_DESTROY:
			return( &vshadow_test_pthread_rwlock_destroy_attempts_before_fail );
#endif
		default:
			break;
	}
	return( NULL );
}

#endif /* defined( HAVE_VSHADOW_TEST_MEMORY ) */

