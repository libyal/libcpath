/*
 * Cross-platform C path functions library path testing program
 *
 * Copyright (C) 2008-2026, Joachim Metz <joachim.metz@gmail.com>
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

#if defined( WINAPI ) && ( WINVER <= 0x0500 )
#include <system_string.h>
#endif

#include <types.h>
#include <wide_string.h>

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define CPATH_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( CPATH_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef CPATH_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#if defined( HAVE_ERRNO_H )
#include <errno.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if !defined( WINAPI ) && defined( HAVE_MKDIR )
#include <sys/stat.h>
#include <unistd.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && !defined( __clang__ ) && !defined( __CYGWIN__ )
#define HAVE_CPATH_TEST_FUNCTION_HOOK	1
#endif

#include "cpath_test_libcerror.h"
#include "cpath_test_libcpath.h"
#include "cpath_test_macros.h"
#include "cpath_test_memory.h"
#include "cpath_test_unused.h"

#include "../libcpath/libcpath_definitions.h"
#include "../libcpath/libcpath_path.h"

#if defined( HAVE_CPATH_TEST_FUNCTION_HOOK )

static int (*cpath_test_real_chdir)(const char *) = NULL;
int cpath_test_chdir_attempts_before_fail         = -1;

/* Custom chdir for testing error cases
 * Returns 0 if successful or an error value otherwise
 */
int chdir(
     const char *path )
{
	int result = 0;

	if( cpath_test_real_chdir == NULL )
	{
		cpath_test_real_chdir = dlsym(
		                         RTLD_NEXT,
		                         "chdir" );

		if( cpath_test_real_chdir == NULL )
		{
			return( -1 );
		}
	}
	if( cpath_test_chdir_attempts_before_fail == 0 )
	{
		cpath_test_chdir_attempts_before_fail = -1;

		return( -1 );
	}
	else if( cpath_test_chdir_attempts_before_fail > 0 )
	{
		cpath_test_chdir_attempts_before_fail--;
	}
	result = cpath_test_real_chdir(
	          path );

	return( result );
}

static char *(*cpath_test_real_getcwd)(char *, size_t) = NULL;
int cpath_test_getcwd_attempts_before_fail             = -1;
const char *cpath_test_getcwd_override                 = NULL;

/* Custom getcwd for testing error cases
 * Returns the current working directory if successful or NULL otherwise
 */
char *getcwd(
       char *buf,
       size_t size )
{
	const char *override_string = NULL;
	char *result                = NULL;
	size_t override_length      = 0;

	if( cpath_test_real_getcwd == NULL )
	{
		cpath_test_real_getcwd = dlsym(
		                          RTLD_NEXT,
		                          "getcwd" );

		if( cpath_test_real_getcwd == NULL )
		{
			return( NULL );
		}
	}
	if( cpath_test_getcwd_attempts_before_fail == 0 )
	{
		cpath_test_getcwd_attempts_before_fail = -1;

		return( NULL );
	}
	else if( cpath_test_getcwd_attempts_before_fail > 0 )
	{
		cpath_test_getcwd_attempts_before_fail--;
	}
	if( cpath_test_getcwd_override != NULL )
	{
		override_string            = cpath_test_getcwd_override;
		cpath_test_getcwd_override = NULL;

		override_length = narrow_string_length(
		                   override_string );

		if( ( buf == NULL )
		 || ( size <= override_length ) )
		{
			return( NULL );
		}
		if( narrow_string_copy(
		     buf,
		     override_string,
		     override_length + 1 ) == NULL )
		{
			return( NULL );
		}
		return( buf );
	}
	result = cpath_test_real_getcwd(
	          buf,
	          size );

	return( result );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE ) && defined( HAVE_WMEMCPY )

static wchar_t *(*cpath_test_real_wmemcpy)(wchar_t *, const wchar_t *, size_t) = NULL;
int cpath_test_wmemcpy_attempts_before_fail                                    = -1;

/* Custom wmemcpy for testing memory error cases
 * Returns a pointer to the destination or NULL
 */
wchar_t *wmemcpy(
          wchar_t *destination,
          const wchar_t *source,
          size_t size )
{
	if( cpath_test_real_wmemcpy == NULL )
	{
		cpath_test_real_wmemcpy = dlsym(
		                           RTLD_NEXT,
		                           "wmemcpy" );

		if( cpath_test_real_wmemcpy == NULL )
		{
			return( NULL );
		}
	}
	if( cpath_test_wmemcpy_attempts_before_fail == 0 )
	{
		cpath_test_wmemcpy_attempts_before_fail = -1;

		return( NULL );
	}
	else if( cpath_test_wmemcpy_attempts_before_fail > 0 )
	{
		cpath_test_wmemcpy_attempts_before_fail--;
	}
	destination = cpath_test_real_wmemcpy(
	               destination,
	               source,
	               size );

	return( destination );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) && defined( HAVE_WMEMCPY ) */

#endif /* defined( HAVE_CPATH_TEST_FUNCTION_HOOK ) */

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 )

/* Tests the libcpath_CloseHandle function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_CloseHandle(
     void )
{
	HANDLE library_handle = NULL;
	BOOL result           = FALSE;

	/* Test regular cases
	 */
#if defined( TODO )
	library_handle = LoadLibrary(
	                  _SYSTEM_STRING( "kernel32.dll" ) );

	result = libcpath_CloseHandle(
	          library_handle );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 TRUE );
#endif

	/* Test error cases
	 */
	result = libcpath_CloseHandle(
	          NULL );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 FALSE );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libcpath_SetCurrentDirectoryA function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_SetCurrentDirectoryA(
     void )
{
	BOOL result = FALSE;

	/* Test regular cases
	 */
	result = libcpath_SetCurrentDirectoryA(
	          "." );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 TRUE );

	/* Test error cases
	 */
	result = libcpath_SetCurrentDirectoryA(
	          NULL );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 FALSE );

	result = libcpath_SetCurrentDirectoryA(
	          "bogus" );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 FALSE );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 ) */

