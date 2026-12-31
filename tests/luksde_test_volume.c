/*
 * Library volume type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_SYS_TIME_H )
#include <sys/time.h>
#endif

#include <time.h>

#include "luksde_test_functions.h"
#include "luksde_test_getopt.h"
#include "luksde_test_libbfio.h"
#include "luksde_test_libcerror.h"
#include "luksde_test_libluksde.h"
#include "luksde_test_macros.h"
#include "luksde_test_memory.h"

#include "../libluksde/libluksde_definitions.h"
#include "../libluksde/libluksde_key_slot.h"
#include "../libluksde/libluksde_volume.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make luksde_test_volume generate verbose output
#define LUKSDE_TEST_VOLUME_VERBOSE
 */

#define LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE	4096

#if !defined( LIBLUKSDE_HAVE_BFIO )

LIBLUKSDE_EXTERN \
int libluksde_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBLUKSDE_EXTERN \
int libluksde_volume_open_file_io_handle(
     libluksde_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libluksde_error_t **error );

#endif /* !defined( LIBLUKSDE_HAVE_BFIO ) */

/* Creates and opens a source volume
 * Returns 1 if successful or -1 on error
 */
int luksde_test_volume_open_source(
     libluksde_volume_t **volume,
     libbfio_handle_t *file_io_handle,
     const system_character_t *password,
     libcerror_error_t **error )
{
	static char *function = "luksde_test_volume_open_source";
	size_t string_length  = 0;
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libluksde_volume_initialize(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize volume.",
		 function );

		goto on_error;
	}
	if( password != NULL )
	{
		string_length = system_string_length(
		                 password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libluksde_volume_set_utf16_password(
		          *volume,
		          (uint16_t *) password,
		          string_length,
		          error );
#else
		result = libluksde_volume_set_utf8_password(
		          *volume,
		          (uint8_t *) password,
		          string_length,
		          error );
#endif
		if( result != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
			 "%s: unable to set password.",
			 function );

			goto on_error;
		}
	}
	result = libluksde_volume_open_file_io_handle(
	          *volume,
	          file_io_handle,
	          LIBLUKSDE_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open volume.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *volume != NULL )
	{
		libluksde_volume_free(
		 volume,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source volume
 * Returns 1 if successful or -1 on error
 */
int luksde_test_volume_close_source(
     libluksde_volume_t **volume,
     libcerror_error_t **error )
{
	static char *function = "luksde_test_volume_close_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( libluksde_volume_close(
	     *volume,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close volume.",
		 function );

		result = -1;
	}
	if( libluksde_volume_free(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free volume.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libluksde_volume_initialize function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libluksde_volume_t *volume      = NULL;
	int result                      = 0;

#if defined( HAVE_LUKSDE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 3;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libluksde_volume_initialize(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_free(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libluksde_volume_initialize(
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

	volume = (libluksde_volume_t *) 0x12345678UL;

	result = libluksde_volume_initialize(
	          &volume,
	          &error );

	volume = NULL;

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

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libluksde_volume_initialize with malloc failing
		 */
		luksde_test_malloc_attempts_before_fail = test_number;

		result = libluksde_volume_initialize(
		          &volume,
		          &error );

		if( luksde_test_malloc_attempts_before_fail != -1 )
		{
			luksde_test_malloc_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libluksde_volume_free(
				 &volume,
				 NULL );
			}
		}
		else
		{
			LUKSDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			LUKSDE_TEST_ASSERT_IS_NULL(
			 "volume",
			 volume );

			LUKSDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libluksde_volume_initialize with memset failing
		 */
		luksde_test_memset_attempts_before_fail = test_number;

		result = libluksde_volume_initialize(
		          &volume,
		          &error );

		if( luksde_test_memset_attempts_before_fail != -1 )
		{
			luksde_test_memset_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libluksde_volume_free(
				 &volume,
				 NULL );
			}
		}
		else
		{
			LUKSDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			LUKSDE_TEST_ASSERT_IS_NULL(
			 "volume",
			 volume );

			LUKSDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_LUKSDE_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libluksde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libluksde_volume_free function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_free(
     void )
{
	libcerror_error_t *error   = NULL;
	libluksde_volume_t *volume = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = libluksde_volume_free(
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

#if defined( HAVE_LUKSDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	/* Test libluksde_volume_free with memset failing while clearing user password
	 */
	result = libluksde_volume_initialize(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_set_utf8_password(
	          volume,
	          (const uint8_t *) "test password",
	          13,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	luksde_test_memset_attempts_before_fail = 0;

	result = libluksde_volume_free(
	          &volume,
	          &error );

	if( luksde_test_memset_attempts_before_fail != -1 )
	{
		luksde_test_memset_attempts_before_fail = -1;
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libluksde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT )

/* Tests the libluksde_internal_volume_open_read_keys function
 * with a number of PBKDF2 iterations that exceeds the maximum value
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_open_read_keys_huge_iterations(
     void )
{
	uint8_t master_key_validation_hash[ 20 ] = {
		0xf9, 0x86, 0x08, 0x16, 0xbd, 0xe7, 0x69, 0xc2, 0x5c, 0x74,
		0x8b, 0xe0, 0xc4, 0x42, 0x34, 0xed, 0xb2, 0x0b, 0x5a, 0x11 };

	libcerror_error_t *error                     = NULL;
	libluksde_internal_volume_t *internal_volume = NULL;
	libluksde_key_slot_t *key_slot               = NULL;
	libluksde_volume_header_t *volume_header     = NULL;
	libluksde_volume_t *volume                   = NULL;
	int entry_index                              = 0;
	int key_slot_index                           = 0;
	int result                                   = 0;

	/* Initialize test
	 */
	result = libluksde_volume_initialize(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_header_initialize(
	          &volume_header,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_header",
	 volume_header );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_volume = (libluksde_internal_volume_t *) volume;

	/* Construct a volume with a master key set and a header
	 * with an untrusted number of iterations that would make
	 * a single key derivation unbounded
	 */
	if( memory_set(
	     internal_volume->master_key,
	     0x01,
	     32 ) == NULL )
	{
		goto on_error;
	}
	internal_volume->master_key_size          = 32;
	internal_volume->volume_master_key_is_set = 1;

	if( memory_set(
	     volume_header->master_key_salt,
	     0x00,
	     32 ) == NULL )
	{
		goto on_error;
	}
	/* The master key validation hash matches the master key and
	 * header salt with 1,048,576 (LIBLUKSDE_PASSWORD_PBKDF2_MAXIMUM_ITERATIONS + 1)
	 * SHA-1 iterations, so the only reason for a key derivation failure
	 * is the number of iterations exceeding the maximum value
	 */
	if( memory_copy(
	     volume_header->master_key_validation_hash,
	     master_key_validation_hash,
	     20 ) == NULL )
	{
		goto on_error;
	}
	volume_header->hashing_method                  = LIBLUKSDE_HASHING_METHOD_SHA1;
	volume_header->encryption_method               = LIBLUKSDE_ENCRYPTION_METHOD_AES;
	volume_header->encryption_chaining_mode        = LIBLUKSDE_ENCRYPTION_CHAINING_MODE_CBC;
	volume_header->master_key_number_of_iterations = LIBLUKSDE_PASSWORD_PBKDF2_MAXIMUM_ITERATIONS + 1;
	internal_volume->volume_header                 = volume_header;

	/* Test error case where the number of master key iterations
	 * exceeds the maximum value
	 */
	result = libluksde_internal_volume_open_read_keys(
	          internal_volume,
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

	/* Construct a volume with a user password set and key slots
	 * with an untrusted number of iterations that would make a
	 * single key derivation unbounded
	 */
	internal_volume->volume_master_key_is_set = 0;

	result = libluksde_volume_set_utf8_password(
	          volume,
	          (const uint8_t *) "password",
	          8,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( key_slot_index = 0;
	     key_slot_index < 8;
	     key_slot_index++ )
	{
		result = libluksde_key_slot_initialize(
		          &key_slot,
		          &error );

		if( result != 1 )
		{
			goto on_error;
		}
		if( memory_set(
		     key_slot->salt,
		     0x00,
		     32 ) == NULL )
		{
			goto on_error;
		}
		key_slot->state                = 0x00ac71f3;
		key_slot->number_of_iterations = LIBLUKSDE_PASSWORD_PBKDF2_MAXIMUM_ITERATIONS + 1;
		key_slot->number_of_stripes    = 1;
		key_slot->key_material_offset  = 0;

		result = libcdata_array_append_entry(
		          volume_header->key_slots_array,
		          &entry_index,
		          (intptr_t *) key_slot,
		          &error );

		if( result != 1 )
		{
			goto on_error;
		}
		key_slot = NULL;
	}

	/* Test error case where the number of key slot iterations
	 * exceeds the maximum value
	 */
	result = libluksde_internal_volume_open_read_keys(
	          internal_volume,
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
	internal_volume->volume_header = NULL;
	result = libluksde_volume_header_free(
	          &volume_header,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "volume_header",
	 volume_header );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_free(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( key_slot != NULL )
	{
		libluksde_key_slot_free(
		 &key_slot,
		 NULL );
	}
	if( volume_header != NULL )
	{
		if( volume != NULL )
		{
			( ( (libluksde_internal_volume_t *) volume )->volume_header ) = NULL;
		}
		libluksde_volume_header_free(
		 &volume_header,
		 NULL );
	}
	if( volume != NULL )
	{
		libluksde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libluksde_internal_volume_open_read function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_internal_volume_open_read(
     void )
{
	uint8_t volume_data[ 8192 ];

	libbfio_handle_t *file_io_handle              = NULL;
	libcerror_error_t *error                      = NULL;
	libluksde_internal_volume_t *internal_volume  = NULL;
	libluksde_io_handle_t *saved_io_handle        = NULL;
	libluksde_volume_t *volume                    = NULL;
	uint16_t saved_bytes_per_sector               = 0;
	int result                                    = 0;

	/* Initialize test
	 */
	if( memory_set(
	     volume_data,
	     0,
	     8192 ) == NULL )
	{
		goto on_error;
	}
	volume_data[ 0 ] = 'L';
	volume_data[ 1 ] = 'U';
	volume_data[ 2 ] = 'K';
	volume_data[ 3 ] = 'S';
	volume_data[ 4 ] = 0xba;
	volume_data[ 5 ] = 0xbe;

	byte_stream_copy_from_uint16_big_endian(
	 &( volume_data[ 6 ] ),
	 1 );

	if( memory_copy(
	     &( volume_data[ 8 ] ),
	     "aes",
	     4 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( volume_data[ 40 ] ),
	     "cbc-plain64",
	     12 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( volume_data[ 72 ] ),
	     "sha1",
	     5 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_big_endian(
	 &( volume_data[ 104 ] ),
	 8 );

	byte_stream_copy_from_uint32_big_endian(
	 &( volume_data[ 108 ] ),
	 32 );

	byte_stream_copy_from_uint32_big_endian(
	 &( volume_data[ 164 ] ),
	 1 );

	if( memory_copy(
	     &( volume_data[ 168 ] ),
	     "228143ca-a7b2-4062-985e-2f7ba89a27ce",
	     37 ) == NULL )
	{
		goto on_error;
	}
	result = luksde_test_open_file_io_handle(
	          &file_io_handle,
	          volume_data,
	          8192,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_initialize(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_volume = (libluksde_internal_volume_t *) volume;

	/* Test error cases
	 */
	result = libluksde_internal_volume_open_read(
	          NULL,
	          file_io_handle,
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

	saved_io_handle            = internal_volume->io_handle;
	internal_volume->io_handle = NULL;

	result = libluksde_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          &error );

	internal_volume->io_handle = saved_io_handle;
	saved_io_handle            = NULL;

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	saved_bytes_per_sector                       = internal_volume->io_handle->bytes_per_sector;
	internal_volume->io_handle->bytes_per_sector = 0;

	result = libluksde_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          &error );

	internal_volume->io_handle->bytes_per_sector = saved_bytes_per_sector;

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libluksde_internal_volume_open_read(
	          internal_volume,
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

	/* Test invalid signature
	 */
	volume_data[ 0 ] = 'X';

	result = libluksde_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          &error );

	volume_data[ 0 ] = 'L';

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test invalid master key size (0)
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( volume_data[ 108 ] ),
	 0 );

	result = libluksde_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          &error );

	byte_stream_copy_from_uint32_big_endian(
	 &( volume_data[ 108 ] ),
	 32 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test invalid encrypted volume start sector out of bounds
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( volume_data[ 104 ] ),
	 100 );

	result = libluksde_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          &error );

	byte_stream_copy_from_uint32_big_endian(
	 &( volume_data[ 104 ] ),
	 8 );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular case
	 */
	result = libluksde_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test already-set volume_header error case
	 */
	result = libluksde_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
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

	/* Test already-set sector_data_vector error case (with volume_header cleared)
	 */
	result = libluksde_volume_header_free(
	          &( internal_volume->volume_header ),
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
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
	result = libluksde_sector_data_vector_free(
	          &( internal_volume->sector_data_vector ),
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "internal_volume->sector_data_vector",
	 internal_volume->sector_data_vector );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_free(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	if( volume != NULL )
	{
		internal_volume = (libluksde_internal_volume_t *) volume;

		if( internal_volume->sector_data_vector != NULL )
		{
			libluksde_sector_data_vector_free(
			 &( internal_volume->sector_data_vector ),
			 NULL );
		}
		if( internal_volume->encryption_context != NULL )
		{
			libluksde_encryption_context_free(
			 &( internal_volume->encryption_context ),
			 NULL );
		}
		if( internal_volume->volume_header != NULL )
		{
			libluksde_volume_header_free(
			 &( internal_volume->volume_header ),
			 NULL );
		}
		libluksde_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libluksde_internal_volume_open_read_keys and
 * libluksde_internal_volume_unlock functions
 * Returns 1 if successful or 0 if not
 */
int luksde_test_internal_volume_open_read_keys(
     void )
{
	uint8_t valid_master_key_hash[ 20 ] = {
		0xb8, 0x42, 0x84, 0xf9, 0x82, 0x56, 0x10, 0x6b, 0xfc, 0xb8,
		0xb4, 0x49, 0xf4, 0xef, 0xe7, 0xfa, 0x09, 0x51, 0xa3, 0xd8 };
	uint8_t key_material_buffer[ 512 ];

	libbfio_handle_t *file_io_handle             = NULL;
	libcerror_error_t *error                     = NULL;
	libluksde_internal_volume_t *internal_volume = NULL;
	libluksde_io_handle_t *saved_io_handle       = NULL;
	libluksde_key_slot_t *key_slot               = NULL;
	libluksde_volume_header_t *volume_header     = NULL;
	libluksde_volume_t *volume                   = NULL;
	uint16_t saved_bytes_per_sector              = 0;
	int entry_index                              = 0;
	int key_slot_index                           = 0;
	int result                                   = 0;

#if defined( HAVE_LUKSDE_TEST_MEMORY )
	int number_of_malloc_fail_tests              = 5;
	int test_number                              = 0;
#if defined( OPTIMIZATION_DISABLED )
	int number_of_memset_fail_tests              = 5;
#endif
#endif

	/* Initialize test
	 */
	if( memory_set(
	     key_material_buffer,
	     0xaa,
	     512 ) == NULL )
	{
		goto on_error;
	}
	result = libluksde_volume_initialize(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_volume = (libluksde_internal_volume_t *) volume;

	/* Test error cases of libluksde_internal_volume_unlock
	 */
	result = libluksde_internal_volume_unlock(
	          NULL,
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

	/* Test error cases of libluksde_internal_volume_open_read_keys
	 */
	result = libluksde_internal_volume_open_read_keys(
	          NULL,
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

	saved_io_handle            = internal_volume->io_handle;
	internal_volume->io_handle = NULL;

	result = libluksde_internal_volume_open_read_keys(
	          internal_volume,
	          NULL,
	          &error );

	internal_volume->io_handle = saved_io_handle;
	saved_io_handle            = NULL;

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	saved_bytes_per_sector                       = internal_volume->io_handle->bytes_per_sector;
	internal_volume->io_handle->bytes_per_sector = 0;

	result = libluksde_internal_volume_open_read_keys(
	          internal_volume,
	          NULL,
	          &error );

	internal_volume->io_handle->bytes_per_sector = saved_bytes_per_sector;

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_volume->master_key_size = 24;

	result = libluksde_internal_volume_open_read_keys(
	          internal_volume,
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

	internal_volume->master_key_size = 32;

	/* Missing volume header
	 */
	result = libluksde_internal_volume_open_read_keys(
	          internal_volume,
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

	/* Initialize volume header for master key tests
	 */
	result = libluksde_volume_header_initialize(
	          &volume_header,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_header",
	 volume_header );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( memory_set(
	     internal_volume->master_key,
	     0x01,
	     32 ) == NULL )
	{
		goto on_error;
	}
	if( memory_set(
	     volume_header->master_key_salt,
	     0x00,
	     32 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     volume_header->master_key_validation_hash,
	     valid_master_key_hash,
	     20 ) == NULL )
	{
		goto on_error;
	}
	volume_header->hashing_method                  = LIBLUKSDE_HASHING_METHOD_SHA1;
	volume_header->encryption_method               = LIBLUKSDE_ENCRYPTION_METHOD_AES;
	volume_header->encryption_chaining_mode        = LIBLUKSDE_ENCRYPTION_CHAINING_MODE_CBC;
	volume_header->initialization_vector_mode      = LIBLUKSDE_INITIALIZATION_VECTOR_MODE_PLAIN64;
	volume_header->master_key_number_of_iterations = 1;
	internal_volume->volume_header                 = volume_header;
	internal_volume->volume_master_key_is_set      = 1;

	/* Test valid master key unlock
	 */
	result = libluksde_internal_volume_open_read_keys(
	          internal_volume,
	          NULL,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "internal_volume->encryption_context",
	 internal_volume->encryption_context );

	result = libluksde_encryption_context_free(
	          &( internal_volume->encryption_context ),
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test master key validation mismatch
	 */
	volume_header->master_key_validation_hash[ 0 ] ^= 0xff;
	internal_volume->volume_master_key_is_set       = 1;

	result = libluksde_internal_volume_open_read_keys(
	          internal_volume,
	          NULL,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test key slot edge cases with user password
	 */
	result = libluksde_volume_set_utf8_password(
	          volume,
	          (const uint8_t *) "password",
	          8,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( key_slot_index = 0;
	     key_slot_index < 8;
	     key_slot_index++ )
	{
		result = libluksde_key_slot_initialize(
		          &key_slot,
		          &error );

		if( result != 1 )
		{
			goto on_error;
		}
		if( memory_set(
		     key_slot->salt,
		     0x00,
		     32 ) == NULL )
		{
			goto on_error;
		}
		if( key_slot_index == 0 )
		{
			key_slot->state                = 0x00ac71f3;
			key_slot->number_of_iterations = 1;
			key_slot->number_of_stripes    = 0;
			key_slot->key_material_offset  = 0;
		}
		result = libcdata_array_append_entry(
		          volume_header->key_slots_array,
		          &entry_index,
		          (intptr_t *) key_slot,
		          &error );

		if( result != 1 )
		{
			goto on_error;
		}
		key_slot = NULL;
	}
	/* Test number_of_stripes == 0 error
	 */
	result = libluksde_internal_volume_open_read_keys(
	          internal_volume,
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

	/* Test key_material_size not a multiple of bytes_per_sector
	 */
	result = libcdata_array_get_entry_by_index(
	          volume_header->key_slots_array,
	          0,
	          (intptr_t **) &key_slot,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	key_slot->number_of_stripes   = 1;
	key_slot->key_material_offset = 0;
	key_slot                      = NULL;

	result = libluksde_internal_volume_open_read_keys(
	          internal_volume,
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

	/* Test key material read failure (file_io_handle too short)
	 */
	result = luksde_test_open_file_io_handle(
	          &file_io_handle,
	          key_material_buffer,
	          64,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_entry_by_index(
	          volume_header->key_slots_array,
	          0,
	          (intptr_t **) &key_slot,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	key_slot->number_of_stripes   = 16;
	key_slot->key_material_offset = 0;
	key_slot                      = NULL;

	result = libluksde_internal_volume_open_read_keys(
	          internal_volume,
	          file_io_handle,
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

	result = luksde_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test full key slot decrypt/merge path with wrong password (returns 0)
	 */
	result = luksde_test_open_file_io_handle(
	          &file_io_handle,
	          key_material_buffer,
	          512,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_entry_by_index(
	          volume_header->key_slots_array,
	          0,
	          (intptr_t **) &key_slot,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	key_slot->key_material_offset = 0;
	key_slot                      = NULL;

	result = libluksde_internal_volume_open_read_keys(
	          internal_volume,
	          file_io_handle,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = luksde_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test ARC4 key slot decryption path
	 */
	volume_header->encryption_method = LIBLUKSDE_ENCRYPTION_METHOD_ARC4;

	result = luksde_test_open_file_io_handle(
	          &file_io_handle,
	          key_material_buffer,
	          512,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_entry_by_index(
	          volume_header->key_slots_array,
	          0,
	          (intptr_t **) &key_slot,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	key_slot->key_material_offset = 0;
	key_slot                      = NULL;

	result = libluksde_internal_volume_open_read_keys(
	          internal_volume,
	          file_io_handle,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	volume_header->encryption_method = LIBLUKSDE_ENCRYPTION_METHOD_AES;

#if defined( HAVE_LUKSDE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libluksde_internal_volume_open_read_keys with malloc failing
		 */
		result = libcdata_array_get_entry_by_index(
		          volume_header->key_slots_array,
		          0,
		          (intptr_t **) &key_slot,
		          &error );

		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		key_slot->key_material_offset = 0;
		key_slot                      = NULL;

		luksde_test_malloc_attempts_before_fail = test_number;

		result = libluksde_internal_volume_open_read_keys(
		          internal_volume,
		          file_io_handle,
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
	}
#if defined( OPTIMIZATION_DISABLED )

	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libluksde_internal_volume_open_read_keys with memset failing
		 */
		result = libcdata_array_get_entry_by_index(
		          volume_header->key_slots_array,
		          0,
		          (intptr_t **) &key_slot,
		          &error );

		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		key_slot->key_material_offset = 0;
		key_slot                      = NULL;

		luksde_test_memset_attempts_before_fail = test_number;

		result = libluksde_internal_volume_open_read_keys(
		          internal_volume,
		          file_io_handle,
		          &error );

		if( luksde_test_memset_attempts_before_fail != -1 )
		{
			luksde_test_memset_attempts_before_fail = -1;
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
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_LUKSDE_TEST_MEMORY ) */

	result = luksde_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test encryption context initialization failure when master key is valid
	 */
	volume_header->master_key_validation_hash[ 0 ] ^= 0xff;
	volume_header->encryption_method                = 0;
	internal_volume->volume_master_key_is_set       = 1;

	result = libluksde_internal_volume_open_read_keys(
	          internal_volume,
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
	internal_volume->volume_header = NULL;

	result = libluksde_volume_header_free(
	          &volume_header,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "volume_header",
	 volume_header );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_free(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( key_slot != NULL )
	{
		libluksde_key_slot_free(
		 &key_slot,
		 NULL );
	}
	if( volume_header != NULL )
	{
		if( volume != NULL )
		{
			( ( (libluksde_internal_volume_t *) volume )->volume_header ) = NULL;
		}
		libluksde_volume_header_free(
		 &volume_header,
		 NULL );
	}
	if( volume != NULL )
	{
		libluksde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libluksde_internal_volume_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_internal_volume_seek_offset(
     libluksde_volume_t *volume )
{
	libcerror_error_t *error                     = NULL;
	libluksde_internal_volume_t *internal_volume = NULL;
	libluksde_io_handle_t *saved_io_handle       = NULL;
	off64_t offset                               = 0;
	uint8_t saved_is_locked                      = 0;

	internal_volume = (libluksde_internal_volume_t *) volume;

	/* Test regular cases
	 */
	offset = libluksde_internal_volume_seek_offset(
	          internal_volume,
	          0,
	          SEEK_SET,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libluksde_internal_volume_seek_offset(
	          internal_volume,
	          512,
	          SEEK_CUR,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 512 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libluksde_internal_volume_seek_offset(
	          internal_volume,
	          0,
	          SEEK_END,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) internal_volume->io_handle->encrypted_volume_size );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libluksde_internal_volume_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	saved_is_locked            = internal_volume->is_locked;
	internal_volume->is_locked = 1;

	offset = libluksde_internal_volume_seek_offset(
	          internal_volume,
	          0,
	          SEEK_SET,
	          &error );

	internal_volume->is_locked = saved_is_locked;

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	saved_io_handle            = internal_volume->io_handle;
	internal_volume->io_handle = NULL;

	offset = libluksde_internal_volume_seek_offset(
	          internal_volume,
	          0,
	          SEEK_SET,
	          &error );

	internal_volume->io_handle = saved_io_handle;
	saved_io_handle            = NULL;

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libluksde_internal_volume_seek_offset(
	          internal_volume,
	          0,
	          -1,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libluksde_internal_volume_seek_offset(
	          internal_volume,
	          -1,
	          SEEK_SET,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Reset offset to 0
	 */
	offset = libluksde_internal_volume_seek_offset(
	          internal_volume,
	          0,
	          SEEK_SET,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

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
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT ) */

/* Tests the libluksde_volume_open function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_open(
     const system_character_t *source,
     const system_character_t *password )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error        = NULL;
	libluksde_volume_t *volume      = NULL;
	size_t string_length            = 0;
	int result                      = 0;

#if defined( HAVE_LUKSDE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 4;
	int test_number                 = 0;
#endif

	/* Initialize test
	 */
	result = luksde_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_initialize(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( password != NULL )
	{
		string_length = system_string_length(
		                 password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libluksde_volume_set_utf16_password(
		          volume,
		          (uint16_t *) password,
		          string_length,
		          &error );
#else
		result = libluksde_volume_set_utf8_password(
		          volume,
		          (uint8_t *) password,
		          string_length,
		          &error );
#endif
		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test open
	 */
	result = libluksde_volume_open(
	          volume,
	          narrow_source,
	          LIBLUKSDE_OPEN_READ,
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
	result = libluksde_volume_open(
	          NULL,
	          narrow_source,
	          LIBLUKSDE_OPEN_READ,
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

	result = libluksde_volume_open(
	          volume,
	          NULL,
	          LIBLUKSDE_OPEN_READ,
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

	result = libluksde_volume_open(
	          volume,
	          narrow_source,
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

	result = libluksde_volume_open(
	          volume,
	          narrow_source,
	          0,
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

	result = libluksde_volume_open(
	          volume,
	          "",
	          LIBLUKSDE_OPEN_READ,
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

	/* Test open when already opened
	 */
	result = libluksde_volume_open(
	          volume,
	          narrow_source,
	          LIBLUKSDE_OPEN_READ,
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
	result = libluksde_volume_close(
	          volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_LUKSDE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libluksde_volume_open with malloc failing
		 */
		luksde_test_malloc_attempts_before_fail = test_number;

		result = libluksde_volume_open(
		          volume,
		          narrow_source,
		          LIBLUKSDE_OPEN_READ,
		          &error );

		if( luksde_test_malloc_attempts_before_fail != -1 )
		{
			luksde_test_malloc_attempts_before_fail = -1;

			if( result == 1 )
			{
				libluksde_volume_close(
				 volume,
				 NULL );
			}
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
	}
#endif /* defined( HAVE_LUKSDE_TEST_MEMORY ) */

	result = libluksde_volume_free(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libluksde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libluksde_volume_open_wide function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_open_wide(
     const system_character_t *source,
     const system_character_t *password )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error        = NULL;
	libluksde_volume_t *volume      = NULL;
	size_t string_length            = 0;
	int result                      = 0;

#if defined( HAVE_LUKSDE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 4;
	int test_number                 = 0;
#endif

	/* Initialize test
	 */
	result = luksde_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_initialize(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( password != NULL )
	{
		string_length = system_string_length(
		                 password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libluksde_volume_set_utf16_password(
		          volume,
		          (uint16_t *) password,
		          string_length,
		          &error );
#else
		result = libluksde_volume_set_utf8_password(
		          volume,
		          (uint8_t *) password,
		          string_length,
		          &error );
#endif
		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test open
	 */
	result = libluksde_volume_open_wide(
	          volume,
	          wide_source,
	          LIBLUKSDE_OPEN_READ,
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
	result = libluksde_volume_open_wide(
	          NULL,
	          wide_source,
	          LIBLUKSDE_OPEN_READ,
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

	result = libluksde_volume_open_wide(
	          volume,
	          NULL,
	          LIBLUKSDE_OPEN_READ,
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

	result = libluksde_volume_open_wide(
	          volume,
	          wide_source,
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

	result = libluksde_volume_open_wide(
	          volume,
	          wide_source,
	          0,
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

	result = libluksde_volume_open_wide(
	          volume,
	          L"",
	          LIBLUKSDE_OPEN_READ,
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

	/* Test open when already opened
	 */
	result = libluksde_volume_open_wide(
	          volume,
	          wide_source,
	          LIBLUKSDE_OPEN_READ,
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
	result = libluksde_volume_close(
	          volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_LUKSDE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libluksde_volume_open_wide with malloc failing
		 */
		luksde_test_malloc_attempts_before_fail = test_number;

		result = libluksde_volume_open_wide(
		          volume,
		          wide_source,
		          LIBLUKSDE_OPEN_READ,
		          &error );

		if( luksde_test_malloc_attempts_before_fail != -1 )
		{
			luksde_test_malloc_attempts_before_fail = -1;

			if( result == 1 )
			{
				libluksde_volume_close(
				 volume,
				 NULL );
			}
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
	}
#endif /* defined( HAVE_LUKSDE_TEST_MEMORY ) */

	result = libluksde_volume_free(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libluksde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libluksde_volume_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_open_file_io_handle(
     const system_character_t *source,
     const system_character_t *password )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libluksde_volume_t *volume       = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_initialize(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( password != NULL )
	{
		string_length = system_string_length(
		                 password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libluksde_volume_set_utf16_password(
		          volume,
		          (uint16_t *) password,
		          string_length,
		          &error );
#else
		result = libluksde_volume_set_utf8_password(
		          volume,
		          (uint8_t *) password,
		          string_length,
		          &error );
#endif
		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases before opening volume
	 */
	result = libluksde_volume_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBLUKSDE_OPEN_READ,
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

	result = libluksde_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBLUKSDE_OPEN_READ,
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

	result = libluksde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          0,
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

	result = libluksde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBLUKSDE_ACCESS_FLAG_WRITE,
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

	/* Test open
	 */
	result = libluksde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBLUKSDE_OPEN_READ,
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
	result = libluksde_volume_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBLUKSDE_OPEN_READ,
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

	result = libluksde_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBLUKSDE_OPEN_READ,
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

	result = libluksde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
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

	result = libluksde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          0,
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

	result = libluksde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBLUKSDE_ACCESS_FLAG_WRITE,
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

	/* Test open when already opened
	 */
	result = libluksde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBLUKSDE_OPEN_READ,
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
	result = libluksde_volume_free(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( volume != NULL )
	{
		libluksde_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libluksde_volume_close function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_close(
     void )
{
	libcerror_error_t *error   = NULL;
	libluksde_volume_t *volume = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = libluksde_volume_close(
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

	result = libluksde_volume_initialize(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_close(
	          volume,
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

	result = libluksde_volume_free(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libluksde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libluksde_volume_open and libluksde_volume_close functions
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_open_close(
     const system_character_t *source,
     const system_character_t *password )
{
	libcerror_error_t *error   = NULL;
	libluksde_volume_t *volume = NULL;
	size_t string_length       = 0;
	int result                 = 0;

	/* Initialize test
	 */
	result = libluksde_volume_initialize(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( password != NULL )
	{
		string_length = system_string_length(
		                 password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libluksde_volume_set_utf16_password(
		          volume,
		          (uint16_t *) password,
		          string_length,
		          &error );
#else
		result = libluksde_volume_set_utf8_password(
		          volume,
		          (uint8_t *) password,
		          string_length,
		          &error );
#endif
		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libluksde_volume_open_wide(
	          volume,
	          source,
	          LIBLUKSDE_OPEN_READ,
	          &error );
#else
	result = libluksde_volume_open(
	          volume,
	          source,
	          LIBLUKSDE_OPEN_READ,
	          &error );
#endif

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_close(
	          volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libluksde_volume_open_wide(
	          volume,
	          source,
	          LIBLUKSDE_OPEN_READ,
	          &error );
#else
	result = libluksde_volume_open(
	          volume,
	          source,
	          LIBLUKSDE_OPEN_READ,
	          &error );
#endif

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_close(
	          volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libluksde_volume_free(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libluksde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libluksde_volume_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_signal_abort(
     libluksde_volume_t *volume )
{
	libcerror_error_t *error                     = NULL;

#if defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT )
	libluksde_internal_volume_t *internal_volume = NULL;
	libluksde_io_handle_t *saved_io_handle       = NULL;
#endif
	int result                                   = 0;

	/* Test regular cases
	 */
	result = libluksde_volume_signal_abort(
	          volume,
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
	result = libluksde_volume_signal_abort(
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

#if defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT )
	internal_volume            = (libluksde_internal_volume_t *) volume;
	saved_io_handle            = internal_volume->io_handle;
	internal_volume->io_handle = NULL;

	result = libluksde_volume_signal_abort(
	          volume,
	          &error );

	internal_volume->io_handle = saved_io_handle;
	saved_io_handle            = NULL;

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );
#endif /* defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libluksde_volume_is_locked function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_is_locked(
     libluksde_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libluksde_volume_is_locked(
	          volume,
	          &error );

	LUKSDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libluksde_volume_is_locked(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT )

/* Tests the libluksde_internal_volume_read_buffer_from_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_internal_volume_read_buffer_from_file_io_handle(
     libluksde_volume_t *volume )
{
	uint8_t buffer[ LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE ];

	libcerror_error_t *error                           = NULL;
	libluksde_internal_volume_t *internal_volume       = NULL;
	libluksde_io_handle_t *saved_io_handle             = NULL;
	libluksde_sector_data_vector_t *saved_data_vector  = NULL;
	time_t timestamp                                   = 0;
	size64_t remaining_size                            = 0;
	size64_t size                                      = 0;
	size_t read_size                                   = 0;
	ssize_t read_count                                 = 0;
	off64_t offset                                     = 0;
	off64_t read_offset                                = 0;
	off64_t saved_current_offset                       = 0;
	int number_of_tests                                = 1024;
	int random_number                                  = 0;
	int result                                         = 0;
	int test_number                                    = 0;

	internal_volume = (libluksde_internal_volume_t *) volume;

	/* Determine size
	 */
	result = libluksde_volume_get_size(
	          volume,
	          &size,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libluksde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE;

	if( size < LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE )
	{
		read_size = (size_t) size;
	}
	read_count = libluksde_internal_volume_read_buffer_from_file_io_handle(
	              (libluksde_internal_volume_t *) volume,
	              ( (libluksde_internal_volume_t *) volume )->file_io_handle,
	              buffer,
	              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              &error );

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( size > 8 )
	{
		/* Set offset to size - 8
		 */
		offset = libluksde_volume_seek_offset(
		          volume,
		          -8,
		          SEEK_END,
		          &error );

		LUKSDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) size - 8 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer on size boundary
		 */
		read_count = libluksde_internal_volume_read_buffer_from_file_io_handle(
		              (libluksde_internal_volume_t *) volume,
		              ( (libluksde_internal_volume_t *) volume )->file_io_handle,
		              buffer,
		              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
		              &error );

		LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond size boundary
		 */
		read_count = libluksde_internal_volume_read_buffer_from_file_io_handle(
		              (libluksde_internal_volume_t *) volume,
		              ( (libluksde_internal_volume_t *) volume )->file_io_handle,
		              buffer,
		              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
		              &error );

		LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	offset = libluksde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remaining_size = size;

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		LUKSDE_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		read_size = (size_t) random_number % LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE;

#if defined( LUKSDE_TEST_VOLUME_VERBOSE )
		fprintf(
		 stdout,
		 "libluksde_volume_read_buffer: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libluksde_internal_volume_read_buffer_from_file_io_handle(
		              (libluksde_internal_volume_t *) volume,
		              ( (libluksde_internal_volume_t *) volume )->file_io_handle,
		              buffer,
		              read_size,
		              &error );

		if( read_size > remaining_size )
		{
			read_size = (size_t) remaining_size;
		}
		LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libluksde_volume_get_offset(
		          volume,
		          &offset,
		          &error );

		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LUKSDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		remaining_size -= read_count;

		if( remaining_size == 0 )
		{
			offset = libluksde_volume_seek_offset(
			          volume,
			          0,
			          SEEK_SET,
			          &error );

			LUKSDE_TEST_ASSERT_EQUAL_INT64(
			 "offset",
			 offset,
			 (int64_t) 0 );

			LUKSDE_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			read_offset = 0;

			remaining_size = size;
		}
	}
	/* Reset offset to 0
	 */
	offset = libluksde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libluksde_internal_volume_read_buffer_from_file_io_handle(
	              NULL,
	              ( (libluksde_internal_volume_t *) volume )->file_io_handle,
	              buffer,
	              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              &error );

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libluksde_internal_volume_read_buffer_from_file_io_handle(
	              (libluksde_internal_volume_t *) volume,
	              ( (libluksde_internal_volume_t *) volume )->file_io_handle,
	              NULL,
	              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              &error );

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libluksde_internal_volume_read_buffer_from_file_io_handle(
	              (libluksde_internal_volume_t *) volume,
	              ( (libluksde_internal_volume_t *) volume )->file_io_handle,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	saved_io_handle            = internal_volume->io_handle;
	internal_volume->io_handle = NULL;

	read_count = libluksde_internal_volume_read_buffer_from_file_io_handle(
	              internal_volume,
	              internal_volume->file_io_handle,
	              buffer,
	              16,
	              &error );

	internal_volume->io_handle = saved_io_handle;
	saved_io_handle            = NULL;

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	saved_data_vector                   = internal_volume->sector_data_vector;
	internal_volume->sector_data_vector = NULL;

	read_count = libluksde_internal_volume_read_buffer_from_file_io_handle(
	              internal_volume,
	              internal_volume->file_io_handle,
	              buffer,
	              16,
	              &error );

	internal_volume->sector_data_vector = saved_data_vector;
	saved_data_vector                   = NULL;

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	saved_current_offset            = internal_volume->current_offset;
	internal_volume->current_offset = -1;

	read_count = libluksde_internal_volume_read_buffer_from_file_io_handle(
	              internal_volume,
	              internal_volume->file_io_handle,
	              buffer,
	              16,
	              &error );

	internal_volume->current_offset = saved_current_offset;

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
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

#endif /* defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT ) */

/* Tests the libluksde_volume_read_buffer function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_read_buffer(
     libluksde_volume_t *volume )
{
	uint8_t buffer[ LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE ];

	libcerror_error_t *error = NULL;
	time_t timestamp         = 0;
	size64_t remaining_size  = 0;
	size64_t size            = 0;
	size_t read_size         = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	off64_t read_offset      = 0;
	int number_of_tests      = 1024;
	int random_number        = 0;
	int result               = 0;
	int test_number          = 0;

	/* Determine size
	 */
	result = libluksde_volume_get_size(
	          volume,
	          &size,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libluksde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE;

	if( size < LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE )
	{
		read_size = (size_t) size;
	}
	read_count = libluksde_volume_read_buffer(
	              volume,
	              buffer,
	              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              &error );

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( size > 8 )
	{
		/* Set offset to size - 8
		 */
		offset = libluksde_volume_seek_offset(
		          volume,
		          -8,
		          SEEK_END,
		          &error );

		LUKSDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) size - 8 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer on size boundary
		 */
		read_count = libluksde_volume_read_buffer(
		              volume,
		              buffer,
		              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
		              &error );

		LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond size boundary
		 */
		read_count = libluksde_volume_read_buffer(
		              volume,
		              buffer,
		              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
		              &error );

		LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	offset = libluksde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remaining_size = size;

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		LUKSDE_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		read_size = (size_t) random_number % LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE;

#if defined( LUKSDE_TEST_VOLUME_VERBOSE )
		fprintf(
		 stdout,
		 "libluksde_volume_read_buffer: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libluksde_volume_read_buffer(
		              volume,
		              buffer,
		              read_size,
		              &error );

		if( read_size > remaining_size )
		{
			read_size = (size_t) remaining_size;
		}
		LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libluksde_volume_get_offset(
		          volume,
		          &offset,
		          &error );

		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LUKSDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		remaining_size -= read_count;

		if( remaining_size == 0 )
		{
			offset = libluksde_volume_seek_offset(
			          volume,
			          0,
			          SEEK_SET,
			          &error );

			LUKSDE_TEST_ASSERT_EQUAL_INT64(
			 "offset",
			 offset,
			 (int64_t) 0 );

			LUKSDE_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			read_offset = 0;

			remaining_size = size;
		}
	}
	/* Reset offset to 0
	 */
	offset = libluksde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libluksde_volume_read_buffer(
	              NULL,
	              buffer,
	              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              &error );

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libluksde_volume_read_buffer(
	              volume,
	              NULL,
	              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              &error );

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libluksde_volume_read_buffer(
	              volume,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_LUKSDE_TEST_RWLOCK )

	/* Test libluksde_volume_read_buffer with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	luksde_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	read_count = libluksde_volume_read_buffer(
	              volume,
	              buffer,
	              LUKSDE_TEST_PARTITION_READ_BUFFER_SIZE,
	              &error );

	if( luksde_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		luksde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		LUKSDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libluksde_volume_read_buffer with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	luksde_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	read_count = libluksde_volume_read_buffer(
	              volume,
	              buffer,
	              LUKSDE_TEST_PARTITION_READ_BUFFER_SIZE,
	              &error );

	if( luksde_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		luksde_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		LUKSDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_LUKSDE_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libluksde_volume_read_buffer_at_offset function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_read_buffer_at_offset(
     libluksde_volume_t *volume )
{
	uint8_t buffer[ LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE ];
	uint8_t unaligned_buffer[ 2040 ];

	libcerror_error_t *error = NULL;
	time_t timestamp         = 0;
	size64_t remaining_size  = 0;
	size64_t size            = 0;
	size_t read_size         = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	off64_t read_offset      = 0;
	int number_of_tests      = 1024;
	int random_number        = 0;
	int result               = 0;
	int test_number          = 0;

	/* Determine size
	 */
	result = libluksde_volume_get_size(
	          volume,
	          &size,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE;

	if( size < LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE )
	{
		read_size = (size_t) size;
	}
	read_count = libluksde_volume_read_buffer_at_offset(
	              volume,
	              buffer,
	              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              0,
	              &error );

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( size >= LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE )
	{
		/* Read across sector boundaries starting at an unaligned offset
		 */
		read_count = libluksde_volume_read_buffer_at_offset(
		              volume,
		              unaligned_buffer,
		              2040,
		              8,
		              &error );

		LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 2040 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = memory_compare(
		          unaligned_buffer,
		          &( buffer[ 8 ] ),
		          2040 );

		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}

	if( size > 8 )
	{
		/* Read buffer on size boundary
		 */
		read_count = libluksde_volume_read_buffer_at_offset(
		              volume,
		              buffer,
		              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
		              size - 8,
		              &error );

		LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond size boundary
		 */
		read_count = libluksde_volume_read_buffer_at_offset(
		              volume,
		              buffer,
		              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
		              size + 8,
		              &error );

		LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		LUKSDE_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		if( size > 0 )
		{
			read_offset = (off64_t) random_number % size;
		}
		read_size = (size_t) random_number % LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE;

#if defined( LUKSDE_TEST_VOLUME_VERBOSE )
		fprintf(
		 stdout,
		 "libluksde_volume_read_buffer_at_offset: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libluksde_volume_read_buffer_at_offset(
		              volume,
		              buffer,
		              read_size,
		              read_offset,
		              &error );

		remaining_size = size - read_offset;

		if( read_size > remaining_size )
		{
			read_size = (size_t) remaining_size;
		}
		LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libluksde_volume_get_offset(
		          volume,
		          &offset,
		          &error );

		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LUKSDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	read_count = libluksde_volume_read_buffer_at_offset(
	              NULL,
	              buffer,
	              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              0,
	              &error );

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libluksde_volume_read_buffer_at_offset(
	              volume,
	              NULL,
	              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              0,
	              &error );

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libluksde_volume_read_buffer_at_offset(
	              volume,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              &error );

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libluksde_volume_read_buffer_at_offset(
	              volume,
	              buffer,
	              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              -1,
	              &error );

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_LUKSDE_TEST_RWLOCK )

	/* Test libluksde_volume_read_buffer_at_offset with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	luksde_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	read_count = libluksde_volume_read_buffer_at_offset(
	              volume,
	              buffer,
	              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              0,
	              &error );

	if( luksde_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		luksde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		LUKSDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libluksde_volume_read_buffer_at_offset with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	luksde_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	read_count = libluksde_volume_read_buffer_at_offset(
	              volume,
	              buffer,
	              LUKSDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              0,
	              &error );

	if( luksde_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		luksde_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		LUKSDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_LUKSDE_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libluksde_volume_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_seek_offset(
     libluksde_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	off64_t offset           = 0;

	/* Test regular cases
	 */
	offset = libluksde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_END,
	          &error );

	LUKSDE_TEST_ASSERT_NOT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	size = (size64_t) offset;

	offset = libluksde_volume_seek_offset(
	          volume,
	          1024,
	          SEEK_SET,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1024 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libluksde_volume_seek_offset(
	          volume,
	          -512,
	          SEEK_CUR,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 512 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libluksde_volume_seek_offset(
	          volume,
	          (off64_t) ( size + 512 ),
	          SEEK_SET,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) ( size + 512 ) );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libluksde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libluksde_volume_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libluksde_volume_seek_offset(
	          volume,
	          -1,
	          SEEK_SET,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libluksde_volume_seek_offset(
	          volume,
	          -1,
	          SEEK_CUR,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	offset = libluksde_volume_seek_offset(
	          volume,
	          (off64_t) ( -1 * ( size + 1 ) ),
	          SEEK_END,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_LUKSDE_TEST_RWLOCK )

	/* Test libluksde_volume_seek_offset with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	luksde_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	offset = libluksde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	if( luksde_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		luksde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		LUKSDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) -1 );

		LUKSDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libluksde_volume_seek_offset with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	luksde_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	offset = libluksde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	if( luksde_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		luksde_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		LUKSDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) -1 );

		LUKSDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_LUKSDE_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libluksde_volume_get_offset function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_get_offset(
     libluksde_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libluksde_volume_get_offset(
	          volume,
	          &offset,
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
	result = libluksde_volume_get_offset(
	          NULL,
	          &offset,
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

	result = libluksde_volume_get_offset(
	          volume,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libluksde_volume_get_size function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_get_size(
     libluksde_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libluksde_volume_get_size(
	          volume,
	          &size,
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
	result = libluksde_volume_get_size(
	          NULL,
	          &size,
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

	result = libluksde_volume_get_size(
	          volume,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libluksde_volume_set_key function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_set_key(
     void )
{
	uint8_t master_key[ 64 ];

	libcerror_error_t *error        = NULL;
	libluksde_volume_t *volume      = NULL;
	int result                      = 0;

#if defined( HAVE_LUKSDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	int number_of_memset_fail_tests = 1;
	int number_of_memcpy_fail_tests = 1;
	int test_number                 = 0;
#endif

	if( memory_set(
	     master_key,
	     0,
	     64 ) == NULL )
	{
		goto on_error;
	}

	/* Initialize test
	 */
	result = libluksde_volume_initialize(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libluksde_volume_set_key(
	          volume,
	          master_key,
	          16,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_set_key(
	          volume,
	          master_key,
	          32,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_set_key(
	          volume,
	          master_key,
	          64,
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
	result = libluksde_volume_set_key(
	          NULL,
	          master_key,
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

	result = libluksde_volume_set_key(
	          volume,
	          NULL,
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

	result = libluksde_volume_set_key(
	          volume,
	          master_key,
	          0,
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

	result = libluksde_volume_set_key(
	          volume,
	          master_key,
	          8,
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

	result = libluksde_volume_set_key(
	          volume,
	          master_key,
	          24,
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

	result = libluksde_volume_set_key(
	          volume,
	          master_key,
	          65,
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

#if defined( HAVE_LUKSDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libluksde_volume_set_key with memset failing
		 */
		luksde_test_memset_attempts_before_fail = test_number;

		result = libluksde_volume_set_key(
		          volume,
		          master_key,
		          32,
		          &error );

		if( luksde_test_memset_attempts_before_fail != -1 )
		{
			luksde_test_memset_attempts_before_fail = -1;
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
	}
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libluksde_volume_set_key with memcpy failing
		 */
		luksde_test_memcpy_attempts_before_fail = test_number;

		result = libluksde_volume_set_key(
		          volume,
		          master_key,
		          32,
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
	}
#endif /* defined( HAVE_LUKSDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	/* Clean up
	 */
	result = libluksde_volume_free(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libluksde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ )
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif

/* Tests the libluksde_volume_set_keys function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_set_keys(
     void )
{
	uint8_t master_key[ 64 ];

	libcerror_error_t *error        = NULL;
	libluksde_volume_t *volume      = NULL;
	int result                      = 0;

#if defined( HAVE_LUKSDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	int number_of_memset_fail_tests = 1;
	int number_of_memcpy_fail_tests = 1;
	int test_number                 = 0;
#endif

	if( memory_set(
	     master_key,
	     0,
	     64 ) == NULL )
	{
		goto on_error;
	}

	/* Initialize test
	 */
	result = libluksde_volume_initialize(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libluksde_volume_set_keys(
	          volume,
	          master_key,
	          16,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_set_keys(
	          volume,
	          master_key,
	          32,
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
	result = libluksde_volume_set_keys(
	          NULL,
	          master_key,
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

	result = libluksde_volume_set_keys(
	          volume,
	          NULL,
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

	result = libluksde_volume_set_keys(
	          volume,
	          master_key,
	          0,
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

	result = libluksde_volume_set_keys(
	          volume,
	          master_key,
	          8,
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

	result = libluksde_volume_set_keys(
	          volume,
	          master_key,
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

#if defined( HAVE_LUKSDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libluksde_volume_set_keys with memset failing
		 */
		luksde_test_memset_attempts_before_fail = test_number;

		result = libluksde_volume_set_keys(
		          volume,
		          master_key,
		          16,
		          &error );

		if( luksde_test_memset_attempts_before_fail != -1 )
		{
			luksde_test_memset_attempts_before_fail = -1;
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
	}
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libluksde_volume_set_keys with memcpy failing
		 */
		luksde_test_memcpy_attempts_before_fail = test_number;

		result = libluksde_volume_set_keys(
		          volume,
		          master_key,
		          32,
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
	}
#endif /* defined( HAVE_LUKSDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	/* Clean up
	 */
	result = libluksde_volume_free(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libluksde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ )
#pragma GCC diagnostic warning "-Wdeprecated-declarations"
#endif

/* Tests the libluksde_volume_set_utf8_password function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_set_utf8_password(
     void )
{
	libcerror_error_t *error        = NULL;
	libluksde_volume_t *volume      = NULL;
	int result                      = 0;

#if defined( HAVE_LUKSDE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Initialize test
	 */
	result = libluksde_volume_initialize(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libluksde_volume_set_utf8_password(
	          volume,
	          (const uint8_t *) "test password",
	          13,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test setting the password a second time
	 */
	result = libluksde_volume_set_utf8_password(
	          volume,
	          (const uint8_t *) "test password",
	          13,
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
	result = libluksde_volume_set_utf8_password(
	          NULL,
	          (const uint8_t *) "test password",
	          13,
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

	result = libluksde_volume_set_utf8_password(
	          volume,
	          NULL,
	          13,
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

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libluksde_volume_set_utf8_password with malloc failing
		 */
		luksde_test_malloc_attempts_before_fail = test_number;

		result = libluksde_volume_set_utf8_password(
		          volume,
		          (const uint8_t *) "test password",
		          13,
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
	}
#if defined( OPTIMIZATION_DISABLED )

	result = libluksde_volume_set_utf8_password(
	          volume,
	          (const uint8_t *) "test password",
	          13,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libluksde_volume_set_utf8_password with memset failing
	 */
	luksde_test_memset_attempts_before_fail = 0;

	result = libluksde_volume_set_utf8_password(
	          volume,
	          (const uint8_t *) "test password",
	          13,
	          &error );

	if( luksde_test_memset_attempts_before_fail != -1 )
	{
		luksde_test_memset_attempts_before_fail = -1;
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
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_LUKSDE_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libluksde_volume_free(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libluksde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libluksde_volume_set_utf16_password function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_set_utf16_password(
     void )
{
	uint16_t utf16_password[ 13 ] = {
		0x0074, 0x0065, 0x0073, 0x0074, 0x0020, 0x0070, 0x0061, 0x0073,
		0x0073, 0x0077, 0x006f, 0x0072, 0x0064 };

	libcerror_error_t *error        = NULL;
	libluksde_volume_t *volume      = NULL;
	int result                      = 0;

#if defined( HAVE_LUKSDE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Initialize test
	 */
	result = libluksde_volume_initialize(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libluksde_volume_set_utf16_password(
	          volume,
	          utf16_password,
	          13,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test setting the password a second time
	 */
	result = libluksde_volume_set_utf16_password(
	          volume,
	          utf16_password,
	          13,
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
	result = libluksde_volume_set_utf16_password(
	          NULL,
	          utf16_password,
	          13,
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

	result = libluksde_volume_set_utf16_password(
	          volume,
	          NULL,
	          13,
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

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libluksde_volume_set_utf16_password with malloc failing
		 */
		luksde_test_malloc_attempts_before_fail = test_number;

		result = libluksde_volume_set_utf16_password(
		          volume,
		          utf16_password,
		          13,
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
	}
#if defined( OPTIMIZATION_DISABLED )

	result = libluksde_volume_set_utf16_password(
	          volume,
	          utf16_password,
	          13,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libluksde_volume_set_utf16_password with memset failing
	 */
	luksde_test_memset_attempts_before_fail = 0;

	result = libluksde_volume_set_utf16_password(
	          volume,
	          utf16_password,
	          13,
	          &error );

	if( luksde_test_memset_attempts_before_fail != -1 )
	{
		luksde_test_memset_attempts_before_fail = -1;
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
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_LUKSDE_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libluksde_volume_free(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libluksde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libluksde_volume_unlock function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_unlock(
     libluksde_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libluksde_volume_unlock(
	          volume,
	          &error );

	LUKSDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( result == 1 )
	{
		result = libluksde_volume_is_locked(
		          volume,
		          &error );

		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libluksde_volume_unlock(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests opening a locked volume and unlocking it afterwards
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_open_locked_and_unlock(
     const system_character_t *source,
     const system_character_t *password )
{
	uint8_t buffer[ 16 ];

	libcerror_error_t *error   = NULL;
	libluksde_volume_t *volume = NULL;
	size_t string_length       = 0;
	ssize_t read_count         = 0;
	int result                 = 0;

	if( ( source == NULL )
	 || ( password == NULL ) )
	{
		return( 1 );
	}
	/* Initialize test
	 */
	result = libluksde_volume_initialize(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Open volume without setting password first
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libluksde_volume_open_wide(
	          volume,
	          source,
	          LIBLUKSDE_OPEN_READ,
	          &error );
#else
	result = libluksde_volume_open(
	          volume,
	          source,
	          LIBLUKSDE_OPEN_READ,
	          &error );
#endif
	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_is_locked(
	          volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reading while locked should fail
	 */
	read_count = libluksde_volume_read_buffer(
	              volume,
	              buffer,
	              16,
	              &error );

	LUKSDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	LUKSDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Unlocking without password should return 0
	 */
	result = libluksde_volume_unlock(
	          volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Unlocking with correct password should succeed
	 */
	string_length = system_string_length(
	                 password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libluksde_volume_set_utf16_password(
	          volume,
	          (uint16_t *) password,
	          string_length,
	          &error );
#else
	result = libluksde_volume_set_utf8_password(
	          volume,
	          (uint8_t *) password,
	          string_length,
	          &error );
#endif
	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_unlock(
	          volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_is_locked(
	          volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libluksde_volume_close(
	          volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libluksde_volume_free(
	          &volume,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libluksde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libluksde_volume_get_encryption_method function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_get_encryption_method(
     libluksde_volume_t *volume )
{
	libcerror_error_t *error     = NULL;
	int encryption_chaining_mode = 0;
	int encryption_method        = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = libluksde_volume_get_encryption_method(
	          volume,
	          &encryption_method,
	          &encryption_chaining_mode,
	          &error );

	LUKSDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	LUKSDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	LUKSDE_TEST_ASSERT_LESS_THAN_INT(
	 "encryption_method",
	 encryption_method,
	 LIBLUKSDE_ENCRYPTION_METHOD_TWOFISH + 1 );

	LUKSDE_TEST_ASSERT_LESS_THAN_INT(
	 "encryption_chaining_mode",
	 encryption_chaining_mode,
	 LIBLUKSDE_ENCRYPTION_CHAINING_MODE_XTS + 1 );

	/* Test error cases
	 */
	result = libluksde_volume_get_encryption_method(
	          NULL,
	          &encryption_method,
	          &encryption_chaining_mode,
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

	result = libluksde_volume_get_encryption_method(
	          volume,
	          NULL,
	          &encryption_chaining_mode,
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

	result = libluksde_volume_get_encryption_method(
	          volume,
	          &encryption_method,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libluksde_volume_get_volume_identifier function
 * Returns 1 if successful or 0 if not
 */
int luksde_test_volume_get_volume_identifier(
     libluksde_volume_t *volume )
{
	uint8_t uuid_data[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( memory_set(
	     uuid_data,
	     0,
	     16 ) == NULL )
	{
		goto on_error;
	}

	/* Test regular cases
	 */
	result = libluksde_volume_get_volume_identifier(
	          volume,
	          uuid_data,
	          16,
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
	result = libluksde_volume_get_volume_identifier(
	          NULL,
	          uuid_data,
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

	result = libluksde_volume_get_volume_identifier(
	          volume,
	          NULL,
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

	result = libluksde_volume_get_volume_identifier(
	          volume,
	          uuid_data,
	          15,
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

	return( 1 );

on_error:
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
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libbfio_handle_t *file_io_handle    = NULL;
	libcerror_error_t *error            = NULL;
	libluksde_volume_t *volume          = NULL;
	system_character_t *option_password = NULL;
	system_character_t *source          = NULL;
	system_integer_t option             = 0;
	size_t string_length                = 0;
	int result                          = 0;

	while( ( option = luksde_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "p:" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );

			case (system_integer_t) 'p':
				option_password = optarg;

				break;
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( LUKSDE_TEST_VOLUME_VERBOSE )
	libluksde_notify_set_verbose(
	 1 );
	libluksde_notify_set_stream(
	 stderr,
	 NULL );
#endif

	LUKSDE_TEST_RUN(
	 "libluksde_volume_initialize",
	 luksde_test_volume_initialize );

	LUKSDE_TEST_RUN(
	 "libluksde_volume_free",
	 luksde_test_volume_free );

	LUKSDE_TEST_RUN(
	 "libluksde_volume_set_key",
	 luksde_test_volume_set_key );

	LUKSDE_TEST_RUN(
	 "libluksde_volume_set_keys",
	 luksde_test_volume_set_keys );

	LUKSDE_TEST_RUN(
	 "libluksde_volume_set_utf8_password",
	 luksde_test_volume_set_utf8_password );

	LUKSDE_TEST_RUN(
	 "libluksde_volume_set_utf16_password",
	 luksde_test_volume_set_utf16_password );

#if defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT )

	LUKSDE_TEST_RUN(
	 "libluksde_internal_volume_open_read",
	 luksde_test_internal_volume_open_read );

	LUKSDE_TEST_RUN(
	 "libluksde_internal_volume_open_read_keys",
	 luksde_test_internal_volume_open_read_keys );

	LUKSDE_TEST_RUN(
	 "libluksde_internal_volume_open_read_keys_huge_iterations",
	 luksde_test_volume_open_read_keys_huge_iterations );

#endif /* defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LUKSDE_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libluksde_check_volume_signature_file_io_handle(
		          file_io_handle,
		          &error );

		LUKSDE_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( result != 0 )
	{
		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_volume_open",
		 luksde_test_volume_open,
		 source,
		 option_password );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_volume_open_wide",
		 luksde_test_volume_open_wide,
		 source,
		 option_password );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_volume_open_file_io_handle",
		 luksde_test_volume_open_file_io_handle,
		 source,
		 option_password );

		LUKSDE_TEST_RUN(
		 "libluksde_volume_close",
		 luksde_test_volume_close );

		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_volume_open_close",
		 luksde_test_volume_open_close,
		 source,
		 option_password );

		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_volume_open_locked_and_unlock",
		 luksde_test_volume_open_locked_and_unlock,
		 source,
		 option_password );

		/* Initialize volume for tests
		 */
		result = luksde_test_volume_open_source(
		          &volume,
		          file_io_handle,
		          option_password,
		          &error );

		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LUKSDE_TEST_ASSERT_IS_NOT_NULL(
		 "volume",
		 volume );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_volume_signal_abort",
		 luksde_test_volume_signal_abort,
		 volume );

		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_volume_is_locked",
		 luksde_test_volume_is_locked,
		 volume );

#if defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT )

		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_internal_volume_read_buffer_from_file_io_handle",
		 luksde_test_internal_volume_read_buffer_from_file_io_handle,
		 volume );

#endif /* defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT ) */

		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_volume_read_buffer",
		 luksde_test_volume_read_buffer,
		 volume );

		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_volume_read_buffer_at_offset",
		 luksde_test_volume_read_buffer_at_offset,
		 volume );

		/* TODO: add tests for libluksde_volume_write_buffer
		 */

		/* TODO: add tests for libluksde_volume_write_buffer_at_offset
		 */

#if defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT )

		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_internal_volume_seek_offset",
		 luksde_test_internal_volume_seek_offset,
		 volume );

#endif /* defined( __GNUC__ ) && !defined( LIBLUKSDE_DLL_IMPORT ) */

		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_volume_seek_offset",
		 luksde_test_volume_seek_offset,
		 volume );

		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_volume_get_offset",
		 luksde_test_volume_get_offset,
		 volume );

		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_volume_get_size",
		 luksde_test_volume_get_size,
		 volume );

		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_volume_unlock",
		 luksde_test_volume_unlock,
		 volume );

		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_volume_get_encryption_method",
		 luksde_test_volume_get_encryption_method,
		 volume );

		LUKSDE_TEST_RUN_WITH_ARGS(
		 "libluksde_volume_get_volume_identifier",
		 luksde_test_volume_get_volume_identifier,
		 volume );

		/* Clean up
		 */
		result = luksde_test_volume_close_source(
		          &volume,
		          &error );

		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		LUKSDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		LUKSDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libluksde_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

