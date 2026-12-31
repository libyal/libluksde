/*
 * Tools input functions test program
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

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "luksde_test_function_hooks.h"
#include "luksde_test_libcerror.h"
#include "luksde_test_macros.h"
#include "luksde_test_memory.h"
#include "luksde_test_unused.h"

#include "../luksdetools/luksdetools_input.h"

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( LUKSDE_TEST_FUNCTION_HOOKS ) && defined( HAVE_UNISTD_H )

/* Redirects stdin to a pipe containing the specified bytes
 * Returns 1 if successful or -1 on error
 */
static int luksde_test_tools_input_redirect_stdin(
            const char *input_data,
            size_t input_data_size )
{
	int pipe_fds[ 2 ];

	ssize_t write_count = 0;

	if( pipe(
	     pipe_fds ) != 0 )
	{
		return( -1 );
	}
	if( input_data_size > 0 )
	{
		write_count = write(
		               pipe_fds[ 1 ],
		               input_data,
		               input_data_size );

		if( write_count != (ssize_t) input_data_size )
		{
			close(
			 pipe_fds[ 0 ] );
			close(
			 pipe_fds[ 1 ] );

			return( -1 );
		}
	}
	close(
	 pipe_fds[ 1 ] );

	if( dup2(
	     pipe_fds[ 0 ],
	     STDIN_FILENO ) == -1 )
	{
		close(
		 pipe_fds[ 0 ] );

		return( -1 );
	}
	close(
	 pipe_fds[ 0 ] );

	clearerr(
	 stdin );

	return( 1 );
}

#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( LUKSDE_TEST_FUNCTION_HOOKS ) && defined( HAVE_UNISTD_H ) */