/* Tests the libcpath_path_change_directory function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_change_directory(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
#if defined( WINAPI ) && defined( __CYGWIN__ )

	libcpath_path_change_directory(
	 ".",
	 &error );

	/* Note that on Cygwin SetCurrentDirectoryA can return path too long.
	 */
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#else
	result = libcpath_path_change_directory(
	          ".",
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( WINAPI ) && defined( __CYGWIN__ ) */

	/* Test error cases
	 */
	result = libcpath_path_change_directory(
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases with a non-existing directory
	 */
	result = libcpath_path_change_directory(
	          "cpath_test_nonexistent_dir",
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CPATH_TEST_FUNCTION_HOOK )

	/* Test libcpath_path_change_directory with chdir failing
	 */
	cpath_test_chdir_attempts_before_fail = 0;

	result = libcpath_path_change_directory(
	          ".",
	          &error );

	if( cpath_test_chdir_attempts_before_fail != -1 )
	{
		cpath_test_chdir_attempts_before_fail = -1;
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_FUNCTION_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 )

/* Tests the libcpath_GetCurrentDirectoryA function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_GetCurrentDirectoryA(
     void )
{
	char buffer[ 256 ];

	DWORD result = 0;

	/* Test regular cases
	 */
	result = libcpath_GetCurrentDirectoryA(
	          256,
	          buffer );

	CPATH_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_GetCurrentDirectoryA(
	          0,
	          NULL );

	CPATH_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 ) */

/* Tests the libcpath_path_get_current_working_directory function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_current_working_directory(
     void )
{
	libcerror_error_t *error              = NULL;
	char *current_working_directory       = NULL;
	size_t current_working_directory_size = 0;
	int result                            = 0;

	/* Test regular cases
	 */
	result = libcpath_path_get_current_working_directory(
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "current_working_directory",
	 current_working_directory );

	memory_free(
	 current_working_directory );

	current_working_directory = NULL;

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcpath_path_get_current_working_directory(
	          NULL,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	current_working_directory = (char *) 0x12345678UL;

	result = libcpath_path_get_current_working_directory(
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	current_working_directory = NULL;

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_current_working_directory(
	          &current_working_directory,
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CPATH_TEST_MEMORY )

	/* Test libcpath_path_get_current_working_directory with malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 0;

	result = libcpath_path_get_current_working_directory(
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( current_working_directory != NULL )
		{
			memory_free(
			 current_working_directory );

			current_working_directory = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "current_working_directory",
		 current_working_directory );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_current_working_directory with memset failing
	 */
	cpath_test_memset_attempts_before_fail = 0;

	result = libcpath_path_get_current_working_directory(
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	if( cpath_test_memset_attempts_before_fail != -1 )
	{
		cpath_test_memset_attempts_before_fail = -1;

		if( current_working_directory != NULL )
		{
			memory_free(
			 current_working_directory );

			current_working_directory = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "current_working_directory",
		 current_working_directory );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_MEMORY ) */

#if defined( HAVE_CPATH_TEST_FUNCTION_HOOK )

	/* Test libcpath_path_get_current_working_directory with getcwd failing
	 */
	cpath_test_getcwd_attempts_before_fail = 0;

	result = libcpath_path_get_current_working_directory(
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	if( cpath_test_getcwd_attempts_before_fail != -1 )
	{
		cpath_test_getcwd_attempts_before_fail = -1;
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "current_working_directory",
		 current_working_directory );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_FUNCTION_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( current_working_directory != NULL )
	{
		memory_free(
		 current_working_directory );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 )

/* Tests the libcpath_GetFullPathNameA function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_GetFullPathNameA(
     void )
{
	char buffer[ 256 ];

	DWORD result = 0;

	/* Test regular cases
	 */
	result = libcpath_GetFullPathNameA(
	          "C:",
	          256,
	          buffer,
	          NULL );

	CPATH_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_GetFullPathNameA(
	          "C:",
	          0,
	          NULL,
	          NULL );

	CPATH_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libcpath_GetFullPathNameA(
	          "",
	          0,
	          NULL,
	          NULL );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 ) */

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI )

/* Tests the libcpath_path_get_path_type function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_path_type(
     void )
{
	libcerror_error_t *error = NULL;
	uint8_t path_type        = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libcpath_path_get_path_type(
	          ".",
	          1,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_RELATIVE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type(
	          "\\",
	          1,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_ABSOLUTE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type(
	          "c:",
	          2,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_RELATIVE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type(
	          "C:\\Windows",
	          10,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_ABSOLUTE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type(
	          "c:\\Windows",
	          10,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_ABSOLUTE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type(
	          "1:\\Windows",
	          10,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_RELATIVE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type(
	          "\\\\?\\UNC",
	          7,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_EXTENDED_LENGTH );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type(
	          "\\\\server\\share\\directory",
	          24,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_UNC );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type(
	          "\\\\?\\Volume{4c1b02c4-d990-11dc-99ae-806e6f6e6963}",
	          48,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_EXTENDED_LENGTH );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type(
	          "\\\\.\\PhysicalDrive0",
	          18,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_DEVICE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type(
	          "\\\\.\\C:",
	          6,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_DEVICE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type(
	          "\\\\.\\C:\\",
	          7,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_DEVICE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type(
	          "\\\\?\\C:\\Windows",
	          14,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_EXTENDED_LENGTH );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type(
	          "\\\\?\\UNC\\server\\share\\directory",
	          30,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_EXTENDED_LENGTH_UNC );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcpath_path_get_path_type(
	          NULL,
	          1,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_path_type(
	          ".",
	          0,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_path_type(
	          ".",
	          (size_t) SSIZE_MAX + 1,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_path_type(
	          ".",
	          1,
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libcpath_path_get_volume_name function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_volume_name(
     void )
{
	libcerror_error_t *error    = NULL;
	char *volume_name           = NULL;
	size_t directory_name_index = 0;
	size_t volume_name_length   = 0;
	int result                  = 0;

	/* Test regular cases
	 */
	result = libcpath_path_get_volume_name(
	          ".",
	          1,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 0 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 0 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_volume_name(
	          "\\",
	          1,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 (size_t) 0 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 (size_t) 0 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_volume_name(
	          "c:",
	          2,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 (size_t) 2 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 (size_t) 2 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          volume_name,
	          "c:",
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name(
	          "C:\\Windows",
	          10,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 (size_t) 2 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 (size_t) 3 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          volume_name,
	          "C:",
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name(
	          "c:\\Windows",
	          10,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 (size_t) 2 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 (size_t) 3 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          volume_name,
	          "c:",
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name(
	          "\\\\server\\share",
	          14,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 (size_t) 12 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 (size_t) 14 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          volume_name,
	          "server\\share",
	          12 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name(
	          "\\\\server\\share\\directory",
	          24,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 (size_t) 12 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 (size_t) 15 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          volume_name,
	          "server\\share",
	          12 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name(
	          "\\\\?\\Volume{4c1b02c4-d990-11dc-99ae-806e6f6e6963}",
	          48,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 44 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 48 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          volume_name,
	          "Volume{4c1b02c4-d990-11dc-99ae-806e6f6e6963}",
	          44 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name(
	          "\\\\?\\Volume{4c1b02c4-d990-11dc-99ae-806e6f6e6963}\\directory",
	          58,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 (size_t) 44 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 (size_t) 49 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          volume_name,
	          "Volume{4c1b02c4-d990-11dc-99ae-806e6f6e6963}",
	          44 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name(
	          "\\\\.\\PhysicalDrive0",
	          18,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 14 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 18 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          volume_name,
	          "PhysicalDrive0",
	          14 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name(
	          "\\\\.\\C:",
	          6,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 2 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 6 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          volume_name,
	          "C:",
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name(
	          "\\\\.\\C:\\",
	          7,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 2 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 7 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          volume_name,
	          "C:",
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name(
	          "\\\\?\\C:\\Windows",
	          14,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 2 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 7 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          volume_name,
	          "C:",
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name(
	          "\\\\?\\UNC\\server\\share\\directory",
	          30,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 12 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 21 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          volume_name,
	          "server\\share",
	          12 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name(
	          "\\\\?\\UNC\\server\\share",
	          20,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 (size_t) 12 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 (size_t) 20 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          volume_name,
	          "server\\share",
	          12 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libcpath_path_get_volume_name(
	          NULL,
	          1,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_volume_name(
	          ".",
	          0,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_volume_name(
	          ".",
	          (size_t) SSIZE_MAX + 1,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_volume_name(
	          ".",
	          1,
	          NULL,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_volume_name(
	          ".",
	          1,
	          &volume_name,
	          NULL,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_volume_name(
	          ".",
	          1,
	          &volume_name,
	          &volume_name_length,
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libcpath_path_get_current_working_directory_by_volume function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_current_working_directory_by_volume(
     void )
{
	libcerror_error_t *error              = NULL;
	char *current_working_directory       = NULL;
	size_t current_working_directory_size = 0;
	int result                            = 0;

	/* Test regular cases
	 */
	result = libcpath_path_get_current_working_directory_by_volume(
	          "C:",
	          2,
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "current_working_directory",
	 current_working_directory );

	memory_free(
	 current_working_directory );

	current_working_directory = NULL;

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcpath_path_get_current_working_directory_by_volume(
	          NULL,
	          2,
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_current_working_directory_by_volume(
	          "C:",
	          0,
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_current_working_directory_by_volume(
	          "C:",
	          (size_t) SSIZE_MAX + 1,
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_current_working_directory_by_volume(
	          "C:",
	          2,
	          NULL,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	current_working_directory = (char *) 0x12345678UL;

	result = libcpath_path_get_current_working_directory_by_volume(
	          "C:",
	          2,
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	current_working_directory = NULL;

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_current_working_directory_by_volume(
	          "C:",
	          2,
	          &current_working_directory,
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_current_working_directory_by_volume(
	          "",
	          1,
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "current_working_directory",
	 current_working_directory );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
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
	if( current_working_directory != NULL )
	{
		memory_free(
		 current_working_directory );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) */

/* Tests the libcpath_path_get_full_path function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_full_path(
     void )
{
#if defined( WINAPI ) || defined( __MINGW32__ )
	char *absolute_paths[] = {
		"\\home\\user\\test.txt",
		"c:\\home\\user\\test.txt",
		"c:\\home\\user\\\\test.txt",
		"c:\\home\\username\\..\\user\\test.txt",
		"c:\\..\\home\\user\\test.txt",
		"c:\\..\\home\\username\\..\\user\\test.txt",
	};
	char *relative_paths[] = {
		".\\user\\test.txt",
		"user\\test.txt",
		"username\\..\\user\\test.txt",
	};
#if defined( WINAPI )
	char *special_paths[] = {
		"\\\\.\\PhysicalDrive0",
		"\\\\?\\Volume{4c1b02c4-d990-11dc-99ae-806e6f6e6963}",
		"\\\\?\\C:\\home\\user\\test.txt"
	};
	char *unc_paths[] = {
		"\\\\172.0.0.1\\C$\\test.txt",
		"\\\\?\\UNC\\172.0.0.1\\C$\\test.txt",
	};
#endif /* defined( WINAPI ) */
#else
	char *absolute_paths[] = {
		"/home/user/test.txt",
		"/home/user//test.txt",
		"/../home/user/test.txt",
		"/../home/username/../user/test.txt",
	};
	char *relative_paths[] = {
		"./user/test.txt",
		"user/test.txt",
		"username/../user/test.txt",
	};
#endif /* defined( WINAPI ) || defined( __MINGW32__ ) */

	char long_parent_path[ 12288 ]          = "";
	libcerror_error_t *error                = NULL;
	char *current_working_directory         = NULL;
	char *expected_path                     = NULL;
	char *full_path                         = NULL;
	char *path                              = NULL;
	size_t current_working_directory_length = 0;
	size_t current_working_directory_size   = 0;
	size_t expected_full_path_length        = 0;
	size_t expected_path_length             = 0;
	size_t full_path_length                 = 0;
	size_t full_path_size                   = 0;
	size_t last_path_segment_index          = 0;
	size_t path_length                      = 0;
	int long_parent_path_index              = 0;
	int path_index                          = 0;
	int result                              = 0;
	int string_index                        = 0;

#if defined( WINAPI ) || defined( __MINGW32__ )
	int number_of_absolute_paths            = 6;
#else
	int number_of_absolute_paths            = 4;
#endif

	/* Initialize test
	 */
	result = libcpath_path_get_current_working_directory(
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "current_working_directory",
	 current_working_directory );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	current_working_directory_length = narrow_string_length(
	                                    current_working_directory );

	/* Test regular cases
	 */
#if defined( WINAPI )
	expected_path = "\\\\?\\C:\\home\\user\\test.txt";
#elif defined( __MINGW32__ )
	expected_path = "C:\\home\\user\\test.txt";
#else
	expected_path = "/home/user/test.txt";
#endif
	expected_path_length = narrow_string_length(
	                        expected_path );

	for( path_index = 0;
	     path_index < number_of_absolute_paths;
	     path_index++ )
	{
		path = absolute_paths[ path_index ];

		path_length = narrow_string_length(
		               path );

		result = libcpath_path_get_full_path(
		          path,
		          path_length,
		          &full_path,
		          &full_path_size,
		          &error );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_size",
		 full_path_size,
		 expected_path_length + 1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Skip the drive letter in the comparison, given it is determined runtime
		 */
#if defined( WINAPI )
		if( ( full_path[ 0 ] != '\\' )
		 || ( full_path[ 1 ] != '\\' )
		 || ( full_path[ 2 ] != '?' )
		 || ( full_path[ 3 ] != '\\' ) )
		{
			result = 1;
		}
		else
		{
			result = narrow_string_compare_no_case(
			          &( full_path[ 5 ] ),
			          &( expected_path[ 5 ] ),
			          expected_path_length - 5 );
		}
#elif defined( __MINGW32__ )
		result = narrow_string_compare_no_case(
		          &( full_path[ 2 ] ),
		          &( expected_path[ 2 ] ),
		          expected_path_length - 2 );
#else
		result = narrow_string_compare(
		          full_path,
		          expected_path,
		          expected_path_length );
#endif /* defined( WINAPI ) */

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		full_path_length = narrow_string_length(
		                    full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_size",
		 full_path_size,
		 full_path_length + 1 );

		memory_free(
		 full_path );

		full_path = NULL;
	}
#if defined( WINAPI ) || defined( __MINGW32__ )
	expected_path = "\\user\\test.txt";
#else
	expected_path = "/user/test.txt";
#endif
	expected_path_length = narrow_string_length(
	                        expected_path );

	expected_full_path_length = current_working_directory_length + expected_path_length;

#if defined( WINAPI )
	expected_full_path_length += 4;
#endif

	for( path_index = 0;
	     path_index < 3;
	     path_index++ )
	{
		path = relative_paths[ path_index ];

		path_length = narrow_string_length(
		               path );

		result = libcpath_path_get_full_path(
		          path,
		          path_length,
		          &full_path,
		          &full_path_size,
		          &error );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_size",
		 full_path_size,
		 expected_full_path_length + 1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

#if defined( WINAPI )
		/* A full path on Windows is prefixed with \\?\ while
		 * the current working directory is not.
		 */
		result = narrow_string_compare_no_case(
		          full_path,
		          "\\\\?\\",
		          4 );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		string_index = 4;
#else
		string_index = 0;
#endif
#if defined( WINAPI ) || defined( __MINGW32__ )
		result = narrow_string_compare_no_case(
		          &( full_path[ string_index ] ),
		          current_working_directory,
		          current_working_directory_length );
#else
		result = narrow_string_compare(
		          &( full_path[ string_index ] ),
		          current_working_directory,
		          current_working_directory_length );
#endif

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

#if defined( WINAPI ) || defined( __MINGW32__ )
		result = narrow_string_compare_no_case(
		          &( full_path[ string_index + current_working_directory_length ] ),
		          expected_path,
		          expected_path_length );
#else
		result = narrow_string_compare(
		          &( full_path[ string_index + current_working_directory_length ] ),
		          expected_path,
		          expected_path_length );
#endif

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		full_path_length = narrow_string_length(
		                    full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_length",
		 full_path_length,
		 expected_full_path_length );

		memory_free(
		 full_path );

		full_path = NULL;
	}
#if defined( WINAPI )
	for( path_index = 0;
	     path_index < 3;
	     path_index++ )
	{
		path = special_paths[ path_index ];

		path_length = narrow_string_length(
		               path );

		result = libcpath_path_get_full_path(
		          path,
		          path_length,
		          &full_path,
		          &full_path_size,
		          &error );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_size",
		 full_path_size,
		 path_length + 1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = narrow_string_compare_no_case(
		          full_path,
		          path,
		          path_length );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		full_path_length = narrow_string_length(
		                    full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_length",
		 full_path_length,
		 path_length );

		memory_free(
		 full_path );

		full_path = NULL;
	}
	expected_path = "\\\\?\\UNC\\172.0.0.1\\C$\\test.txt";

	expected_path_length = narrow_string_length(
	                        expected_path );

	for( path_index = 0;
	     path_index < 2;
	     path_index++ )
	{
		path = unc_paths[ path_index ];

		path_length = narrow_string_length(
		               path );

		result = libcpath_path_get_full_path(
		          path,
		          path_length,
		          &full_path,
		          &full_path_size,
		          &error );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_size",
		 full_path_size,
		 expected_path_length + 1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = narrow_string_compare_no_case(
		          full_path,
		          expected_path,
		          expected_path_length );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		full_path_length = narrow_string_length(
		                    full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_length",
		 full_path_length,
		 expected_path_length );

		memory_free(
		 full_path );

		full_path = NULL;
	}
#endif /* defined( WINAPI ) */

	/* Test a relative path with a parent segment which removes
	 * the last path segment of the current working directory
	 */
#if defined( WINAPI ) || defined( __MINGW32__ )
	expected_path = "\\user\\test.txt";
#else
	expected_path = "/user/test.txt";
#endif
	expected_path_length = narrow_string_length(
	                        expected_path );

	for( last_path_segment_index = current_working_directory_length;
	     ( last_path_segment_index > 0 )
	 && ( current_working_directory[ last_path_segment_index - 1 ] != LIBCPATH_SEPARATOR );
	     last_path_segment_index-- )
	{
		/* Find the last directory separator in the current working directory
		 */
	}

#if defined( WINAPI ) || defined( __MINGW32__ )
	if( ( last_path_segment_index >= 3 )
	 && ( last_path_segment_index < current_working_directory_length ) )
#else
	if( ( last_path_segment_index >= 1 )
	 && ( last_path_segment_index < current_working_directory_length ) )
#endif
	{
#if defined( WINAPI ) || defined( __MINGW32__ )
		path = "..\\user\\test.txt";
#else
		path = "../user/test.txt";
#endif
		path_length = narrow_string_length(
		               path );

		result = libcpath_path_get_full_path(
		          path,
		          path_length,
		          &full_path,
		          &full_path_size,
		          &error );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "full_path",
		 full_path );

#if defined( WINAPI )
		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_size",
		 full_path_size,
		 (size_t) ( 4 + last_path_segment_index + expected_path_length ) );
#else
		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_size",
		 full_path_size,
		 (size_t) ( last_path_segment_index + expected_path_length ) );
#endif

		CPATH_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

#if defined( WINAPI )
		result = narrow_string_compare_no_case(
		          full_path,
		          "\\\\?\\",
		          4 );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		string_index = 4;
#else
		string_index = 0;
#endif
#if defined( WINAPI ) || defined( __MINGW32__ )
		result = narrow_string_compare_no_case(
		          &( full_path[ string_index ] ),
		          current_working_directory,
		          (size_t) ( last_path_segment_index - 1 ) );
#else
		result = narrow_string_compare(
		          &( full_path[ string_index ] ),
		          current_working_directory,
		          (size_t) ( last_path_segment_index - 1 ) );
#endif

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

#if defined( WINAPI ) || defined( __MINGW32__ )
		result = narrow_string_compare_no_case(
		          &( full_path[ string_index + last_path_segment_index - 1 ] ),
		          expected_path,
		          expected_path_length );
#else
		result = narrow_string_compare(
		          &( full_path[ string_index + last_path_segment_index - 1 ] ),
		          expected_path,
		          expected_path_length );
#endif

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 full_path );

		full_path = NULL;
	}

	/* Test error cases
	 */
	result = libcpath_path_get_full_path(
	          NULL,
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_full_path(
	          "test.txt",
	          0,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_full_path(
	          "test.txt",
	          (size_t) -1,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_full_path(
	          "test.txt",
	          8,
	          NULL,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	full_path = (char *) 0x12345678UL;

	result = libcpath_path_get_full_path(
	          "test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	full_path = NULL;

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_full_path(
	          "test.txt",
	          8,
	          &full_path,
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libcpath_path_get_full_path with root, parent-to-root, multi-parent, and 2-char segments
	 */
#if defined( WINAPI )
	result = libcpath_path_get_full_path(
	          "C:\\",
	          3,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 7 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare_no_case(
	          full_path,
	          "\\\\?\\C:",
	          7 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path(
	          "C:\\dir\\..",
	          9,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 7 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare_no_case(
	          full_path,
	          "\\\\?\\C:",
	          7 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path(
	          "C:\\a\\b\\c\\..\\..\\d",
	          16,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 11 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare_no_case(
	          full_path,
	          "\\\\?\\C:\\a\\d",
	          11 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path(
	          "C:\\a\\b\\..\\c\\..\\..\\d",
	          19,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 9 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare_no_case(
	          full_path,
	          "\\\\?\\C:\\d",
	          9 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path(
	          "C:\\ab\\.a\\test.txt",
	          17,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 22 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare_no_case(
	          full_path,
	          "\\\\?\\C:\\ab\\.a\\test.txt",
	          22 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

#elif defined( __MINGW32__ )
	result = libcpath_path_get_full_path(
	          "a",
	          1,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_full_path(
	          "C:\\",
	          3,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 4 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare_no_case(
	          full_path,
	          "C:\\",
	          4 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path(
	          "C:\\dir\\..",
	          9,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 4 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare_no_case(
	          full_path,
	          "C:\\",
	          4 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path(
	          "C:\\a\\b\\c\\..\\..\\d",
	          16,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 7 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare_no_case(
	          full_path,
	          "C:\\a\\d",
	          7 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path(
	          "C:\\a\\b\\..\\c\\..\\..\\d",
	          19,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 5 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare_no_case(
	          full_path,
	          "C:\\d",
	          5 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path(
	          "C:\\ab\\.a\\test.txt",
	          17,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 18 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare_no_case(
	          full_path,
	          "C:\\ab\\.a\\test.txt",
	          18 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

#else
	result = libcpath_path_get_full_path(
	          "/",
	          1,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 2 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          full_path,
	          "/",
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path(
	          "/dir/..",
	          7,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 2 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          full_path,
	          "/",
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path(
	          "/a/b/c/../../d",
	          14,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 5 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          full_path,
	          "/a/d",
	          5 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path(
	          "/ab/.a/test.txt",
	          15,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 16 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          full_path,
	          "/ab/.a/test.txt",
	          16 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path(
	          "",
	          1,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 full_path );

	full_path = NULL;

#if defined( HAVE_CPATH_TEST_FUNCTION_HOOK )
	cpath_test_getcwd_override = "/";

	result = libcpath_path_get_full_path(
	          "test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_getcwd_override != NULL )
	{
		cpath_test_getcwd_override = NULL;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_size",
		 full_path_size,
		 (size_t) 10 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = narrow_string_compare(
		          full_path,
		          "/test.txt",
		          10 );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 full_path );

		full_path = NULL;
	}
	cpath_test_getcwd_override = "";

	result = libcpath_path_get_full_path(
	          "test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_getcwd_override != NULL )
	{
		cpath_test_getcwd_override = NULL;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_FUNCTION_HOOK ) */
#endif /* defined( WINAPI ) */

	/* Test a path with a sequence of parent segments that
	 * cannot be fully resolved within the current working directory
	 */
#if defined( WINAPI ) || defined( __MINGW32__ )
	result = libcpath_path_get_full_path(
	          "a\\..\\..",
	          7,
	          &full_path,
	          &full_path_size,
	          &error );
#else
	result = libcpath_path_get_full_path(
	          "a/../..",
	          7,
	          &full_path,
	          &full_path_size,
	          &error );
#endif

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test a path with more parent segments than could possibly
	 * exist in the current working directory, which is bounded by
	 * the maximum path length of PATH_MAX
	 */
	for( path_index = 0;
	     path_index < 4096;
	     path_index++ )
	{
		long_parent_path[ long_parent_path_index++ ] = '.';
		long_parent_path[ long_parent_path_index++ ] = '.';

		if( ( path_index + 1 ) < 4096 )
		{
			long_parent_path[ long_parent_path_index++ ] = LIBCPATH_SEPARATOR;
		}
	}
	long_parent_path[ long_parent_path_index ] = 0;

	path = long_parent_path;

	path_length = (size_t) long_parent_path_index;

	result = libcpath_path_get_full_path(
	          path,
	          path_length,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CPATH_TEST_FUNCTION_HOOK )

	/* Test libcpath_path_get_full_path with getcwd failing
	 */
	cpath_test_getcwd_attempts_before_fail = 0;

	result = libcpath_path_get_full_path(
	          "test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_getcwd_attempts_before_fail != -1 )
	{
		cpath_test_getcwd_attempts_before_fail = -1;
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_FUNCTION_HOOK ) */

#if defined( HAVE_CPATH_TEST_MEMORY )

	/* Test libcpath_path_get_full_path with the path split failing
	 */
	cpath_test_malloc_attempts_before_fail = 5;

	result = libcpath_path_get_full_path(
	          "test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_full_path with the full path allocation failing
	 */
	cpath_test_malloc_attempts_before_fail = 9;

	result = libcpath_path_get_full_path(
	          "test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_full_path with clearing the full path failing
	 */
	cpath_test_memset_attempts_before_fail = 7;

	result = libcpath_path_get_full_path(
	          "test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_memset_attempts_before_fail != -1 )
	{
		cpath_test_memset_attempts_before_fail = -1;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_full_path with the current working directory segment copy failing
	 */
	cpath_test_memcpy_attempts_before_fail = 2;

	result = libcpath_path_get_full_path(
	          "test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_memcpy_attempts_before_fail != -1 )
	{
		cpath_test_memcpy_attempts_before_fail = -1;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_full_path with the last path segment copy failing
	 * The position of the first path segment copy depends on the depth of
	 * the current working directory, therefore the number of memcpy calls
	 * made by a successful call is determined first and the last memcpy
	 * call, i.e. the copy of the last path segment, is made to fail.
	 */
	cpath_test_memcpy_attempts_before_fail = 1024;

	result = libcpath_path_get_full_path(
	          "test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_memcpy_attempts_before_fail != -1 )
	{
		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}

		/* The counter was decreased for every successful memcpy call
		 * i.e. the next (last) memcpy call will fail
		 */
		cpath_test_memcpy_attempts_before_fail = 1023 - cpath_test_memcpy_attempts_before_fail;

		result = libcpath_path_get_full_path(
		          "test.txt",
		          8,
		          &full_path,
		          &full_path_size,
		          &error );

		if( cpath_test_memcpy_attempts_before_fail != -1 )
		{
			cpath_test_memcpy_attempts_before_fail = -1;

			if( full_path != NULL )
			{
				memory_free(
				 full_path );

				full_path = NULL;
			}
		}
		else
		{
			CPATH_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			CPATH_TEST_ASSERT_IS_NULL(
			 "full_path",
			 full_path );

			CPATH_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_full_path with the second malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 1;

	result = libcpath_path_get_full_path(
	          "test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_full_path with the third malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 2;

	result = libcpath_path_get_full_path(
	          "test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_full_path with the fourth malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 3;

	result = libcpath_path_get_full_path(
	          "test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_full_path with memset failing
	 */
	cpath_test_memset_attempts_before_fail = 0;

	result = libcpath_path_get_full_path(
	          "test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_memset_attempts_before_fail != -1 )
	{
		cpath_test_memset_attempts_before_fail = -1;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_MEMORY ) */

	/* Clean up
	 */
	memory_free(
	 current_working_directory );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( full_path != NULL )
	{
		memory_free(
		 full_path );
	}
	if( current_working_directory != NULL )
	{
		memory_free(
		 current_working_directory );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT )

/* Tests the libcpath_path_get_sanitized_character_size function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_sanitized_character_size(
     void )
{
	char special_characters[ 13 ]   = { '!', '$', '%', '&', '*', '+', ':', ';', '<', '>', '?', '|', 0x7f };

	libcerror_error_t *error        = NULL;
	size_t sanitized_character_size = 0;
	int character_index             = 0;
	int result                      = 0;

	/* Test regular cases
	 */
	result = libcpath_path_get_sanitized_character_size(
	          (char) 0,
	          &sanitized_character_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_character_size",
	 sanitized_character_size,
	 (size_t) 4 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_sanitized_character_size(
	          LIBCPATH_ESCAPE_CHARACTER,
	          &sanitized_character_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_character_size",
	 sanitized_character_size,
	 (size_t) 2 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( WINAPI )
	result = libcpath_path_get_sanitized_character_size(
	          '/',
	          &sanitized_character_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_character_size",
	 sanitized_character_size,
	 (size_t) 4 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( WINAPI ) */

	for( character_index = 0;
	     character_index < 13;
	     character_index++ )
	{
		result = libcpath_path_get_sanitized_character_size(
		          special_characters[ character_index ],
		          &sanitized_character_size,
		          &error );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "sanitized_character_size",
		 sanitized_character_size,
		 (size_t) 4 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}

	result = libcpath_path_get_sanitized_character_size(
	          'A',
	          &sanitized_character_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_character_size",
	 sanitized_character_size,
	 (size_t) 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcpath_path_get_sanitized_character_size(
	          'A',
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libcpath_path_get_sanitized_character function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_sanitized_character(
     void )
{
	char sanitized_path[ 32 ];

	libcerror_error_t *error      = NULL;
	char *expected_sanitized_path = NULL;
	size_t sanitized_path_index   = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	sanitized_path_index = 0;

	result = libcpath_path_get_sanitized_character(
	          (char) 0,
	          4,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 4 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( WINAPI ) || defined( __MINGW32__ )
	expected_sanitized_path = "^x00";
#else
	expected_sanitized_path = "\\x00";
#endif

	result = narrow_string_compare(
	          sanitized_path,
	          expected_sanitized_path,
	          4 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	sanitized_path_index = 0;

	result = libcpath_path_get_sanitized_character(
	          ':',
	          4,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 4 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( WINAPI ) || defined( __MINGW32__ )
	expected_sanitized_path = "^x3a";
#else
	expected_sanitized_path = "\\x3a";
#endif

	result = narrow_string_compare(
	          sanitized_path,
	          expected_sanitized_path,
	          4 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	sanitized_path_index = 0;

	result = libcpath_path_get_sanitized_character(
	          (char) 0xaa,
	          4,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 4 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( WINAPI ) || defined( __MINGW32__ )
	expected_sanitized_path = "^xaa";
#else
	expected_sanitized_path = "\\xaa";
#endif

	result = narrow_string_compare(
	          sanitized_path,
	          expected_sanitized_path,
	          4 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	sanitized_path_index = 0;

	result = libcpath_path_get_sanitized_character(
	          LIBCPATH_ESCAPE_CHARACTER,
	          2,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 2 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( WINAPI ) || defined( __MINGW32__ )
	expected_sanitized_path = "^^";
#else
	expected_sanitized_path = "\\\\";
#endif

	result = narrow_string_compare(
	          sanitized_path,
	          expected_sanitized_path,
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	sanitized_path_index = 0;

	result = libcpath_path_get_sanitized_character(
	          'A',
	          1,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          sanitized_path,
	          "A",
	          1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	sanitized_path_index = 0;

	result = libcpath_path_get_sanitized_character(
	          (char) 0xb1,
	          4,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 4 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( WINAPI ) || defined( __MINGW32__ )
	expected_sanitized_path = "^xb1";
#else
	expected_sanitized_path = "\\xb1";
#endif

	result = narrow_string_compare(
	          sanitized_path,
	          expected_sanitized_path,
	          4 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	sanitized_path_index = 0;

	result = libcpath_path_get_sanitized_character(
	          'A',
	          8,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 0 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_character(
	          'A',
	          1,
	          NULL,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 0 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_character(
	          'A',
	          1,
	          sanitized_path,
	          (size_t) SSIZE_MAX + 1,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 0 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_character(
	          'A',
	          1,
	          sanitized_path,
	          32,
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 0 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	sanitized_path_index = 0;

	result = libcpath_path_get_sanitized_character(
	          (char) 0,
	          4,
	          sanitized_path,
	          2,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 0 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	sanitized_path_index = 32;

	result = libcpath_path_get_sanitized_character(
	          'A',
	          1,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 32 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	sanitized_path_index = 33;

	result = libcpath_path_get_sanitized_character(
	          'A',
	          1,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 33 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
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

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) */

/* Tests the libcpath_path_get_sanitized_filename function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_sanitized_filename(
     void )
{
	libcerror_error_t *error       = NULL;
	char *expected_filename        = NULL;
	char *sanitized_filename       = NULL;
	char *test_filename            = NULL;
	size_t expected_filename_size  = 0;
	size_t sanitized_filename_size = 0;
	size_t test_filename_length    = 0;
	int result                     = 0;

	/* Test regular cases
	 */
	/* Test libcpath_path_get_sanitized_filename without replacement characters
	 */
	test_filename          = "test.txt";
	test_filename_length   = 8;
	expected_filename      = "test.txt";
	expected_filename_size = 9;

	result = libcpath_path_get_sanitized_filename(
	          test_filename,
	          test_filename_length,
	          &sanitized_filename,
	          &sanitized_filename_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "sanitized_filename",
	 sanitized_filename );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_filename_size",
	 sanitized_filename_size,
	 expected_filename_size );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          sanitized_filename,
	          expected_filename,
	          expected_filename_size );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 sanitized_filename );

	sanitized_filename      = NULL;
	sanitized_filename_size = 0;

	/* Test libcpath_path_get_sanitized_filename with replacement characters
	 */
#if defined( WINAPI ) || defined( __MINGW32__ )
	test_filename          = "t\x00sT!.t^|";
	test_filename_length   = 9;
	expected_filename      = "t^x00sT^x21.t^^^x7c";
	expected_filename_size = 20;
#else
	test_filename          = "t\x00sT!.t\\|";
	test_filename_length   = 9;
	expected_filename      = "t\\x00sT\\x21.t\\\\\\x7c";
	expected_filename_size = 20;
#endif

	result = libcpath_path_get_sanitized_filename(
	          test_filename,
	          test_filename_length,
	          &sanitized_filename,
	          &sanitized_filename_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "sanitized_filename",
	 sanitized_filename );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_filename_size",
	 sanitized_filename_size,
	 expected_filename_size );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          sanitized_filename,
	          expected_filename,
	          expected_filename_size );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 sanitized_filename );

	sanitized_filename      = NULL;
	sanitized_filename_size = 0;

	/* Test libcpath_path_get_sanitized_filename with directory separators
	 */
#if defined( WINAPI ) || defined( __MINGW32__ )
	test_filename          = "a\\b.txt";
	test_filename_length   = 7;
	expected_filename      = "a^x5cb.txt";
	expected_filename_size = 11;
#else
	test_filename          = "a/b.txt";
	test_filename_length   = 7;
	expected_filename      = "a\\x2fb.txt";
	expected_filename_size = 11;
#endif

	result = libcpath_path_get_sanitized_filename(
	          test_filename,
	          test_filename_length,
	          &sanitized_filename,
	          &sanitized_filename_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "sanitized_filename",
	 sanitized_filename );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_filename_size",
	 sanitized_filename_size,
	 expected_filename_size );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          sanitized_filename,
	          expected_filename,
	          expected_filename_size );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 sanitized_filename );

	sanitized_filename      = NULL;
	sanitized_filename_size = 0;

	/* Test error cases
	 */
	test_filename        = "test.txt";
	test_filename_length = 8;

	result = libcpath_path_get_sanitized_filename(
	          NULL,
	          test_filename_length,
	          &sanitized_filename,
	          &sanitized_filename_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_filename(
	          test_filename,
	          0,
	          &sanitized_filename,
	          &sanitized_filename_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_filename(
	          test_filename,
	          (size_t) -1,
	          &sanitized_filename,
	          &sanitized_filename_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_filename(
	          test_filename,
	          test_filename_length,
	          NULL,
	          &sanitized_filename_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	sanitized_filename = (char *) 0x12345678UL;

	result = libcpath_path_get_sanitized_filename(
	          test_filename,
	          test_filename_length,
	          &sanitized_filename,
	          &sanitized_filename_size,
	          &error );

	sanitized_filename = NULL;

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_filename(
	          test_filename,
	          test_filename_length,
	          &sanitized_filename,
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CPATH_TEST_MEMORY )

	/* Test libcpath_path_get_sanitized_filename with malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 0;

	result = libcpath_path_get_sanitized_filename(
	          test_filename,
	          test_filename_length,
	          &sanitized_filename,
	          &sanitized_filename_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( sanitized_filename != NULL )
		{
			memory_free(
			 sanitized_filename );

			sanitized_filename = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "sanitized_filename",
		 sanitized_filename );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "sanitized_filename_size",
		 sanitized_filename_size,
		 (size_t) 0 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( sanitized_filename != NULL )
	{
		memory_free(
		 sanitized_filename );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libcpath_path_get_sanitized_path function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_sanitized_path(
     void )
{
	libcerror_error_t *error   = NULL;
	char *expected_path        = NULL;
#if defined( WINAPI )
	char *long_path            = NULL;
#endif
	char *sanitized_path       = NULL;
	char *test_path            = NULL;
	size_t expected_path_size  = 0;
	size_t sanitized_path_size = 0;
	size_t test_path_length    = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	/* Test libcpath_path_get_sanitized_path without replacement characters
	 */
#if defined( WINAPI ) || defined( __MINGW32__ )
	test_path          = "test\\test.txt";
	test_path_length   = 13;
	expected_path      = "test\\test.txt";
	expected_path_size = 14;
#else
	test_path          = "test/test.txt";
	test_path_length   = 13;
	expected_path      = "test/test.txt";
	expected_path_size = 14;
#endif

	result = libcpath_path_get_sanitized_path(
	          test_path,
	          test_path_length,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "sanitized_path",
	 sanitized_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_size",
	 sanitized_path_size,
	 expected_path_size );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          sanitized_path,
	          expected_path,
	          expected_path_size );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 sanitized_path );

	sanitized_path      = NULL;
	sanitized_path_size = 0;

	/* Test libcpath_path_get_sanitized_path with replacement characters
	 */
#if defined( WINAPI ) || defined( __MINGW32__ )
	test_path          = "test\\t\x00sT!.t^|";
	test_path_length   = 14;
	expected_path      = "test\\t^x00sT^x21.t^^^x7c";
	expected_path_size = 25;
#else
	test_path          = "test/t\x00sT!.t\\|";
	test_path_length   = 14;
	expected_path      = "test/t\\x00sT\\x21.t\\\\\\x7c";
	expected_path_size = 25;
#endif

	result = libcpath_path_get_sanitized_path(
	          test_path,
	          test_path_length,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "sanitized_path",
	 sanitized_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_size",
	 sanitized_path_size,
	 expected_path_size );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          sanitized_path,
	          expected_path,
	          expected_path_size );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 sanitized_path );

	sanitized_path      = NULL;
	sanitized_path_size = 0;

#if defined( WINAPI )
	/* Test libcpath_path_get_sanitized_path with forward slash on Windows
	 */
	test_path          = "test\\a/b.txt";
	test_path_length   = 12;
	expected_path      = "test\\a^x2fb.txt";
	expected_path_size = 16;

	result = libcpath_path_get_sanitized_path(
	          test_path,
	          test_path_length,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "sanitized_path",
	 sanitized_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_size",
	 sanitized_path_size,
	 expected_path_size );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          sanitized_path,
	          expected_path,
	          expected_path_size );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 sanitized_path );

	sanitized_path      = NULL;
	sanitized_path_size = 0;
#endif /* defined( WINAPI ) */

	/* Test error cases
	 */
#if defined( WINAPI ) || defined( __MINGW32__ )
	test_path        = "test\\test.txt";
	test_path_length = 13;
#else
	test_path        = "test/test.txt";
	test_path_length = 13;
#endif

	result = libcpath_path_get_sanitized_path(
	          NULL,
	          test_path_length,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_path(
	          test_path,
	          0,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_path(
	          test_path,
	          (size_t) -1,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_path(
	          test_path,
	          test_path_length,
	          NULL,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	sanitized_path = (char *) 0x12345678UL;

	result = libcpath_path_get_sanitized_path(
	          test_path,
	          test_path_length,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	sanitized_path = NULL;

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_path(
	          test_path,
	          test_path_length,
	          &sanitized_path,
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( WINAPI )
	/* Test libcpath_path_get_sanitized_path with path exceeding maximum Windows length
	 */
	long_path = narrow_string_allocate(
	             32770 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "long_path",
	 long_path );

	memory_set(
	 long_path,
	 'a',
	 32769 );

	long_path[ 32769 ] = 0;

	result = libcpath_path_get_sanitized_path(
	          long_path,
	          32767,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "sanitized_path",
	 sanitized_path );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_path(
	          long_path,
	          32768,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "sanitized_path",
	 sanitized_path );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	long_path[ 32768 ] = '\\';

	result = libcpath_path_get_sanitized_path(
	          long_path,
	          32769,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "sanitized_path",
	 sanitized_path );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	memory_free(
	 long_path );

	long_path = NULL;
#endif /* defined( WINAPI ) */

#if defined( HAVE_CPATH_TEST_MEMORY )

	/* Test libcpath_path_get_sanitized_path with malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 0;

	result = libcpath_path_get_sanitized_path(
	          test_path,
	          test_path_length,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( sanitized_path != NULL )
		{
			memory_free(
			 sanitized_path );

			sanitized_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "sanitized_path",
		 sanitized_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "sanitized_path_size",
		 sanitized_path_size,
		 (size_t) 0 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_MEMORY ) */

	return( 1 );

on_error:
#if defined( WINAPI )
	if( long_path != NULL )
	{
		memory_free(
		 long_path );
	}
#endif
	if( sanitized_path != NULL )
	{
		memory_free(
		 sanitized_path );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libcpath_path_join function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_join(
     void )
{
	libcerror_error_t *error  = NULL;
	const char *expected_path = NULL;
	const char *test_path1    = NULL;
	const char *test_path2    = NULL;
	const char *test_path3    = NULL;
	const char *test_path4    = NULL;
	char *path                = NULL;
	size_t path_size          = 0;
	int result                = 0;

	/* Test regular cases
	 */
#if defined( WINAPI ) || defined( __MINGW32__ )
	test_path1    = "\\first\\second";
	test_path2    = "third\\fourth";
	test_path3    = "\\first\\second\\";
	test_path4    = "\\third\\fourth";
	expected_path = "\\first\\second\\third\\fourth";
#else
	test_path1    = "/first/second";
	test_path2    = "third/fourth";
	test_path3    = "/first/second/";
	test_path4    = "/third/fourth";
	expected_path = "/first/second/third/fourth";
#endif

	result = libcpath_path_join(
	          &path,
	          &path_size,
	          test_path1,
	          13,
	          test_path2,
	          12,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          path,
	          expected_path,
	          26 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 27 );

	result = libcpath_path_join(
	          &path,
	          &path_size,
	          test_path3,
	          14,
	          test_path2,
	          12,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          path,
	          expected_path,
	          26 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 27 );

	result = libcpath_path_join(
	          &path,
	          &path_size,
	          test_path1,
	          13,
	          test_path4,
	          13,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          path,
	          expected_path,
	          26 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 27 );

#if defined( WINAPI ) || defined( __MINGW32__ )
	result = libcpath_path_join(
	          &path,
	          &path_size,
	          "\\",
	          1,
	          "\\",
	          1,
	          &error );
#else
	result = libcpath_path_join(
	          &path,
	          &path_size,
	          "/",
	          1,
	          "/",
	          1,
	          &error );
#endif

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 2 );

	memory_free(
	 path );

	path = NULL;

	/* Test error cases
	 */
	result = libcpath_path_join(
	          NULL,
	          &path_size,
	          test_path1,
	          13,
	          test_path2,
	          12,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	path = (char *) 0x12345678UL;

	result = libcpath_path_join(
	          &path,
	          &path_size,
	          test_path1,
	          13,
	          test_path2,
	          12,
	          &error );

	path = NULL;

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_join(
	          &path,
	          NULL,
	          test_path1,
	          13,
	          test_path2,
	          12,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_join(
	          &path,
	          &path_size,
	          NULL,
	          13,
	          test_path2,
	          12,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_join(
	          &path,
	          &path_size,
	          test_path1,
	          (size_t) SSIZE_MAX + 1,
	          test_path2,
	          12,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_join(
	          &path,
	          &path_size,
	          test_path1,
	          13,
	          NULL,
	          12,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_join(
	          &path,
	          &path_size,
	          test_path1,
	          13,
	          test_path2,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CPATH_TEST_MEMORY )

	/* Test libcpath_path_join with malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 0;

	result = libcpath_path_join(
	          &path,
	          &path_size,
	          test_path1,
	          13,
	          test_path2,
	          12,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( path != NULL )
		{
			memory_free(
			 path );

			path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "path",
		 path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "path_size",
		 path_size,
		 (size_t) 0 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_join with memcpy failing
	 */
	cpath_test_memcpy_attempts_before_fail = 0;

	result = libcpath_path_join(
	          &path,
	          &path_size,
	          test_path1,
	          13,
	          test_path2,
	          12,
	          &error );

	if( cpath_test_memcpy_attempts_before_fail != -1 )
	{
		cpath_test_memcpy_attempts_before_fail = -1;

		if( path != NULL )
		{
			memory_free(
			 path );

			path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "path",
		 path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "path_size",
		 path_size,
		 (size_t) 0 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_join with the second memcpy failing
	 */
	cpath_test_memcpy_attempts_before_fail = 1;

	result = libcpath_path_join(
	          &path,
	          &path_size,
	          test_path1,
	          13,
	          test_path2,
	          12,
	          &error );

	if( cpath_test_memcpy_attempts_before_fail != -1 )
	{
		cpath_test_memcpy_attempts_before_fail = -1;

		if( path != NULL )
		{
			memory_free(
			 path );

			path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "path",
		 path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "path_size",
		 path_size,
		 (size_t) 0 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( path != NULL )
	{
		memory_free(
		 path );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 )

/* Tests the libcpath_CreateDirectoryA function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_CreateDirectoryA(
     void )
{
	BOOL result = FALSE;

	/* Test regular cases
	 */
	result = libcpath_CreateDirectoryA(
	          "cpath_test_dir",
	          NULL );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 TRUE );

	RemoveDirectoryA(
	 "cpath_test_dir" );

	/* Test error cases
	 */
	result = libcpath_CreateDirectoryA(
	          NULL,
	          NULL );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 FALSE );

	result = libcpath_CreateDirectoryA(
	          ".",
	          NULL );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 FALSE );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 ) */

/* Tests the libcpath_path_make_directory function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_make_directory(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
#if defined( WINAPI ) || defined( HAVE_MKDIR )

	result = libcpath_path_make_directory(
	          "cpath_test_dir",
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !( defined( WINAPI ) && defined( __CYGWIN__ ) )

	result = libcpath_path_change_directory(
	          "cpath_test_dir",
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_change_directory(
	          "..",
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !( defined( WINAPI ) && defined( __CYGWIN__ ) ) */

#if defined( WINAPI )
	RemoveDirectoryA(
	 "cpath_test_dir" );
#else
	rmdir(
	 "cpath_test_dir" );
#endif

#endif /* defined( WINAPI ) || defined( HAVE_MKDIR ) */

	/* Test error cases
	 */
	result = libcpath_path_make_directory(
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( WINAPI ) || defined( __MINGW32__ )
	result = libcpath_path_make_directory(
	          "cpath_test_dir\\cpath_test_dir2",
	          &error );
#else
	result = libcpath_path_make_directory(
	          "cpath_test_dir/cpath_test_dir2",
	          &error );
#endif

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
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

#if defined( HAVE_WIDE_CHARACTER_TYPE )

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 )

/* Tests the libcpath_SetCurrentDirectoryW function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_SetCurrentDirectoryW(
     void )
{
	BOOL result = FALSE;

	/* Test regular cases
	 */
	result = libcpath_SetCurrentDirectoryW(
	          L"." );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 TRUE );

	/* Test error cases
	 */
	result = libcpath_SetCurrentDirectoryW(
	          NULL );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 FALSE );

	result = libcpath_SetCurrentDirectoryW(
	          L"bogus" );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 FALSE );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 ) */

/* Tests the libcpath_path_change_directory_wide function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_change_directory_wide(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
#if defined( WINAPI ) && defined( __CYGWIN__ )

	libcpath_path_change_directory_wide(
	 L".",
	 &error );

	/* Note that on Cygwin SetCurrentDirectoryW can return path too long.
	 */
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#else
	result = libcpath_path_change_directory_wide(
	          L".",
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( WINAPI ) && defined( __CYGWIN__ ) */

	/* Test error cases
	 */
	result = libcpath_path_change_directory_wide(
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases with a non-existing directory
	 */
	result = libcpath_path_change_directory_wide(
	          L"cpath_test_nonexistent_dir",
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if !defined( WINAPI )

	/* Test error cases with an invalid surrogate code point
	 */
	result = libcpath_path_change_directory_wide(
	          L"\xd800",
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CPATH_TEST_MEMORY )
	/* Test libcpath_path_change_directory_wide with malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 0;

	result = libcpath_path_change_directory_wide(
	          L"cpath_test_dir",
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_MEMORY ) */

#endif /* !defined( WINAPI ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 )

/* Tests the libcpath_GetCurrentDirectoryW function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_GetCurrentDirectoryW(
     void )
{
	wchar_t buffer[ 256 ];

	DWORD result = 0;

	/* Test regular cases
	 */
	result = libcpath_GetCurrentDirectoryW(
	          256,
	          buffer );

	CPATH_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_GetCurrentDirectoryW(
	          0,
	          NULL );

	CPATH_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 ) */

/* Tests the libcpath_path_get_current_working_directory_wide function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_current_working_directory_wide(
     void )
{
	libcerror_error_t *error              = NULL;
	wchar_t *current_working_directory    = NULL;
	size_t current_working_directory_size = 0;
	int result                            = 0;

	/* Test regular cases
	 */
	result = libcpath_path_get_current_working_directory_wide(
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "current_working_directory",
	 current_working_directory );

	memory_free(
	 current_working_directory );

	current_working_directory = NULL;

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcpath_path_get_current_working_directory_wide(
	          NULL,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	current_working_directory = (wchar_t *) 0x12345678UL;

	result = libcpath_path_get_current_working_directory_wide(
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	current_working_directory = NULL;

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_current_working_directory_wide(
	          &current_working_directory,
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( HAVE_MKDIR ) && defined( HAVE_MKDIR_MODE )

	/* Test error case with a current working directory name
	 * that contains invalid UTF-8 bytes
	 * Note the trailing byte 0x80 is an invalid UTF-8 sequence
	 * which cannot be converted to a wide character string
	 */
	if( mkdir(
	     "cpath_test_utf8_invalid_\x80",
	     0755 ) == 0 )
	{
		if( chdir(
		     "cpath_test_utf8_invalid_\x80" ) == 0 )
		{
			result = libcpath_path_get_current_working_directory_wide(
			          &current_working_directory,
			          &current_working_directory_size,
			          &error );

			if( chdir(
			     ".." ) != 0 )
			{
				goto on_error;
			}
			rmdir(
			 "cpath_test_utf8_invalid_\x80" );

			CPATH_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			CPATH_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else
		{
			rmdir(
			 "cpath_test_utf8_invalid_\x80" );
		}
	}
#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( HAVE_MKDIR ) && defined( HAVE_MKDIR_MODE ) */

#if defined( HAVE_CPATH_TEST_MEMORY )

	/* Test libcpath_path_get_current_working_directory_wide with malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 0;

	result = libcpath_path_get_current_working_directory_wide(
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( current_working_directory != NULL )
		{
			memory_free(
			 current_working_directory );

			current_working_directory = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "current_working_directory",
		 current_working_directory );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_current_working_directory_wide with memset failing
	 */
	cpath_test_memset_attempts_before_fail = 0;

	result = libcpath_path_get_current_working_directory_wide(
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	if( cpath_test_memset_attempts_before_fail != -1 )
	{
		cpath_test_memset_attempts_before_fail = -1;

		if( current_working_directory != NULL )
		{
			memory_free(
			 current_working_directory );

			current_working_directory = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "current_working_directory",
		 current_working_directory );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_current_working_directory_wide with the second malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 1;

	result = libcpath_path_get_current_working_directory_wide(
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( current_working_directory != NULL )
		{
			memory_free(
			 current_working_directory );

			current_working_directory = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "current_working_directory",
		 current_working_directory );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_MEMORY ) */

#if defined( HAVE_CPATH_TEST_FUNCTION_HOOK )

	/* Test libcpath_path_get_current_working_directory_wide with getcwd failing
	 */
	cpath_test_getcwd_attempts_before_fail = 0;

	result = libcpath_path_get_current_working_directory_wide(
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	if( cpath_test_getcwd_attempts_before_fail != -1 )
	{
		cpath_test_getcwd_attempts_before_fail = -1;
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "current_working_directory",
		 current_working_directory );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_current_working_directory_wide with invalid UTF-8 from getcwd
	 */
	cpath_test_getcwd_override = "/cpath_test_utf8_invalid_\x80";

	result = libcpath_path_get_current_working_directory_wide(
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	if( cpath_test_getcwd_override != NULL )
	{
		cpath_test_getcwd_override = NULL;

		if( current_working_directory != NULL )
		{
			memory_free(
			 current_working_directory );

			current_working_directory = NULL;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "current_working_directory",
		 current_working_directory );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_FUNCTION_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( current_working_directory != NULL )
	{
		memory_free(
		 current_working_directory );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 )

/* Tests the libcpath_GetFullPathNameW function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_GetFullPathNameW(
     void )
{
	wchar_t buffer[ 256 ];

	DWORD result = 0;

	/* Test regular cases
	 */
	result = libcpath_GetFullPathNameW(
	          L"C:",
	          256,
	          buffer,
	          NULL );

	CPATH_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_GetFullPathNameW(
	          L"C:",
	          0,
	          NULL,
	          NULL );

	CPATH_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libcpath_GetFullPathNameW(
	          L"",
	          0,
	          NULL,
	          NULL );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 ) */

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI )

/* Tests the libcpath_path_get_path_type_wide function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_path_type_wide(
     void )
{
	libcerror_error_t *error = NULL;
	uint8_t path_type        = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libcpath_path_get_path_type_wide(
	          L".",
	          1,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_RELATIVE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type_wide(
	          L"\\",
	          1,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_ABSOLUTE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type_wide(
	          L"c:",
	          2,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_RELATIVE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type_wide(
	          L"C:\\Windows",
	          10,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_ABSOLUTE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type_wide(
	          L"c:\\Windows",
	          10,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_ABSOLUTE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type_wide(
	          L"1:\\Windows",
	          10,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_RELATIVE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type_wide(
	          L"\\\\?\\UNC",
	          7,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_EXTENDED_LENGTH );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type_wide(
	          L"\\\\server\\share\\directory",
	          24,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_UNC );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type_wide(
	          L"\\\\?\\Volume{4c1b02c4-d990-11dc-99ae-806e6f6e6963}",
	          48,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_EXTENDED_LENGTH );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type_wide(
	          L"\\\\.\\PhysicalDrive0",
	          18,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_DEVICE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type_wide(
	          L"\\\\.\\C:",
	          6,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_DEVICE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type_wide(
	          L"\\\\.\\C:\\",
	          7,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_DEVICE );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type_wide(
	          L"\\\\?\\C:\\Windows",
	          14,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_EXTENDED_LENGTH );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_path_type_wide(
	          L"\\\\?\\UNC\\server\\share\\directory",
	          30,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "path_type",
	 path_type,
	 LIBCPATH_TYPE_EXTENDED_LENGTH_UNC );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcpath_path_get_path_type_wide(
	          NULL,
	          1,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_path_type_wide(
	          L".",
	          0,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_path_type_wide(
	          L".",
	          (size_t) SSIZE_MAX + 1,
	          &path_type,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_path_type_wide(
	          L".",
	          1,
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libcpath_path_get_volume_name_wide function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_volume_name_wide(
     void )
{
	libcerror_error_t *error    = NULL;
	wchar_t *volume_name        = NULL;
	size_t directory_name_index = 0;
	size_t volume_name_length   = 0;
	int result                  = 0;

	/* Test regular cases
	 */
	result = libcpath_path_get_volume_name_wide(
	          L".",
	          1,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 0 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 0 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_volume_name_wide(
	          L"\\",
	          1,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 (size_t) 0 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 (size_t) 0 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_volume_name_wide(
	          L"c:",
	          2,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 (size_t) 2 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 (size_t) 2 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          volume_name,
	          L"c:",
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name_wide(
	          L"C:\\Windows",
	          10,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 (size_t) 2 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 (size_t) 3 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          volume_name,
	          L"C:",
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name_wide(
	          L"c:\\Windows",
	          10,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 (size_t) 2 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 (size_t) 3 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          volume_name,
	          L"c:",
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name_wide(
	          L"\\\\server\\share",
	          14,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 (size_t) 12 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 (size_t) 14 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          volume_name,
	          L"server\\share",
	          12 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name_wide(
	          L"\\\\server\\share\\directory",
	          24,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 (size_t) 12 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 (size_t) 15 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          volume_name,
	          L"server\\share",
	          12 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name_wide(
	          L"\\\\?\\Volume{4c1b02c4-d990-11dc-99ae-806e6f6e6963}",
	          48,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 44 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 48 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          volume_name,
	          L"Volume{4c1b02c4-d990-11dc-99ae-806e6f6e6963}",
	          44 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name_wide(
	          L"\\\\?\\Volume{4c1b02c4-d990-11dc-99ae-806e6f6e6963}\\directory",
	          58,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 (size_t) 44 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 (size_t) 49 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          volume_name,
	          L"Volume{4c1b02c4-d990-11dc-99ae-806e6f6e6963}",
	          44 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name_wide(
	          L"\\\\.\\PhysicalDrive0",
	          18,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 14 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 18 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          volume_name,
	          L"PhysicalDrive0",
	          14 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name_wide(
	          L"\\\\.\\C:",
	          6,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 2 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 6 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          volume_name,
	          L"C:",
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name_wide(
	          L"\\\\.\\C:\\",
	          7,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 2 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 7 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          volume_name,
	          L"C:",
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name_wide(
	          L"\\\\?\\C:\\Windows",
	          14,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 2 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 7 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          volume_name,
	          L"C:",
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name_wide(
	          L"\\\\?\\UNC\\server\\share\\directory",
	          30,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 12 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 21 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          volume_name,
	          L"server\\share",
	          12 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcpath_path_get_volume_name_wide(
	          L"\\\\?\\UNC\\server\\share",
	          20,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "volume_name",
	 volume_name );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "volume_name_length",
	 volume_name_length,
	 (size_t) 12 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "directory_name_index",
	 directory_name_index,
	 (size_t) 20 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          volume_name,
	          L"server\\share",
	          12 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libcpath_path_get_volume_name_wide(
	          NULL,
	          1,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_volume_name_wide(
	          L".",
	          0,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_volume_name_wide(
	          L".",
	          (size_t) SSIZE_MAX + 1,
	          &volume_name,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_volume_name_wide(
	          L".",
	          1,
	          NULL,
	          &volume_name_length,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_volume_name_wide(
	          L".",
	          1,
	          &volume_name,
	          NULL,
	          &directory_name_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_volume_name_wide(
	          L".",
	          1,
	          &volume_name,
	          &volume_name_length,
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libcpath_path_get_current_working_directory_by_volume_wide function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_current_working_directory_by_volume_wide(
     void )
{
	libcerror_error_t *error              = NULL;
	wchar_t *current_working_directory    = NULL;
	size_t current_working_directory_size = 0;
	int result                            = 0;

	/* Test regular cases
	 */
	result = libcpath_path_get_current_working_directory_by_volume_wide(
	          L"C:",
	          2,
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "current_working_directory",
	 current_working_directory );

	memory_free(
	 current_working_directory );

	current_working_directory = NULL;

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcpath_path_get_current_working_directory_by_volume_wide(
	          NULL,
	          2,
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_current_working_directory_by_volume_wide(
	          L"C:",
	          0,
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_current_working_directory_by_volume_wide(
	          L"C:",
	          (size_t) SSIZE_MAX + 1,
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_current_working_directory_by_volume_wide(
	          L"C:",
	          2,
	          NULL,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	current_working_directory = (wchar_t *) 0x12345678UL;

	result = libcpath_path_get_current_working_directory_by_volume_wide(
	          L"C:",
	          2,
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	current_working_directory = NULL;

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_current_working_directory_by_volume_wide(
	          L"C:",
	          2,
	          &current_working_directory,
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_current_working_directory_by_volume_wide(
	          L"",
	          1,
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "current_working_directory",
	 current_working_directory );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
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
	if( current_working_directory != NULL )
	{
		memory_free(
		 current_working_directory );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) */

/* Tests the libcpath_path_get_full_path_wide function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_full_path_wide(
     void )
{
#if defined( WINAPI ) || defined( __MINGW32__ )
	wchar_t *absolute_paths[] = {
		L"\\home\\user\\test.txt",
		L"c:\\home\\user\\test.txt",
		L"c:\\home\\user\\\\test.txt",
		L"c:\\home\\username\\..\\user\\test.txt",
		L"c:\\..\\home\\user\\test.txt",
		L"c:\\..\\home\\username\\..\\user\\test.txt",
	};
	wchar_t *relative_paths[] = {
		L".\\user\\test.txt",
		L"user\\test.txt",
		L"username\\..\\user\\test.txt",
	};
#if defined( WINAPI )
	wchar_t *special_paths[] = {
		L"\\\\.\\PhysicalDrive0",
		L"\\\\?\\Volume{4c1b02c4-d990-11dc-99ae-806e6f6e6963}",
		L"\\\\?\\C:\\home\\user\\test.txt"
	};
	wchar_t *unc_paths[] = {
		L"\\\\172.0.0.1\\C$\\test.txt",
		L"\\\\?\\UNC\\172.0.0.1\\C$\\test.txt",
	};
#endif /* defined( WINAPI ) */
#else
	wchar_t *absolute_paths[] = {
		L"/home/user/test.txt",
		L"/home/user//test.txt",
		L"/../home/user/test.txt",
		L"/../home/username/../user/test.txt",
	};
	wchar_t *relative_paths[] = {
		L"./user/test.txt",
		L"user/test.txt",
		L"username/../user/test.txt",
	};
#endif /* defined( WINAPI ) || defined( __MINGW32__ ) */

	wchar_t long_parent_path[ 12288 ]       = L"";
	libcerror_error_t *error                = NULL;
	wchar_t *current_working_directory      = NULL;
	wchar_t *expected_path                  = NULL;
	wchar_t *full_path                      = NULL;
	wchar_t *path                           = NULL;
	size_t current_working_directory_length = 0;
	size_t current_working_directory_size   = 0;
	size_t expected_full_path_length        = 0;
	size_t expected_path_length             = 0;
	size_t full_path_length                 = 0;
	size_t full_path_size                   = 0;
	size_t last_path_segment_index          = 0;
	size_t path_length                      = 0;
	int long_parent_path_index              = 0;
#if !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( HAVE_CPATH_TEST_FUNCTION_HOOK ) && defined( HAVE_WMEMCPY )
	int wmemcpy_attempt                     = 0;
#endif
	int path_index                          = 0;
	int result                              = 0;
	int string_index                        = 0;

#if defined( WINAPI ) || defined( __MINGW32__ )
	int number_of_absolute_paths            = 6;
#else
	int number_of_absolute_paths            = 4;
#endif

	/* Initialize test
	 */
	result = libcpath_path_get_current_working_directory_wide(
	          &current_working_directory,
	          &current_working_directory_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "current_working_directory",
	 current_working_directory );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	current_working_directory_length = wide_string_length(
	                                    current_working_directory );

	/* Test regular cases
	 */
#if defined( WINAPI )
	expected_path = L"\\\\?\\C:\\home\\user\\test.txt";
#elif defined( __MINGW32__ )
	expected_path = L"C:\\home\\user\\test.txt";
#else
	expected_path = L"/home/user/test.txt";
#endif
	expected_path_length = wide_string_length(
	                        expected_path );

	for( path_index = 0;
	     path_index < number_of_absolute_paths;
	     path_index++ )
	{
		path = absolute_paths[ path_index ];

		path_length = wide_string_length(
		               path );

		result = libcpath_path_get_full_path_wide(
		          path,
		          path_length,
		          &full_path,
		          &full_path_size,
		          &error );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_size",
		 full_path_size,
		 expected_path_length + 1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		full_path_length = wide_string_length(
		                    full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_size",
		 full_path_size,
		 full_path_length + 1 );

		/* Skip the drive letter in the comparison, given it is determined runtime
		 */

#if defined( WINAPI )
		if( ( full_path[ 0 ] != (wchar_t) '\\' )
		 || ( full_path[ 1 ] != (wchar_t) '\\' )
		 || ( full_path[ 2 ] != (wchar_t) '?' )
		 || ( full_path[ 3 ] != (wchar_t) '\\' ) )
		{
			result = 1;
		}
		else
		{
			result = wide_string_compare_no_case(
			          &( full_path[ 5 ] ),
			          &( expected_path[ 5 ] ),
			          expected_path_length - 5 );
		}
#elif defined( __MINGW32__ )
		result = wide_string_compare_no_case(
		          &( full_path[ 2 ] ),
		          &( expected_path[ 2 ] ),
		          expected_path_length - 2 );
#else
		result = wide_string_compare(
		          full_path,
		          expected_path,
		          expected_path_length );
#endif /* defined( WINAPI ) */

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 full_path );

		full_path = NULL;
	}
#if defined( WINAPI ) || defined( __MINGW32__ )
	expected_path = L"\\user\\test.txt";
#else
	expected_path = L"/user/test.txt";
#endif
	expected_path_length = wide_string_length(
	                        expected_path );

	expected_full_path_length = current_working_directory_length + expected_path_length;

#if defined( WINAPI )
	expected_full_path_length += 4;
#endif

	for( path_index = 0;
	     path_index < 3;
	     path_index++ )
	{
		path = relative_paths[ path_index ];

		path_length = wide_string_length(
		               path );

		result = libcpath_path_get_full_path_wide(
		          path,
		          path_length,
		          &full_path,
		          &full_path_size,
		          &error );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_size",
		 full_path_size,
		 expected_full_path_length + 1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

#if defined( WINAPI )
		/* A full path on Windows is prefixed with \\?\ while
		 * the current working directory is not.
		 */
		result = wide_string_compare_no_case(
		          full_path,
		          L"\\\\?\\",
		          4 );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		string_index = 4;
#else
		string_index = 0;
#endif
#if defined( WINAPI ) || defined( __MINGW32__ )
		result = wide_string_compare_no_case(
		          &( full_path[ string_index ] ),
		          current_working_directory,
		          current_working_directory_length );
#else
		result = wide_string_compare(
		          &( full_path[ string_index ] ),
		          current_working_directory,
		          current_working_directory_length );
#endif

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

#if defined( WINAPI ) || defined( __MINGW32__ )
		result = wide_string_compare_no_case(
		          &( full_path[ string_index + current_working_directory_length ] ),
		          expected_path,
		          expected_path_length );
#else
		result = wide_string_compare(
		          &( full_path[ string_index + current_working_directory_length ] ),
		          expected_path,
		          expected_path_length );
#endif

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		full_path_length = wide_string_length(
		                    full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_length",
		 full_path_length,
		 expected_full_path_length );

		memory_free(
		 full_path );

		full_path = NULL;
	}
#if defined( WINAPI )
	for( path_index = 0;
	     path_index < 3;
	     path_index++ )
	{
		path = special_paths[ path_index ];

		path_length = wide_string_length(
		               path );

		result = libcpath_path_get_full_path_wide(
		          path,
		          path_length,
		          &full_path,
		          &full_path_size,
		          &error );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_size",
		 full_path_size,
		 path_length + 1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = wide_string_compare_no_case(
		          full_path,
		          path,
		          path_length );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		full_path_length = wide_string_length(
		                    full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_length",
		 full_path_length,
		 path_length );

		memory_free(
		 full_path );

		full_path = NULL;
	}
	expected_path = L"\\\\?\\UNC\\172.0.0.1\\C$\\test.txt";

	expected_path_length = wide_string_length(
	                        expected_path );

	for( path_index = 0;
	     path_index < 2;
	     path_index++ )
	{
		path = unc_paths[ path_index ];

		path_length = wide_string_length(
		               path );

		result = libcpath_path_get_full_path_wide(
		          path,
		          path_length,
		          &full_path,
		          &full_path_size,
		          &error );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_size",
		 full_path_size,
		 expected_path_length + 1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = wide_string_compare_no_case(
		          full_path,
		          expected_path,
		          expected_path_length );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		full_path_length = wide_string_length(
		                    full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_length",
		 full_path_length,
		 expected_path_length );

		memory_free(
		 full_path );

		full_path = NULL;
	}
#endif /* defined( WINAPI ) */

	/* Test a relative path with a parent segment which removes
	 * the last path segment of the current working directory
	 */
#if defined( WINAPI ) || defined( __MINGW32__ )
	expected_path = L"\\user\\test.txt";
#else
	expected_path = L"/user/test.txt";
#endif
	expected_path_length = wide_string_length(
	                        expected_path );

	for( last_path_segment_index = current_working_directory_length;
	     ( last_path_segment_index > 0 )
	 && ( current_working_directory[ last_path_segment_index - 1 ] != (wchar_t) LIBCPATH_SEPARATOR );
	     last_path_segment_index-- )
	{
		/* Find the last directory separator in the current working directory
		 */
	}

#if defined( WINAPI ) || defined( __MINGW32__ )
	if( ( last_path_segment_index >= 3 )
	 && ( last_path_segment_index < current_working_directory_length ) )
#else
	if( ( last_path_segment_index >= 1 )
	 && ( last_path_segment_index < current_working_directory_length ) )
#endif
	{
#if defined( WINAPI ) || defined( __MINGW32__ )
		path = L"..\\user\\test.txt";
#else
		path = L"../user/test.txt";
#endif
		path_length = wide_string_length(
		               path );

		result = libcpath_path_get_full_path_wide(
		          path,
		          path_length,
		          &full_path,
		          &full_path_size,
		          &error );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "full_path",
		 full_path );

#if defined( WINAPI )
		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_size",
		 full_path_size,
		 (size_t) ( 4 + last_path_segment_index + expected_path_length ) );
#else
		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_size",
		 full_path_size,
		 (size_t) ( last_path_segment_index + expected_path_length ) );
#endif

		CPATH_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

#if defined( WINAPI )
		result = wide_string_compare_no_case(
		          full_path,
		          L"\\\\?\\",
		          4 );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		string_index = 4;
#else
		string_index = 0;
#endif
#if defined( WINAPI ) || defined( __MINGW32__ )
		result = wide_string_compare_no_case(
		          &( full_path[ string_index ] ),
		          current_working_directory,
		          (size_t) ( last_path_segment_index - 1 ) );
#else
		result = wide_string_compare(
		          &( full_path[ string_index ] ),
		          current_working_directory,
		          (size_t) ( last_path_segment_index - 1 ) );
#endif

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

#if defined( WINAPI ) || defined( __MINGW32__ )
		result = wide_string_compare_no_case(
		          &( full_path[ string_index + last_path_segment_index - 1 ] ),
		          expected_path,
		          expected_path_length );
#else
		result = wide_string_compare(
		          &( full_path[ string_index + last_path_segment_index - 1 ] ),
		          expected_path,
		          expected_path_length );
#endif

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 full_path );

		full_path = NULL;
	}

	/* Test error cases
	 */
	result = libcpath_path_get_full_path_wide(
	          NULL,
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_full_path_wide(
	          L"test.txt",
	          0,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_full_path_wide(
	          L"test.txt",
	          (size_t) -1,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_full_path_wide(
	          L"test.txt",
	          8,
	          NULL,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	full_path = (wchar_t *) 0x12345678UL;

	result = libcpath_path_get_full_path_wide(
	          L"test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	full_path = NULL;

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_full_path_wide(
	          L"test.txt",
	          8,
	          &full_path,
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libcpath_path_get_full_path_wide with root, parent-to-root, multi-parent, and 2-char segments
	 */
#if defined( WINAPI )
	result = libcpath_path_get_full_path_wide(
	          L"C:\\",
	          3,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 7 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare_no_case(
	          full_path,
	          L"\\\\?\\C:",
	          7 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path_wide(
	          L"C:\\dir\\..",
	          9,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 7 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare_no_case(
	          full_path,
	          L"\\\\?\\C:",
	          7 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path_wide(
	          L"C:\\a\\b\\c\\..\\..\\d",
	          16,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 11 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare_no_case(
	          full_path,
	          L"\\\\?\\C:\\a\\d",
	          11 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path_wide(
	          L"C:\\a\\b\\..\\c\\..\\..\\d",
	          19,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 9 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare_no_case(
	          full_path,
	          L"\\\\?\\C:\\d",
	          9 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path_wide(
	          L"C:\\ab\\.a\\test.txt",
	          17,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 22 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare_no_case(
	          full_path,
	          L"\\\\?\\C:\\ab\\.a\\test.txt",
	          22 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

#elif defined( __MINGW32__ )
	result = libcpath_path_get_full_path_wide(
	          L"a",
	          1,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_full_path_wide(
	          L"C:\\",
	          3,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 4 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare_no_case(
	          full_path,
	          L"C:\\",
	          4 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path_wide(
	          L"C:\\dir\\..",
	          9,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 4 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare_no_case(
	          full_path,
	          L"C:\\",
	          4 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path_wide(
	          L"C:\\a\\b\\c\\..\\..\\d",
	          16,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 7 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare_no_case(
	          full_path,
	          L"C:\\a\\d",
	          7 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path_wide(
	          L"C:\\a\\b\\..\\c\\..\\..\\d",
	          19,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 5 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare_no_case(
	          full_path,
	          L"C:\\d",
	          5 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path_wide(
	          L"C:\\ab\\.a\\test.txt",
	          17,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 18 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare_no_case(
	          full_path,
	          L"C:\\ab\\.a\\test.txt",
	          18 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

#else
	result = libcpath_path_get_full_path_wide(
	          L"/",
	          1,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 2 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          full_path,
	          L"/",
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path_wide(
	          L"/dir/..",
	          7,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 2 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          full_path,
	          L"/",
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path_wide(
	          L"/a/b/c/../../d",
	          14,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 5 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          full_path,
	          L"/a/d",
	          5 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path_wide(
	          L"/ab/.a/test.txt",
	          15,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "full_path_size",
	 full_path_size,
	 (size_t) 16 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          full_path,
	          L"/ab/.a/test.txt",
	          16 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 full_path );

	full_path = NULL;

	result = libcpath_path_get_full_path_wide(
	          L"",
	          1,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 full_path );

	full_path = NULL;

#if defined( HAVE_CPATH_TEST_FUNCTION_HOOK )
	cpath_test_getcwd_override = "/";

	result = libcpath_path_get_full_path_wide(
	          L"test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_getcwd_override != NULL )
	{
		cpath_test_getcwd_override = NULL;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "full_path_size",
		 full_path_size,
		 (size_t) 10 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = wide_string_compare(
		          full_path,
		          L"/test.txt",
		          10 );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 full_path );

		full_path = NULL;
	}
	cpath_test_getcwd_override = "";

	result = libcpath_path_get_full_path_wide(
	          L"test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_getcwd_override != NULL )
	{
		cpath_test_getcwd_override = NULL;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

#if defined( HAVE_WMEMCPY )
	/* Test libcpath_path_get_full_path_wide with wmemcpy failing
	 */
	for( wmemcpy_attempt = 0;
	     wmemcpy_attempt < 32;
	     wmemcpy_attempt++ )
	{
		cpath_test_wmemcpy_attempts_before_fail = wmemcpy_attempt;

		result = libcpath_path_get_full_path_wide(
		          L"test.txt",
		          8,
		          &full_path,
		          &full_path_size,
		          &error );

		if( cpath_test_wmemcpy_attempts_before_fail != -1 )
		{
			cpath_test_wmemcpy_attempts_before_fail = -1;

			if( full_path != NULL )
			{
				memory_free(
				 full_path );

				full_path = NULL;
			}
			break;
		}
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_WMEMCPY ) */
#endif /* defined( HAVE_CPATH_TEST_FUNCTION_HOOK ) */
#endif /* defined( WINAPI ) */

	/* Test a path with a sequence of parent segments that
	 * cannot be fully resolved within the current working directory
	 */
#if defined( WINAPI ) || defined( __MINGW32__ )
	result = libcpath_path_get_full_path_wide(
	          L"a\\..\\..",
	          7,
	          &full_path,
	          &full_path_size,
	          &error );
#else
	result = libcpath_path_get_full_path_wide(
	          L"a/../..",
	          7,
	          &full_path,
	          &full_path_size,
	          &error );
#endif

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test a path with more parent segments than could possibly
	 * exist in the current working directory, which is bounded by
	 * the maximum path length of PATH_MAX
	 */
	for( path_index = 0;
	     path_index < 4096;
	     path_index++ )
	{
		long_parent_path[ long_parent_path_index++ ] = (wchar_t) '.';
		long_parent_path[ long_parent_path_index++ ] = (wchar_t) '.';

		if( ( path_index + 1 ) < 4096 )
		{
			long_parent_path[ long_parent_path_index++ ] = (wchar_t) LIBCPATH_SEPARATOR;
		}
	}
	long_parent_path[ long_parent_path_index ] = 0;

	path = long_parent_path;

	path_length = (size_t) long_parent_path_index;

	result = libcpath_path_get_full_path_wide(
	          path,
	          path_length,
	          &full_path,
	          &full_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "full_path",
	 full_path );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CPATH_TEST_FUNCTION_HOOK )

	/* Test libcpath_path_get_full_path_wide with getcwd failing
	 */
	cpath_test_getcwd_attempts_before_fail = 0;

	result = libcpath_path_get_full_path_wide(
	          L"test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_getcwd_attempts_before_fail != -1 )
	{
		cpath_test_getcwd_attempts_before_fail = -1;
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_FUNCTION_HOOK ) */

#if defined( HAVE_CPATH_TEST_MEMORY )

	/* Test libcpath_path_get_full_path_wide with the path split failing
	 */
	cpath_test_malloc_attempts_before_fail = 6;

	result = libcpath_path_get_full_path_wide(
	          L"test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_full_path_wide with the full path allocation failing
	 */
	cpath_test_malloc_attempts_before_fail = 10;

	result = libcpath_path_get_full_path_wide(
	          L"test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_full_path_wide with clearing the full path failing
	 */
	cpath_test_memset_attempts_before_fail = 7;

	result = libcpath_path_get_full_path_wide(
	          L"test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_memset_attempts_before_fail != -1 )
	{
		cpath_test_memset_attempts_before_fail = -1;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_full_path_wide with the second malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 1;

	result = libcpath_path_get_full_path_wide(
	          L"test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_full_path_wide with the third malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 2;

	result = libcpath_path_get_full_path_wide(
	          L"test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_full_path_wide with the fourth malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 3;

	result = libcpath_path_get_full_path_wide(
	          L"test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_get_full_path_wide with memset failing
	 */
	cpath_test_memset_attempts_before_fail = 0;

	result = libcpath_path_get_full_path_wide(
	          L"test.txt",
	          8,
	          &full_path,
	          &full_path_size,
	          &error );

	if( cpath_test_memset_attempts_before_fail != -1 )
	{
		cpath_test_memset_attempts_before_fail = -1;

		if( full_path != NULL )
		{
			memory_free(
			 full_path );

			full_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "full_path",
		 full_path );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_MEMORY ) */

	/* Clean up
	 */
	memory_free(
	 current_working_directory );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( full_path != NULL )
	{
		memory_free(
		 full_path );
	}
	if( current_working_directory != NULL )
	{
		memory_free(
		 current_working_directory );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT )

/* Tests the libcpath_path_get_sanitized_character_size_wide function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_sanitized_character_size_wide(
     void )
{
	wchar_t special_characters[ 13 ] = {
		(wchar_t) '!', (wchar_t) '$', (wchar_t) '%', (wchar_t) '&',
		(wchar_t) '*', (wchar_t) '+', (wchar_t) ':', (wchar_t) ';',
		(wchar_t) '<', (wchar_t) '>', (wchar_t) '?', (wchar_t) '|',
		(wchar_t) 0x7f
	};

	libcerror_error_t *error         = NULL;
	size_t sanitized_character_size  = 0;
	int character_index              = 0;
	int result                       = 0;

	/* Test regular cases
	 */
	result = libcpath_path_get_sanitized_character_size_wide(
	          (wchar_t) 0,
	          &sanitized_character_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_character_size",
	 sanitized_character_size,
	 (size_t) 4 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_get_sanitized_character_size_wide(
	          (wchar_t) LIBCPATH_ESCAPE_CHARACTER,
	          &sanitized_character_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_character_size",
	 sanitized_character_size,
	 (size_t) 2 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( WINAPI )
	result = libcpath_path_get_sanitized_character_size_wide(
	          (wchar_t) '/',
	          &sanitized_character_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_character_size",
	 sanitized_character_size,
	 (size_t) 4 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( WINAPI ) */

	for( character_index = 0;
	     character_index < 13;
	     character_index++ )
	{
		result = libcpath_path_get_sanitized_character_size_wide(
		          special_characters[ character_index ],
		          &sanitized_character_size,
		          &error );

		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "sanitized_character_size",
		 sanitized_character_size,
		 (size_t) 4 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}

	result = libcpath_path_get_sanitized_character_size_wide(
	          (wchar_t) 'A',
	          &sanitized_character_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_character_size",
	 sanitized_character_size,
	 (size_t) 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcpath_path_get_sanitized_character_size_wide(
	          (wchar_t) 'A',
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libcpath_path_get_sanitized_character_wide function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_sanitized_character_wide(
     void )
{
	wchar_t sanitized_path[ 32 ];

	libcerror_error_t *error         = NULL;
	wchar_t *expected_sanitized_path = NULL;
	size_t sanitized_path_index      = 0;
	int result                       = 0;

	/* Test regular cases
	 */
	sanitized_path_index = 0;

	result = libcpath_path_get_sanitized_character_wide(
	          (wchar_t) 0,
	          4,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 4 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( WINAPI ) || defined( __MINGW32__ )
	expected_sanitized_path = L"^x00";
#else
	expected_sanitized_path = L"\\x00";
#endif

	result = wide_string_compare(
	          sanitized_path,
	          expected_sanitized_path,
	          4 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	sanitized_path_index = 0;

	result = libcpath_path_get_sanitized_character_wide(
	          (wchar_t) ':',
	          4,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 4 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( WINAPI ) || defined( __MINGW32__ )
	expected_sanitized_path = L"^x3a";
#else
	expected_sanitized_path = L"\\x3a";
#endif

	result = wide_string_compare(
	          sanitized_path,
	          expected_sanitized_path,
	          4 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	sanitized_path_index = 0;

	result = libcpath_path_get_sanitized_character_wide(
	          (wchar_t) 0xaa,
	          4,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 4 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( WINAPI ) || defined( __MINGW32__ )
	expected_sanitized_path = L"^xaa";
#else
	expected_sanitized_path = L"\\xaa";
#endif

	result = wide_string_compare(
	          sanitized_path,
	          expected_sanitized_path,
	          4 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	sanitized_path_index = 0;

	result = libcpath_path_get_sanitized_character_wide(
	          (wchar_t) LIBCPATH_ESCAPE_CHARACTER,
	          2,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 2 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( WINAPI ) || defined( __MINGW32__ )
	expected_sanitized_path = L"^^";
#else
	expected_sanitized_path = L"\\\\";
#endif

	result = wide_string_compare(
	          sanitized_path,
	          expected_sanitized_path,
	          2 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	sanitized_path_index = 0;

	result = libcpath_path_get_sanitized_character_wide(
	          (wchar_t) 'A',
	          1,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          sanitized_path,
	          L"A",
	          1 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	sanitized_path_index = 0;

	result = libcpath_path_get_sanitized_character_wide(
	          (wchar_t) 0xb1,
	          4,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 4 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( WINAPI ) || defined( __MINGW32__ )
	expected_sanitized_path = L"^xb1";
#else
	expected_sanitized_path = L"\\xb1";
#endif

	result = wide_string_compare(
	          sanitized_path,
	          expected_sanitized_path,
	          4 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	sanitized_path_index = 0;

	result = libcpath_path_get_sanitized_character_wide(
	          (wchar_t) 'A',
	          8,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 0 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_character_wide(
	          (wchar_t) 'A',
	          1,
	          NULL,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 0 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_character_wide(
	          (wchar_t) 'A',
	          1,
	          sanitized_path,
	          (size_t) SSIZE_MAX + 1,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 0 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_character_wide(
	          (wchar_t) 'A',
	          1,
	          sanitized_path,
	          32,
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 0 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	sanitized_path_index = 0;

	result = libcpath_path_get_sanitized_character_wide(
	          (wchar_t) 0,
	          4,
	          sanitized_path,
	          2,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 0 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	sanitized_path_index = 32;

	result = libcpath_path_get_sanitized_character_wide(
	          (wchar_t) 'A',
	          1,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 32 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	sanitized_path_index = 33;

	result = libcpath_path_get_sanitized_character_wide(
	          (wchar_t) 'A',
	          1,
	          sanitized_path,
	          32,
	          &sanitized_path_index,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_index",
	 sanitized_path_index,
	 (size_t) 33 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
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

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) */

/* Tests the libcpath_path_get_sanitized_filename_wide function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_sanitized_filename_wide(
     void )
{
	libcerror_error_t *error       = NULL;
	wchar_t *expected_filename     = NULL;
	wchar_t *sanitized_filename    = NULL;
	wchar_t *test_filename         = NULL;
	size_t expected_filename_size  = 0;
	size_t sanitized_filename_size = 0;
	size_t test_filename_length    = 0;
	int result                     = 0;

	/* Test regular cases
	 */
	/* Test libcpath_path_get_sanitized_filename without replacement characters
	 */
	test_filename          = L"test.txt";
	test_filename_length   = 8;
	expected_filename      = L"test.txt";
	expected_filename_size = 9;

	result = libcpath_path_get_sanitized_filename_wide(
	          test_filename,
	          test_filename_length,
	          &sanitized_filename,
	          &sanitized_filename_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "sanitized_filename",
	 sanitized_filename );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_filename_size",
	 sanitized_filename_size,
	 expected_filename_size );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          sanitized_filename,
	          expected_filename,
	          expected_filename_size );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 sanitized_filename );

	sanitized_filename      = NULL;
	sanitized_filename_size = 0;

	/* Test libcpath_path_get_sanitized_filename with replacement characters
	 */
#if defined( WINAPI ) || defined( __MINGW32__ )
	test_filename          = L"t\x00sT!.t^|";
	test_filename_length   = 9;
	expected_filename      = L"t^x00sT^x21.t^^^x7c";
	expected_filename_size = 20;
#else
	test_filename          = L"t\x00sT!.t\\|";
	test_filename_length   = 9;
	expected_filename      = L"t\\x00sT\\x21.t\\\\\\x7c";
	expected_filename_size = 20;
#endif

	result = libcpath_path_get_sanitized_filename_wide(
	          test_filename,
	          test_filename_length,
	          &sanitized_filename,
	          &sanitized_filename_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "sanitized_filename",
	 sanitized_filename );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_filename_size",
	 sanitized_filename_size,
	 expected_filename_size );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          sanitized_filename,
	          expected_filename,
	          expected_filename_size );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 sanitized_filename );

	sanitized_filename      = NULL;
	sanitized_filename_size = 0;

	/* Test libcpath_path_get_sanitized_filename_wide with directory separators
	 */
#if defined( WINAPI ) || defined( __MINGW32__ )
	test_filename          = L"a\\b.txt";
	test_filename_length   = 7;
	expected_filename      = L"a^x5cb.txt";
	expected_filename_size = 11;
#else
	test_filename          = L"a/b.txt";
	test_filename_length   = 7;
	expected_filename      = L"a\\x2fb.txt";
	expected_filename_size = 11;
#endif

	result = libcpath_path_get_sanitized_filename_wide(
	          test_filename,
	          test_filename_length,
	          &sanitized_filename,
	          &sanitized_filename_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "sanitized_filename",
	 sanitized_filename );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_filename_size",
	 sanitized_filename_size,
	 expected_filename_size );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          sanitized_filename,
	          expected_filename,
	          expected_filename_size );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 sanitized_filename );

	sanitized_filename      = NULL;
	sanitized_filename_size = 0;

	/* Test error cases
	 */
	test_filename        = L"test.txt";
	test_filename_length = 8;

	result = libcpath_path_get_sanitized_filename_wide(
	          NULL,
	          test_filename_length,
	          &sanitized_filename,
	          &sanitized_filename_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_filename_wide(
	          test_filename,
	          0,
	          &sanitized_filename,
	          &sanitized_filename_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_filename_wide(
	          test_filename,
	          (size_t) -1,
	          &sanitized_filename,
	          &sanitized_filename_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_filename_wide(
	          test_filename,
	          test_filename_length,
	          NULL,
	          &sanitized_filename_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	sanitized_filename = (wchar_t *) 0x12345678UL;

	result = libcpath_path_get_sanitized_filename_wide(
	          test_filename,
	          test_filename_length,
	          &sanitized_filename,
	          &sanitized_filename_size,
	          &error );

	sanitized_filename = NULL;

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_filename_wide(
	          test_filename,
	          test_filename_length,
	          &sanitized_filename,
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CPATH_TEST_MEMORY )

	/* Test libcpath_path_get_sanitized_filename with malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 0;

	result = libcpath_path_get_sanitized_filename_wide(
	          test_filename,
	          test_filename_length,
	          &sanitized_filename,
	          &sanitized_filename_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( sanitized_filename != NULL )
		{
			memory_free(
			 sanitized_filename );

			sanitized_filename = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "sanitized_filename",
		 sanitized_filename );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "sanitized_filename_size",
		 sanitized_filename_size,
		 (size_t) 0 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( sanitized_filename != NULL )
	{
		memory_free(
		 sanitized_filename );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libcpath_path_get_sanitized_path function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_get_sanitized_path_wide(
     void )
{
	libcerror_error_t *error   = NULL;
	wchar_t *expected_path     = NULL;
#if defined( WINAPI )
	wchar_t *long_path         = NULL;
#endif
	wchar_t *sanitized_path    = NULL;
	wchar_t *test_path         = NULL;
	size_t expected_path_size  = 0;
#if defined( WINAPI )
	size_t path_index          = 0;
#endif
	size_t sanitized_path_size = 0;
	size_t test_path_length    = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	/* Test libcpath_path_get_sanitized_path without replacement characters
	 */
#if defined( WINAPI ) || defined( __MINGW32__ )
	test_path          = L"test\\test.txt";
	test_path_length   = 13;
	expected_path      = L"test\\test.txt";
	expected_path_size = 14;
#else
	test_path          = L"test/test.txt";
	test_path_length   = 13;
	expected_path      = L"test/test.txt";
	expected_path_size = 14;
#endif

	result = libcpath_path_get_sanitized_path_wide(
	          test_path,
	          test_path_length,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "sanitized_path",
	 sanitized_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_size",
	 sanitized_path_size,
	 expected_path_size );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          sanitized_path,
	          expected_path,
	          expected_path_size );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 sanitized_path );

	sanitized_path      = NULL;
	sanitized_path_size = 0;

	/* Test libcpath_path_get_sanitized_path with replacement characters
	 */
#if defined( WINAPI ) || defined( __MINGW32__ )
	test_path          = L"test\\t\x00sT!.t^|";
	test_path_length   = 14;
	expected_path      = L"test\\t^x00sT^x21.t^^^x7c";
	expected_path_size = 25;
#else
	test_path          = L"test/t\x00sT!.t\\|";
	test_path_length   = 14;
	expected_path      = L"test/t\\x00sT\\x21.t\\\\\\x7c";
	expected_path_size = 25;
#endif

	result = libcpath_path_get_sanitized_path_wide(
	          test_path,
	          test_path_length,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "sanitized_path",
	 sanitized_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_size",
	 sanitized_path_size,
	 expected_path_size );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          sanitized_path,
	          expected_path,
	          expected_path_size );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 sanitized_path );

	sanitized_path      = NULL;
	sanitized_path_size = 0;

#if defined( WINAPI )
	/* Test libcpath_path_get_sanitized_path_wide with forward slash on Windows
	 */
	test_path          = L"test\\a/b.txt";
	test_path_length   = 12;
	expected_path      = L"test\\a^x2fb.txt";
	expected_path_size = 16;

	result = libcpath_path_get_sanitized_path_wide(
	          test_path,
	          test_path_length,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "sanitized_path",
	 sanitized_path );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "sanitized_path_size",
	 sanitized_path_size,
	 expected_path_size );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          sanitized_path,
	          expected_path,
	          expected_path_size );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 sanitized_path );

	sanitized_path      = NULL;
	sanitized_path_size = 0;
#endif /* defined( WINAPI ) */

	/* Test error cases
	 */
#if defined( WINAPI ) || defined( __MINGW32__ )
	test_path        = L"test\\test.txt";
	test_path_length = 13;
#else
	test_path        = L"test/test.txt";
	test_path_length = 13;
#endif

	result = libcpath_path_get_sanitized_path_wide(
	          NULL,
	          test_path_length,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_path_wide(
	          test_path,
	          0,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_path_wide(
	          test_path,
	          (size_t) -1,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_path_wide(
	          test_path,
	          test_path_length,
	          NULL,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	sanitized_path = (wchar_t *) 0x12345678UL;

	result = libcpath_path_get_sanitized_path_wide(
	          test_path,
	          test_path_length,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	sanitized_path = NULL;

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_path_wide(
	          test_path,
	          test_path_length,
	          &sanitized_path,
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( WINAPI )
	/* Test libcpath_path_get_sanitized_path_wide with path exceeding maximum Windows length
	 */
	long_path = wide_string_allocate(
	             32770 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "long_path",
	 long_path );

	for( path_index = 0;
	     path_index < 32769;
	     path_index++ )
	{
		long_path[ path_index ] = (wchar_t) 'a';
	}
	long_path[ 32769 ] = 0;

	result = libcpath_path_get_sanitized_path_wide(
	          long_path,
	          32767,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "sanitized_path",
	 sanitized_path );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_get_sanitized_path_wide(
	          long_path,
	          32768,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "sanitized_path",
	 sanitized_path );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	long_path[ 32768 ] = (wchar_t) '\\';

	result = libcpath_path_get_sanitized_path_wide(
	          long_path,
	          32769,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "sanitized_path",
	 sanitized_path );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	memory_free(
	 long_path );

	long_path = NULL;
#endif /* defined( WINAPI ) */

#if defined( HAVE_CPATH_TEST_MEMORY )

	/* Test libcpath_path_get_sanitized_path_wide with malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 0;

	result = libcpath_path_get_sanitized_path_wide(
	          test_path,
	          test_path_length,
	          &sanitized_path,
	          &sanitized_path_size,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( sanitized_path != NULL )
		{
			memory_free(
			 sanitized_path );

			sanitized_path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "sanitized_path",
		 sanitized_path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "sanitized_path_size",
		 sanitized_path_size,
		 (size_t) 0 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_MEMORY ) */

	return( 1 );

on_error:
#if defined( WINAPI )
	if( long_path != NULL )
	{
		memory_free(
		 long_path );
	}
#endif
	if( sanitized_path != NULL )
	{
		memory_free(
		 sanitized_path );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libcpath_path_join_wide function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_join_wide(
     void )
{
	libcerror_error_t *error     = NULL;
	const wchar_t *expected_path = NULL;
	wchar_t *path                = NULL;
	const wchar_t *test_path1    = NULL;
	const wchar_t *test_path2    = NULL;
	const wchar_t *test_path3    = NULL;
	const wchar_t *test_path4    = NULL;
	size_t path_size             = 0;
	int result                   = 0;

	/* Test regular cases
	 */
#if defined( WINAPI ) || defined( __MINGW32__ )
	test_path1    = L"\\first\\second";
	test_path2    = L"third\\fourth";
	test_path3    = L"\\first\\second\\";
	test_path4    = L"\\third\\fourth";
	expected_path = L"\\first\\second\\third\\fourth";
#else
	test_path1    = L"/first/second";
	test_path2    = L"third/fourth";
	test_path3    = L"/first/second/";
	test_path4    = L"/third/fourth";
	expected_path = L"/first/second/third/fourth";
#endif

	result = libcpath_path_join_wide(
	          &path,
	          &path_size,
	          test_path1,
	          13,
	          test_path2,
	          12,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          path,
	          expected_path,
	          26 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 27 );

	result = libcpath_path_join_wide(
	          &path,
	          &path_size,
	          test_path3,
	          14,
	          test_path2,
	          12,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          path,
	          expected_path,
	          26 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 27 );

	result = libcpath_path_join_wide(
	          &path,
	          &path_size,
	          test_path1,
	          13,
	          test_path4,
	          13,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wide_string_compare(
	          path,
	          expected_path,
	          26 );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 27 );

#if defined( WINAPI ) || defined( __MINGW32__ )
	result = libcpath_path_join_wide(
	          &path,
	          &path_size,
	          L"\\",
	          1,
	          L"\\",
	          1,
	          &error );
#else
	result = libcpath_path_join_wide(
	          &path,
	          &path_size,
	          L"/",
	          1,
	          L"/",
	          1,
	          &error );
#endif

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CPATH_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 2 );

	memory_free(
	 path );

	path = NULL;

	/* Test error cases
	 */
	result = libcpath_path_join_wide(
	          NULL,
	          &path_size,
	          test_path1,
	          13,
	          test_path2,
	          12,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	path = (wchar_t *) 0x12345678UL;

	result = libcpath_path_join_wide(
	          &path,
	          &path_size,
	          test_path1,
	          13,
	          test_path2,
	          12,
	          &error );

	path = NULL;

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_join_wide(
	          &path,
	          NULL,
	          test_path1,
	          13,
	          test_path2,
	          12,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_join_wide(
	          &path,
	          &path_size,
	          NULL,
	          13,
	          test_path2,
	          12,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_join_wide(
	          &path,
	          &path_size,
	          test_path1,
	          (size_t) SSIZE_MAX + 1,
	          test_path2,
	          12,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_join_wide(
	          &path,
	          &path_size,
	          test_path1,
	          13,
	          NULL,
	          12,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcpath_path_join_wide(
	          &path,
	          &path_size,
	          test_path1,
	          13,
	          test_path2,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CPATH_TEST_MEMORY )

	/* Test libcpath_path_join_wide with malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 0;

	result = libcpath_path_join_wide(
	          &path,
	          &path_size,
	          test_path1,
	          13,
	          test_path2,
	          12,
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;

		if( path != NULL )
		{
			memory_free(
			 path );

			path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "path",
		 path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "path_size",
		 path_size,
		 (size_t) 0 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_MEMORY ) */

#if defined( HAVE_CPATH_TEST_FUNCTION_HOOK ) && defined( HAVE_WMEMCPY )

	/* Test libcpath_path_join_wide with wmemcpy failing
	 */
	cpath_test_wmemcpy_attempts_before_fail = 0;

	result = libcpath_path_join_wide(
	          &path,
	          &path_size,
	          test_path1,
	          13,
	          test_path2,
	          12,
	          &error );

	if( cpath_test_wmemcpy_attempts_before_fail != -1 )
	{
		cpath_test_wmemcpy_attempts_before_fail = -1;

		if( path != NULL )
		{
			memory_free(
			 path );

			path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "path",
		 path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "path_size",
		 path_size,
		 (size_t) 0 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcpath_path_join_wide with the second wmemcpy failing
	 */
	cpath_test_wmemcpy_attempts_before_fail = 1;

	result = libcpath_path_join_wide(
	          &path,
	          &path_size,
	          test_path1,
	          13,
	          test_path2,
	          12,
	          &error );

	if( cpath_test_wmemcpy_attempts_before_fail != -1 )
	{
		cpath_test_wmemcpy_attempts_before_fail = -1;

		if( path != NULL )
		{
			memory_free(
			 path );

			path = NULL;
		}
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NULL(
		 "path",
		 path );

		CPATH_TEST_ASSERT_EQUAL_SIZE(
		 "path_size",
		 path_size,
		 (size_t) 0 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_FUNCTION_HOOK ) && defined( HAVE_WMEMCPY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( path != NULL )
	{
		memory_free(
		 path );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 )

/* Tests the libcpath_CreateDirectoryW function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_CreateDirectoryW(
     void )
{
	BOOL result = FALSE;

	/* Test regular cases
	 */
	result = libcpath_CreateDirectoryW(
	          L"cpath_test_dir",
	          NULL );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 TRUE );

	RemoveDirectoryW(
	 L"cpath_test_dir" );

	/* Test error cases
	 */
	result = libcpath_CreateDirectoryW(
	          NULL,
	          NULL );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 FALSE );

	result = libcpath_CreateDirectoryW(
	          L".",
	          NULL );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 FALSE );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 ) */

/* Tests the libcpath_path_make_directory_wide function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_path_make_directory_wide(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
#if defined( WINAPI ) || defined( HAVE_MKDIR )

	result = libcpath_path_make_directory_wide(
	          L"cpath_test_dir",
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !( defined( WINAPI ) && defined( __CYGWIN__ ) )

	result = libcpath_path_change_directory_wide(
	          L"cpath_test_dir",
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcpath_path_change_directory_wide(
	          L"..",
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !( defined( WINAPI ) && defined( __CYGWIN__ ) ) */

#if defined( WINAPI )
	RemoveDirectoryW(
	 L"cpath_test_dir" );
#else
	rmdir(
	 "cpath_test_dir" );
#endif

#endif /* defined( WINAPI ) || defined( HAVE_MKDIR ) */

	/* Test error cases
	 */
	result = libcpath_path_make_directory_wide(
	          NULL,
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( WINAPI ) || defined( __MINGW32__ )
	result = libcpath_path_make_directory_wide(
	          L"cpath_test_dir\\cpath_test_dir2",
	          &error );
#else
	result = libcpath_path_make_directory_wide(
	          L"cpath_test_dir/cpath_test_dir2",
	          &error );
#endif

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if !defined( WINAPI )

	result = libcpath_path_make_directory_wide(
	          L"\xd800",
	          &error );

	CPATH_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CPATH_TEST_MEMORY )
	/* Test libcpath_path_make_directory_wide with malloc failing
	 */
	cpath_test_malloc_attempts_before_fail = 0;

	result = libcpath_path_make_directory_wide(
	          L"cpath_test_dir",
	          &error );

	if( cpath_test_malloc_attempts_before_fail != -1 )
	{
		cpath_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		CPATH_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CPATH_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CPATH_TEST_MEMORY ) */

#endif /* !defined( WINAPI ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc CPATH_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] CPATH_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc CPATH_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] CPATH_TEST_ATTRIBUTE_UNUSED )
#endif
{
	CPATH_TEST_UNREFERENCED_PARAMETER( argc )
	CPATH_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 )

	CPATH_TEST_RUN(
	 "libcpath_CloseHandle",
	 cpath_test_CloseHandle );

	CPATH_TEST_RUN(
	 "libcpath_SetCurrentDirectoryA",
	 cpath_test_SetCurrentDirectoryA );

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 ) */

	CPATH_TEST_RUN(
	 "libcpath_path_change_directory",
	 cpath_test_path_change_directory );

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 )

	CPATH_TEST_RUN(
	 "libcpath_GetCurrentDirectoryA",
	 cpath_test_GetCurrentDirectoryA );

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 ) */

	CPATH_TEST_RUN(
	 "libcpath_path_get_current_working_directory",
	 cpath_test_path_get_current_working_directory );

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 )

	CPATH_TEST_RUN(
	 "libcpath_GetFullPathNameA",
	 cpath_test_GetFullPathNameA );

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 ) */

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI )

	CPATH_TEST_RUN(
	 "libcpath_path_get_path_type",
	 cpath_test_path_get_path_type );

	CPATH_TEST_RUN(
	 "libcpath_path_get_volume_name",
	 cpath_test_path_get_volume_name );

	CPATH_TEST_RUN(
	 "libcpath_path_get_current_working_directory_by_volume",
	 cpath_test_path_get_current_working_directory_by_volume );

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) */

	CPATH_TEST_RUN(
	 "libcpath_path_get_full_path",
	 cpath_test_path_get_full_path );

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT )

	CPATH_TEST_RUN(
	 "libcpath_path_get_sanitized_character_size",
	 cpath_test_path_get_sanitized_character_size );

	CPATH_TEST_RUN(
	 "libcpath_path_get_sanitized_character",
	 cpath_test_path_get_sanitized_character );

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) */

	CPATH_TEST_RUN(
	 "libcpath_path_get_sanitized_filename",
	 cpath_test_path_get_sanitized_filename );

	CPATH_TEST_RUN(
	 "libcpath_path_get_sanitized_path",
	 cpath_test_path_get_sanitized_path );

	CPATH_TEST_RUN(
	 "libcpath_path_join",
	 cpath_test_path_join );

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 )

	CPATH_TEST_RUN(
	 "libcpath_CreateDirectoryA",
	 cpath_test_CreateDirectoryA );

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 ) */

	CPATH_TEST_RUN(
	 "libcpath_path_make_directory",
	 cpath_test_path_make_directory );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 )

	CPATH_TEST_RUN(
	 "libcpath_SetCurrentDirectoryW",
	 cpath_test_SetCurrentDirectoryW );

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 ) */

	CPATH_TEST_RUN(
	 "libcpath_path_change_directory_wide",
	 cpath_test_path_change_directory_wide );

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 )

	CPATH_TEST_RUN(
	 "libcpath_GetCurrentDirectoryW",
	 cpath_test_GetCurrentDirectoryW );

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 ) */

	CPATH_TEST_RUN(
	 "libcpath_path_get_current_working_directory_wide",
	 cpath_test_path_get_current_working_directory_wide );

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 )

	CPATH_TEST_RUN(
	 "libcpath_GetFullPathNameW",
	 cpath_test_GetFullPathNameW );

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 ) */

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI )

	CPATH_TEST_RUN(
	 "libcpath_path_get_path_type_wide",
	 cpath_test_path_get_path_type_wide );

	CPATH_TEST_RUN(
	 "libcpath_path_get_volume_name_wide",
	 cpath_test_path_get_volume_name_wide );

	CPATH_TEST_RUN(
	 "libcpath_path_get_current_working_directory_by_volume_wide",
	 cpath_test_path_get_current_working_directory_by_volume_wide );

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) */

	CPATH_TEST_RUN(
	 "libcpath_path_get_full_path_wide",
	 cpath_test_path_get_full_path_wide );

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT )

	CPATH_TEST_RUN(
	 "libcpath_path_get_sanitized_character_size_wide",
	 cpath_test_path_get_sanitized_character_size_wide );

	CPATH_TEST_RUN(
	 "libcpath_path_get_sanitized_character_wide",
	 cpath_test_path_get_sanitized_character_wide );

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) */

	CPATH_TEST_RUN(
	 "libcpath_path_get_sanitized_filename_wide",
	 cpath_test_path_get_sanitized_filename_wide );

	CPATH_TEST_RUN(
	 "libcpath_path_get_sanitized_path_wide",
	 cpath_test_path_get_sanitized_path_wide );

	CPATH_TEST_RUN(
	 "libcpath_path_join_wide",
	 cpath_test_path_join_wide );

#if defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 )

	CPATH_TEST_RUN(
	 "libcpath_CreateDirectoryW",
	 cpath_test_CreateDirectoryW );

#endif /* defined( __GNUC__ ) && !defined( LIBCPATH_DLL_IMPORT ) && defined( WINAPI ) && ( WINVER <= 0x0500 ) */

	CPATH_TEST_RUN(
	 "libcpath_path_make_directory_wide",
	 cpath_test_path_make_directory_wide );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

