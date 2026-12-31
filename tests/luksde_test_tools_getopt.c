/*
 * Tools getopt functions test program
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "luksde_test_macros.h"
#include "luksde_test_unused.h"

#include "../luksdetools/luksdetools_getopt.h"

/* The test options used by the tests
 */
static const luksdetools_option_t luksde_test_tools_getopt_options[] =
{
	{ 'k', "key", "specify the key formatted in base16" },
	{ 'h', NULL, "shows this help" },
	{ 0, "source", "the source volume" },
	{ 'v', NULL, NULL }
};

static const luksdetools_option_t luksde_test_tools_getopt_long_options[] =
{
	{ 'a', "argument_one_very_long_name", "first long option description" },
	{ 'b', "argument_two_very_long_name", "second long option description" },
	{ 'c', "argument_three_very_long_name", "third long option description" },
	{ 'd', "argument_four_very_long_name", "fourth long option description" },
	{ 'h', NULL, "shows this help" },
	{ 'u', NULL, "unattended mode" },
	{ 'v', NULL, "verbose output" },
	{ 'V', NULL, "print version" },
	{ 0, "source", "the source volume" }
};

/* Tests the luksdetools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = luksdetools_getopt_get_options_string(
	          luksde_test_tools_getopt_options,
	          4,
	          options_string,
	          16 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	LUKSDE_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	result = system_string_compare(
	          options_string,
	          _SYSTEM_STRING( "k:h" ),
	          3 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test without options
	 */
	result = luksdetools_getopt_get_options_string(
	          luksde_test_tools_getopt_options,
	          0,
	          options_string,
	          16 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = luksdetools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          16 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = luksdetools_getopt_get_options_string(
	          luksde_test_tools_getopt_options,
	          4,
	          NULL,
	          16 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = luksdetools_getopt_get_options_string(
	          luksde_test_tools_getopt_options,
	          4,
	          options_string,
	          0 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = luksdetools_getopt_get_options_string(
	          luksde_test_tools_getopt_options,
	          4,
	          options_string,
	          1 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = luksdetools_getopt_get_options_string(
	          luksde_test_tools_getopt_options,
	          4,
	          options_string,
	          3 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the luksdetools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	size_t iterator     = 0;
	size_t read_count   = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	luksdetools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	luksdetools_getopt_wrapped_fprint(
	 stdout,
	 0,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	luksdetools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 -1,
	 "",
	 "The quick brown fox",
	 19 );

	luksdetools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 20,
	 "",
	 "The quick brown fox",
	 19 );

	luksdetools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	luksdetools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping a text without indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "luksde_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	luksdetools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "luksde_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	LUKSDE_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "The quick brown fox",
	          19 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LUKSDE_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 20 ]",
	 (uint8_t) buffer[ 20 ],
	 (uint8_t) '\n' );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping a text with indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "luksde_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	luksdetools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "luksde_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	LUKSDE_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	LUKSDE_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 17 ]",
	 (uint8_t) buffer[ 17 ],
	 (uint8_t) '\t' );

	LUKSDE_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 18 ]",
	 (uint8_t) buffer[ 18 ],
	 (uint8_t) ' ' );

	LUKSDE_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 21 ]",
	 (uint8_t) buffer[ 21 ],
	 (uint8_t) ' ' );

	LUKSDE_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 22 ]",
	 (uint8_t) buffer[ 22 ],
	 (uint8_t) 'f' );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* Tests the luksdetools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 1024 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	luksdetools_getopt_usage_fprint(
	 NULL,
	 "luksdetest",
	 "Test description",
	 luksde_test_tools_getopt_options,
	 4 );

	luksdetools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 luksde_test_tools_getopt_options,
	 4 );

	luksdetools_getopt_usage_fprint(
	 stdout,
	 "luksdetest",
	 "Test description",
	 NULL,
	 4 );

	/* Test printing the usage information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "luksde_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	luksdetools_getopt_usage_fprint(
	 file_stream,
	 "luksdetest",
	 "Test description",
	 luksde_test_tools_getopt_options,
	 4 );

	luksdetools_getopt_usage_fprint(
	 file_stream,
	 "luksdetest",
	 NULL,
	 luksde_test_tools_getopt_long_options,
	 9 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "luksde_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	LUKSDE_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 6 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "key",
	                 3 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "source",
	                 6 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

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

	LUKSDE_TEST_RUN(
	 "luksdetools_getopt_get_options_string",
	 luksde_test_tools_getopt_get_options_string );

	LUKSDE_TEST_RUN(
	 "luksdetools_getopt_wrapped_fprint",
	 luksde_test_tools_getopt_wrapped_fprint );

	LUKSDE_TEST_RUN(
	 "luksdetools_getopt_usage_fprint",
	 luksde_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
