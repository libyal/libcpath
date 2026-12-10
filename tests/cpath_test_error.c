/*
 * Library error functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "cpath_test_libcpath.h"
#include "cpath_test_macros.h"
#include "cpath_test_unused.h"

/* Tests the libcpath_error_free function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_error_free(
     void )
{
	libcpath_error_t *error = NULL;
	int result              = 0;

	/* Test invocation of function only
	 */
	libcpath_error_free(
	 NULL );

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

	libcpath_error_free(
	 &error );

	CPATH_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcpath_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libcpath_error_fprint function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_error_fprint(
     void )
{
#if defined( HAVE_TMPFILE )
	libcpath_error_t *error = NULL;
	FILE *stream            = NULL;
	int print_count         = 0;
	int result              = 0;
#endif

	/* Test invocation of function only
	 */
	libcpath_error_fprint(
	 NULL,
	 NULL );

#if defined( HAVE_TMPFILE )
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

	stream = tmpfile();

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	print_count = libcpath_error_fprint(
	               error,
	               stream );

	CPATH_TEST_ASSERT_GREATER_THAN_INT(
	 "print_count",
	 print_count,
	 0 );

	fclose(
	 stream );

	stream = NULL;

	libcpath_error_free(
	 &error );
#endif /* defined( HAVE_TMPFILE ) */

	return( 1 );

#if defined( HAVE_TMPFILE )
on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	if( error != NULL )
	{
		libcpath_error_free(
		 &error );
	}
	return( 0 );
#endif /* defined( HAVE_TMPFILE ) */
}

/* Tests the libcpath_error_sprint function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_error_sprint(
     void )
{
	char string[ 256 ];

	libcpath_error_t *error = NULL;
	int print_count         = 0;
	int result              = 0;

	/* Test invocation of function only
	 */
	libcpath_error_sprint(
	 NULL,
	 NULL,
	 0 );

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

	print_count = libcpath_error_sprint(
	               error,
	               string,
	               256 );

	CPATH_TEST_ASSERT_GREATER_THAN_INT(
	 "print_count",
	 print_count,
	 0 );

	libcpath_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcpath_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libcpath_error_backtrace_fprint function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_error_backtrace_fprint(
     void )
{
#if defined( HAVE_TMPFILE )
	libcpath_error_t *error = NULL;
	FILE *stream            = NULL;
	int print_count         = 0;
	int result              = 0;
#endif

	/* Test invocation of function only
	 */
	libcpath_error_backtrace_fprint(
	 NULL,
	 NULL );

#if defined( HAVE_TMPFILE )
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

	stream = tmpfile();

	CPATH_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	print_count = libcpath_error_backtrace_fprint(
	               error,
	               stream );

	CPATH_TEST_ASSERT_GREATER_THAN_INT(
	 "print_count",
	 print_count,
	 0 );

	fclose(
	 stream );

	stream = NULL;

	libcpath_error_free(
	 &error );
#endif /* defined( HAVE_TMPFILE ) */

	return( 1 );

#if defined( HAVE_TMPFILE )
on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	if( error != NULL )
	{
		libcpath_error_free(
		 &error );
	}
	return( 0 );
#endif /* defined( HAVE_TMPFILE ) */
}

/* Tests the libcpath_error_backtrace_sprint function
 * Returns 1 if successful or 0 if not
 */
int cpath_test_error_backtrace_sprint(
     void )
{
	char string[ 256 ];

	libcpath_error_t *error = NULL;
	int print_count         = 0;
	int result              = 0;

	/* Test invocation of function only
	 */
	libcpath_error_backtrace_sprint(
	 NULL,
	 NULL,
	 0 );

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

	print_count = libcpath_error_backtrace_sprint(
	               error,
	               string,
	               256 );

	CPATH_TEST_ASSERT_GREATER_THAN_INT(
	 "print_count",
	 print_count,
	 0 );

	libcpath_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcpath_error_free(
		 &error );
	}
	return( 0 );
}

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

	CPATH_TEST_RUN(
	 "libcpath_error_free",
	 cpath_test_error_free );

	CPATH_TEST_RUN(
	 "libcpath_error_fprint",
	 cpath_test_error_fprint );

	CPATH_TEST_RUN(
	 "libcpath_error_sprint",
	 cpath_test_error_sprint );

	CPATH_TEST_RUN(
	 "libcpath_error_backtrace_fprint",
	 cpath_test_error_backtrace_fprint );

	CPATH_TEST_RUN(
	 "libcpath_error_backtrace_sprint",
	 cpath_test_error_backtrace_sprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