/* Tests the luksdetools_prompt_for_password function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_tools_input_prompt_for_password(
     void )
{
	system_character_t password[ 64 ];

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( LUKSDE_TEST_FUNCTION_HOOKS ) && defined( HAVE_UNISTD_H )
	FILE *file_stream        = NULL;
#endif
	libcerror_error_t *error = NULL;
	int result               = 0;

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( LUKSDE_TEST_FUNCTION_HOOKS ) && defined( HAVE_UNISTD_H )
	int saved_stdin_fd       = -1;
#endif

	/* Test error cases
	 */
	result = luksdetools_prompt_for_password(
	          stdout,
	          NULL,
	          password,
	          64,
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

	result = luksdetools_prompt_for_password(
	          stdout,
	          _SYSTEM_STRING( "Password" ),
	          NULL,
	          64,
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

	result = luksdetools_prompt_for_password(
	          stdout,
	          _SYSTEM_STRING( "Password" ),
	          password,
	          16,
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

	result = luksdetools_prompt_for_password(
	          stdout,
	          _SYSTEM_STRING( "Password" ),
	          password,
	          (size_t) SSIZE_MAX + 1,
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

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( LUKSDE_TEST_FUNCTION_HOOKS ) && defined( HAVE_UNISTD_H )
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "luksde_test_tools_input.log" ),
	               FILE_STREAM_OPEN_WRITE );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	saved_stdin_fd = dup(
	                  STDIN_FILENO );

	LUKSDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "saved_stdin_fd",
	 saved_stdin_fd,
	 -1 );

	/* Test tcgetattr failing
	 */
	luksde_test_tcgetattr_attempts_before_fail = 0;

	result = luksdetools_prompt_for_password(
	          file_stream,
	          _SYSTEM_STRING( "Password" ),
	          password,
	          64,
	          &error );

	if( luksde_test_tcgetattr_attempts_before_fail != -1 )
	{
		luksde_test_tcgetattr_attempts_before_fail = -1;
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
	luksde_test_tcgetattr_force_success = 1;
	luksde_test_tcsetattr_force_success = 1;

#if defined( HAVE_LUKSDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	/* Test memory_copy failing
	 */
	luksde_test_memcpy_attempts_before_fail = 0;

	result = luksdetools_prompt_for_password(
	          file_stream,
	          _SYSTEM_STRING( "Password" ),
	          password,
	          64,
	          &error );

	if( luksde_test_memcpy_attempts_before_fail != -1 )
	{
		luksde_test_memcpy_attempts_before_fail = -1;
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
#endif /* defined( HAVE_LUKSDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	/* Test tcsetattr failing when setting echo-off mode
	 */
	luksde_test_tcsetattr_attempts_before_fail = 0;

	result = luksdetools_prompt_for_password(
	          file_stream,
	          _SYSTEM_STRING( "Password" ),
	          password,
	          64,
	          &error );

	if( luksde_test_tcsetattr_attempts_before_fail != -1 )
	{
		luksde_test_tcsetattr_attempts_before_fail = -1;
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
	/* Test regular password terminated by newline
	 */
	result = luksde_test_tools_input_redirect_stdin(
	          "secret\n",
	          7 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = luksdetools_prompt_for_password(
	          file_stream,
	          _SYSTEM_STRING( "Password" ),
	          password,
	          64,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          password,
	          _SYSTEM_STRING( "secret" ),
	          7 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test password with backspaces and carriage return
	 */
	result = luksde_test_tools_input_redirect_stdin(
	          "ab\x08\x08\x08xyz\r",
	          9 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = luksdetools_prompt_for_password(
	          file_stream,
	          _SYSTEM_STRING( "Password" ),
	          password,
	          64,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          password,
	          _SYSTEM_STRING( "xyz" ),
	          4 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test password terminated by EOF
	 */
	result = luksde_test_tools_input_redirect_stdin(
	          "eofpw",
	          5 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = luksdetools_prompt_for_password(
	          file_stream,
	          _SYSTEM_STRING( "Password" ),
	          password,
	          64,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          password,
	          _SYSTEM_STRING( "eofpw" ),
	          6 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test password too long for buffer
	 */
	result = luksde_test_tools_input_redirect_stdin(
	          "0123456789012345678901234567890123456789",
	          40 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = luksdetools_prompt_for_password(
	          file_stream,
	          _SYSTEM_STRING( "Password" ),
	          password,
	          32,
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

	/* Drain remaining buffered bytes from stdin
	 */
	while( getchar() != EOF )
	{
	}
	/* Test tcsetattr failing when restoring original mode
	 */
	result = luksde_test_tools_input_redirect_stdin(
	          "ok\n",
	          3 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	luksde_test_tcsetattr_attempts_before_fail = 1;

	result = luksdetools_prompt_for_password(
	          file_stream,
	          _SYSTEM_STRING( "Password" ),
	          password,
	          64,
	          &error );

	if( luksde_test_tcsetattr_attempts_before_fail != -1 )
	{
		luksde_test_tcsetattr_attempts_before_fail = -1;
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
	luksde_test_tcgetattr_force_success = 0;
	luksde_test_tcsetattr_force_success = 0;

	dup2(
	 saved_stdin_fd,
	 STDIN_FILENO );
	close(
	 saved_stdin_fd );

	saved_stdin_fd = -1;

	clearerr(
	 stdin );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( LUKSDE_TEST_FUNCTION_HOOKS ) && defined( HAVE_UNISTD_H ) */

	return( 1 );

on_error:
#if !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( LUKSDE_TEST_FUNCTION_HOOKS ) && defined( HAVE_UNISTD_H )
	luksde_test_tcgetattr_attempts_before_fail = -1;
	luksde_test_tcsetattr_attempts_before_fail = -1;
	luksde_test_tcgetattr_force_success        = 0;
	luksde_test_tcsetattr_force_success        = 0;

	if( saved_stdin_fd != -1 )
	{
		dup2(
		 saved_stdin_fd,
		 STDIN_FILENO );
		close(
		 saved_stdin_fd );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	 "luksdetools_prompt_for_password",
	 luksde_test_tools_input_prompt_for_password );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
