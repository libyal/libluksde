/*
 * Library debug functions test program
 *
 * Copyright (C) 2013-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "luksde_test_functions.h"
#include "luksde_test_libbfio.h"
#include "luksde_test_libcerror.h"
#include "luksde_test_libluksde.h"
#include "luksde_test_macros.h"
#include "luksde_test_memory.h"
#include "luksde_test_unused.h"

#include "../libluksde/libluksde_debug.h"

#if defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

/* Tests the libluksde_debug_print_string_value function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_debug_print_string_value(
     void )
{
	uint8_t byte_stream[ 8 ] = { 'L', 'U', 'K', 'S', 't', 'e', 's', 't' };

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libluksde_debug_print_string_value(
	          "luksde_test_debug_print_string_value",
	          "name",
	          byte_stream,
	          8,
	          LIBLUKSDE_CODEPAGE_ASCII,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_debug_print_string_value(
	          "luksde_test_debug_print_string_value",
	          "name",
	          NULL,
	          8,
	          LIBLUKSDE_CODEPAGE_ASCII,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_debug_print_string_value(
	          "luksde_test_debug_print_string_value",
	          "name",
	          byte_stream,
	          0,
	          LIBLUKSDE_CODEPAGE_ASCII,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libluksde_debug_print_string_value(
	          "luksde_test_debug_print_string_value",
	          "name",
	          byte_stream,
	          8,
	          -1,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_LUKSDE_TEST_MEMORY )

	/* Test libluksde_debug_print_string_value with malloc failing
	 */
	luksde_test_malloc_attempts_before_fail = 0;

	result = libluksde_debug_print_string_value(
	          "luksde_test_debug_print_string_value",
	          "name",
	          byte_stream,
	          8,
	          LIBLUKSDE_CODEPAGE_ASCII,
	          &error );

	if( luksde_test_malloc_attempts_before_fail != -1 )
	{
		luksde_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		LUKSDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_LUKSDE_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libluksde_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_debug_print_read_offsets(
     void )
{
	uint8_t buffer[ 8 ];
	uint8_t data[ 16 ] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Initialize test with offset tracking enabled
	 */
	result = luksde_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          16,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_set_track_offsets_read(
	          file_io_handle,
	          1,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfio_handle_read_buffer_at_offset(
	              file_io_handle,
	              buffer,
	              8,
	              0,
	              &error );

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libluksde_debug_print_read_offsets(
	          file_io_handle,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libluksde_debug_print_read_offsets(
	          NULL,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = luksde_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc LUKSDE_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] LUKSDE_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc LUKSDE_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] LUKSDE_TEST_ATTRIBUTE_UNUSED )
#endif
{
	LUKSDE_TEST_UNREFERENCED_PARAMETER( argc )
	LUKSDE_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

	LUKSDE_TEST_RUN(
	 "libluksde_debug_print_string_value",
	 luksde_test_debug_print_string_value );

	LUKSDE_TEST_RUN(
	 "libluksde_debug_print_read_offsets",
	 luksde_test_debug_print_read_offsets );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT ) */
}
