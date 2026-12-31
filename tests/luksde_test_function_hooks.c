/*
 * Function hooks for testing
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
#include <memory.h>
#include <types.h>

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#if defined( HAVE_STDIO_H )
#include <stdio.h>
#endif

#if defined( HAVE_TERMIOS_H )
#include <termios.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define LUKSDE_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>
#include <stdarg.h>

#if defined( LUKSDE_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef LUKSDE_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "luksde_test_function_hooks.h"

#if defined( LUKSDE_TEST_FUNCTION_HOOKS )

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

static int (*luksde_test_real_vfprintf)( FILE *, const char *, va_list ) = NULL;
int luksde_test_fprintf_attempts_before_fail                             = -1;

/* Custom fprintf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of characters printed or -1 on error
 */
int fprintf(
     FILE *stream,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( luksde_test_real_vfprintf == NULL )
	{
		luksde_test_real_vfprintf = dlsym(
		                             RTLD_NEXT,
		                             "vfprintf" );

		if( luksde_test_real_vfprintf == NULL )
		{
			return( -1 );
		}
	}
	if( luksde_test_fprintf_attempts_before_fail == 0 )
	{
		luksde_test_fprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( luksde_test_fprintf_attempts_before_fail > 0 )
	{
		luksde_test_fprintf_attempts_before_fail--;
	}
	va_start(
	 argument_list,
	 format );

	result = luksde_test_real_vfprintf(
	          stream,
	          format,
	          argument_list );

	va_end(
	 argument_list );

	return( result );
}

static int (*luksde_test_real_fclose)( FILE * ) = NULL;
int luksde_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or EOF on error
 */
int fclose(
     FILE *stream )
{
	if( luksde_test_real_fclose == NULL )
	{
		luksde_test_real_fclose = dlsym(
		                           RTLD_NEXT,
		                           "fclose" );

		if( luksde_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( luksde_test_fclose_attempts_before_fail == 0 )
	{
		luksde_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( luksde_test_fclose_attempts_before_fail > 0 )
	{
		luksde_test_fclose_attempts_before_fail--;
	}
	return( luksde_test_real_fclose(
	         stream ) );
}

#if defined( HAVE_SIGNAL_H )

/* The type of a signal handler function
 */
typedef void (*luksde_test_sighandler_t)( int );

static luksde_test_sighandler_t (*luksde_test_real_signal)( int, luksde_test_sighandler_t ) = NULL;
int luksde_test_signal_attempts_before_fail                                                 = -1;

/* Custom signal for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the previous handler on success or SIG_ERR on error
 */
luksde_test_sighandler_t signal(
                          int signum,
                          luksde_test_sighandler_t handler )
{
	if( luksde_test_real_signal == NULL )
	{
		luksde_test_real_signal = dlsym(
		                           RTLD_NEXT,
		                           "signal" );

		if( luksde_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( luksde_test_signal_attempts_before_fail == 0 )
	{
		luksde_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( luksde_test_signal_attempts_before_fail > 0 )
	{
		luksde_test_signal_attempts_before_fail--;
	}
	return( luksde_test_real_signal(
	         signum,
	         handler ) );
}

#endif /* defined( HAVE_SIGNAL_H ) */

#if defined( HAVE_TERMIOS_H )

static int (*luksde_test_real_tcgetattr)( int, struct termios * ) = NULL;
int luksde_test_tcgetattr_attempts_before_fail                    = -1;
int luksde_test_tcgetattr_force_success                           = 0;

/* Custom tcgetattr for testing function error and terminal-less cases
 * Returns 0 on success or -1 on error
 */
int tcgetattr(
     int fd,
     struct termios *termios_p )
{
	if( luksde_test_real_tcgetattr == NULL )
	{
		luksde_test_real_tcgetattr = dlsym(
		                              RTLD_NEXT,
		                              "tcgetattr" );

		if( luksde_test_real_tcgetattr == NULL )
		{
			return( -1 );
		}
	}
	if( luksde_test_tcgetattr_attempts_before_fail == 0 )
	{
		luksde_test_tcgetattr_attempts_before_fail = -1;

		return( -1 );
	}
	else if( luksde_test_tcgetattr_attempts_before_fail > 0 )
	{
		luksde_test_tcgetattr_attempts_before_fail--;
	}
	if( luksde_test_tcgetattr_force_success != 0 )
	{
		if( termios_p != NULL )
		{
			if( memory_set(
			     termios_p,
			     0,
			     sizeof( struct termios ) ) == NULL )
			{
				return( -1 );
			}
		}
		return( 0 );
	}
	return( luksde_test_real_tcgetattr(
	         fd,
	         termios_p ) );
}

static int (*luksde_test_real_tcsetattr)( int, int, const struct termios * ) = NULL;
int luksde_test_tcsetattr_attempts_before_fail                               = -1;
int luksde_test_tcsetattr_force_success                                      = 0;

/* Custom tcsetattr for testing function error and terminal-less cases
 * Returns 0 on success or -1 on error
 */
int tcsetattr(
     int fd,
     int optional_actions,
     const struct termios *termios_p )
{
	if( luksde_test_real_tcsetattr == NULL )
	{
		luksde_test_real_tcsetattr = dlsym(
		                              RTLD_NEXT,
		                              "tcsetattr" );

		if( luksde_test_real_tcsetattr == NULL )
		{
			return( -1 );
		}
	}
	if( luksde_test_tcsetattr_attempts_before_fail == 0 )
	{
		luksde_test_tcsetattr_attempts_before_fail = -1;

		return( -1 );
	}
	else if( luksde_test_tcsetattr_attempts_before_fail > 0 )
	{
		luksde_test_tcsetattr_attempts_before_fail--;
	}
	if( luksde_test_tcsetattr_force_success != 0 )
	{
		return( 0 );
	}
	return( luksde_test_real_tcsetattr(
	         fd,
	         optional_actions,
	         termios_p ) );
}

#endif /* defined( HAVE_TERMIOS_H ) */

#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* defined( LUKSDE_TEST_FUNCTION_HOOKS ) */
