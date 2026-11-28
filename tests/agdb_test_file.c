/*
 * Library file type test program
 *
 * Copyright (C) 2014-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "agdb_test_functions.h"
#include "agdb_test_getopt.h"
#include "agdb_test_libagdb.h"
#include "agdb_test_libbfio.h"
#include "agdb_test_libcerror.h"
#include "agdb_test_macros.h"
#include "agdb_test_memory.h"

#include "../libagdb/libagdb_file.h"

/* Volume information sample (380 bytes, 1 file)
 */
static const uint8_t agdb_test_file_volume_data[ 380 ] = {
	0x10, 0xd8, 0x02, 0x03, 0xf8, 0x1c, 0xf7, 0x02, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00,
	0x68, 0x5b, 0x1a, 0x04, 0x00, 0x00, 0x00, 0x00, 0xf6, 0xaf, 0x5c, 0x48, 0x8e, 0x80, 0xc7, 0x01,
	0x76, 0xbc, 0x3e, 0x30, 0x00, 0x00, 0x00, 0x00, 0x50, 0x0b, 0x1e, 0x02, 0x17, 0x00, 0x01, 0x00,
	0x38, 0x23, 0x21, 0x04, 0x00, 0x00, 0x00, 0x00, 0x5c, 0x00, 0x44, 0x00, 0x45, 0x00, 0x56, 0x00,
	0x49, 0x00, 0x43, 0x00, 0x45, 0x00, 0x5c, 0x00, 0x48, 0x00, 0x41, 0x00, 0x52, 0x00, 0x44, 0x00,
	0x44, 0x00, 0x49, 0x00, 0x53, 0x00, 0x4b, 0x00, 0x56, 0x00, 0x4f, 0x00, 0x4c, 0x00, 0x55, 0x00,
	0x4d, 0x00, 0x45, 0x00, 0x32, 0x00, 0x00, 0x00, 0x69, 0x1a, 0xf9, 0x02, 0xa6, 0xa7, 0x28, 0xa1,
	0x01, 0x00, 0x00, 0x00, 0x88, 0x00, 0x00, 0x00, 0xa8, 0x9a, 0xf9, 0x02, 0x04, 0x00, 0x00, 0x21,
	0x00, 0x00, 0x80, 0x00, 0x9c, 0x01, 0x00, 0x00, 0x60, 0x1a, 0xf9, 0x02, 0x68, 0x01, 0xc0, 0x00,
	0x03, 0x00, 0x09, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x5c, 0x00, 0x57, 0x00,
	0x49, 0x00, 0x4e, 0x00, 0x44, 0x00, 0x4f, 0x00, 0x57, 0x00, 0x53, 0x00, 0x5c, 0x00, 0x57, 0x00,
	0x49, 0x00, 0x4e, 0x00, 0x53, 0x00, 0x58, 0x00, 0x53, 0x00, 0x5c, 0x00, 0x46, 0x00, 0x49, 0x00,
	0x4c, 0x00, 0x45, 0x00, 0x4d, 0x00, 0x41, 0x00, 0x50, 0x00, 0x53, 0x00, 0x5c, 0x00, 0x50, 0x00,
	0x52, 0x00, 0x4f, 0x00, 0x47, 0x00, 0x52, 0x00, 0x41, 0x00, 0x4d, 0x00, 0x5f, 0x00, 0x46, 0x00,
	0x49, 0x00, 0x4c, 0x00, 0x45, 0x00, 0x53, 0x00, 0x5f, 0x00, 0x43, 0x00, 0x4f, 0x00, 0x4d, 0x00,
	0x4d, 0x00, 0x4f, 0x00, 0x4e, 0x00, 0x5f, 0x00, 0x46, 0x00, 0x49, 0x00, 0x4c, 0x00, 0x45, 0x00,
	0x53, 0x00, 0x5f, 0x00, 0x4d, 0x00, 0x49, 0x00, 0x43, 0x00, 0x52, 0x00, 0x4f, 0x00, 0x53, 0x00,
	0x4f, 0x00, 0x46, 0x00, 0x54, 0x00, 0x5f, 0x00, 0x53, 0x00, 0x48, 0x00, 0x41, 0x00, 0x52, 0x00,
	0x45, 0x00, 0x44, 0x00, 0x5f, 0x00, 0x53, 0x00, 0x54, 0x00, 0x41, 0x00, 0x54, 0x00, 0x49, 0x00,
	0x4f, 0x00, 0x4e, 0x00, 0x45, 0x00, 0x52, 0x00, 0x59, 0x00, 0x5f, 0x00, 0x33, 0x00, 0x46, 0x00,
	0x36, 0x00, 0x43, 0x00, 0x32, 0x00, 0x31, 0x00, 0x45, 0x00, 0x42, 0x00, 0x34, 0x00, 0x41, 0x00,
	0x43, 0x00, 0x36, 0x00, 0x36, 0x00, 0x41, 0x00, 0x35, 0x00, 0x36, 0x00, 0x2e, 0x00, 0x43, 0x00,
	0x44, 0x00, 0x46, 0x00, 0x2d, 0x00, 0x4d, 0x00, 0x53, 0x00, 0x00, 0x00, 0xc1, 0x29, 0xf7, 0x02,
	0x81, 0x00, 0x00, 0x00, 0xaa, 0x01, 0x09, 0x01, 0x0f, 0x00, 0x67, 0x06 };

/* Valid Vista LZNT1 compressed AGDB file (182 bytes, MEMO)
 */
static uint8_t agdb_test_file_compressed_vista_data[ 182 ] = {
	0x4d, 0x45, 0x4d, 0x4f, 0xa0, 0x00, 0x00, 0x00, 0xab, 0x80, 0x00, 0x0e, 0x00, 0x00, 0x00, 0xa0,
	0x00, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x00, 0x00,
	0x00, 0x38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x30, 0x00, 0x3a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x06, 0x00 };

/* Builds a valid 620-byte uncompressed AGDB file with 2 volumes (with alignment padding) and 1 source
 */
static void agdb_test_file_build_uncompressed_data(
             uint8_t *buffer )
{
	memory_set(
	 buffer,
	 0,
	 620 );

	/* File header (12 bytes): signature 0x0e, data_size 620, header_size 80
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0 ] ),
	 0x0000000eUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 4 ] ),
	 620 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 8 ] ),
	 80 );

	/* Database header (68 bytes at offset 12):
	 * volume_information_entry_size = 56, file_information_entry_size = 52,
	 * source_information_entry_size = 100, sub_entry_type1 = 16, sub_entry_type2 = 20,
	 * number_of_volumes = 2, number_of_sources = 1
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 16 ] ),
	 56 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 20 ] ),
	 52 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 24 ] ),
	 100 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 28 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 32 ] ),
	 20 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 52 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 64 ] ),
	 1 );

	/* Volume 0 at offset 80 (380 bytes -> ends at 460, requiring 4 bytes alignment padding to 464)
	 */
	memory_copy(
	 &( buffer[ 80 ] ),
	 agdb_test_file_volume_data,
	 380 );

	/* Volume 1 at offset 464 (56 zero bytes -> ends at 520)
	 * Source 0 at offset 520 (100 bytes -> ends at 620), executable filename at offset 520 + 44 = 564
	 */
	memory_copy(
	 &( buffer[ 564 ] ),
	 "TEST.EXE",
	 9 );
}

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make agdb_test_file generate verbose output
#define AGDB_TEST_FILE_VERBOSE
 */

#if !defined( LIBAGDB_HAVE_BFIO )

LIBAGDB_EXTERN \
int libagdb_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBAGDB_EXTERN \
int libagdb_file_open_file_io_handle(
     libagdb_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libagdb_error_t **error );

#endif /* !defined( LIBAGDB_HAVE_BFIO ) */

/* Creates and opens a source file
 * Returns 1 if successful or -1 on error
 */
int agdb_test_file_open_source(
     libagdb_file_t **file,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "agdb_test_file_open_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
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
	if( libagdb_file_initialize(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize file.",
		 function );

		goto on_error;
	}
	result = libagdb_file_open_file_io_handle(
	          *file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *file != NULL )
	{
		libagdb_file_free(
		 file,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source file
 * Returns 1 if successful or -1 on error
 */
int agdb_test_file_close_source(
     libagdb_file_t **file,
     libcerror_error_t **error )
{
	static char *function = "agdb_test_file_close_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( libagdb_file_close(
	     *file,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file.",
		 function );

		result = -1;
	}
	if( libagdb_file_free(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libagdb_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_initialize(
     void )
{
	libagdb_file_t *file            = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_AGDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_file_free(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_file_initialize(
	          NULL,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	file = (libagdb_file_t *) 0x12345678UL;

	result = libagdb_file_initialize(
	          &file,
	          &error );

	file = NULL;

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_AGDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libagdb_file_initialize with malloc failing
		 */
		agdb_test_malloc_attempts_before_fail = test_number;

		result = libagdb_file_initialize(
		          &file,
		          &error );

		if( agdb_test_malloc_attempts_before_fail != -1 )
		{
			agdb_test_malloc_attempts_before_fail = -1;

			if( file != NULL )
			{
				libagdb_file_free(
				 &file,
				 NULL );
			}
		}
		else
		{
			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			AGDB_TEST_ASSERT_IS_NULL(
			 "file",
			 file );

			AGDB_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libagdb_file_initialize with memset failing
		 */
		agdb_test_memset_attempts_before_fail = test_number;

		result = libagdb_file_initialize(
		          &file,
		          &error );

		if( agdb_test_memset_attempts_before_fail != -1 )
		{
			agdb_test_memset_attempts_before_fail = -1;

			if( file != NULL )
			{
				libagdb_file_free(
				 &file,
				 NULL );
			}
		}
		else
		{
			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			AGDB_TEST_ASSERT_IS_NULL(
			 "file",
			 file );

			AGDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_AGDB_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_file_free function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libagdb_file_free(
	          NULL,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libagdb_file_open function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libagdb_file_t *file     = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = agdb_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libagdb_file_open(
	          file,
	          narrow_source,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_file_open(
	          NULL,
	          narrow_source,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_open(
	          file,
	          NULL,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_open(
	          file,
	          narrow_source,
	          -1,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_open(
	          file,
	          narrow_source,
	          0,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open with non-existent file
	 */
	{
		libagdb_file_t *tmp_file = NULL;

		result = libagdb_file_initialize(
		          &tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_open(
		          tmp_file,
		          "agdb_test_nonexistent_file.agdb",
		          LIBAGDB_OPEN_READ,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		AGDB_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libagdb_file_free(
		          &tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}

	/* Test open when already opened
	 */
	result = libagdb_file_open(
	          file,
	          narrow_source,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libagdb_file_free(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libagdb_file_open_wide function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libagdb_file_t *file     = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = agdb_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libagdb_file_open_wide(
	          file,
	          wide_source,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_file_open_wide(
	          NULL,
	          wide_source,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_open_wide(
	          file,
	          NULL,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_open_wide(
	          file,
	          wide_source,
	          -1,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_open_wide(
	          file,
	          wide_source,
	          0,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open_wide with non-existent file
	 */
	{
		libagdb_file_t *tmp_file = NULL;

		result = libagdb_file_initialize(
		          &tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_open_wide(
		          tmp_file,
		          L"agdb_test_nonexistent_file.agdb",
		          LIBAGDB_OPEN_READ,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		AGDB_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libagdb_file_free(
		          &tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}

	/* Test open when already opened
	 */
	result = libagdb_file_open_wide(
	          file,
	          wide_source,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libagdb_file_free(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libagdb_file_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_open_file_io_handle(
     const system_character_t *source )
{
	libagdb_file_t *file             = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	AGDB_TEST_ASSERT_IS_NULL(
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
	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_file_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_open_file_io_handle(
	          file,
	          NULL,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          -1,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test additional error cases on an unopened file: file_io_handle == NULL, access_flags == 0, WRITE, open failure,
	 * and library-opened handle closed on read failure
	 */
	{
		uint8_t invalid_data[ 16 ]       = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
		libagdb_file_t *tmp_file         = NULL;
		libbfio_handle_t *bad_io_handle  = NULL;

		result = libagdb_file_initialize(
		          &tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_open_file_io_handle(
		          tmp_file,
		          NULL,
		          LIBAGDB_OPEN_READ,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libagdb_file_open_file_io_handle(
		          tmp_file,
		          file_io_handle,
		          0,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libagdb_file_open_file_io_handle(
		          tmp_file,
		          file_io_handle,
		          LIBAGDB_ACCESS_FLAG_WRITE,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libbfio_file_initialize(
		          &bad_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_open_file_io_handle(
		          tmp_file,
		          bad_io_handle,
		          LIBAGDB_OPEN_READ,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libbfio_handle_free(
		          &bad_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Unopened memory range handle with invalid data: library opens it, open_read fails, on_error closes it
		 */
		result = libbfio_memory_range_initialize(
		          &bad_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfio_memory_range_set(
		          bad_io_handle,
		          invalid_data,
		          16,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_open_file_io_handle(
		          tmp_file,
		          bad_io_handle,
		          LIBAGDB_OPEN_READ,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libbfio_handle_free(
		          &bad_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_free(
		          &tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}

	/* Test open when already opened
	 */
	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libagdb_file_free(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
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

/* Tests the libagdb_file_close function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libagdb_file_close(
	          NULL,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test closing an unopened file
	 */
	{
		libagdb_file_t *tmp_file = NULL;

		result = libagdb_file_initialize(
		          &tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_close(
		          tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		AGDB_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libagdb_file_free(
		          &tmp_file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libagdb_file_open and libagdb_file_close functions
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_open_close(
     const system_character_t *source )
{
	libagdb_file_t *file     = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libagdb_file_open_wide(
	          file,
	          source,
	          LIBAGDB_OPEN_READ,
	          &error );
#else
	result = libagdb_file_open(
	          file,
	          source,
	          LIBAGDB_OPEN_READ,
	          &error );
#endif

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_file_close(
	          file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libagdb_file_open_wide(
	          file,
	          source,
	          LIBAGDB_OPEN_READ,
	          &error );
#else
	result = libagdb_file_open(
	          file,
	          source,
	          LIBAGDB_OPEN_READ,
	          &error );
#endif

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_file_close(
	          file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libagdb_file_free(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_file_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_signal_abort(
     libagdb_file_t *file )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libagdb_file_signal_abort(
	          file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_file_signal_abort(
	          NULL,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libagdb_file_get_number_of_volumes function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_get_number_of_volumes(
     libagdb_file_t *file )
{
	libcerror_error_t *error = NULL;
	int number_of_volumes    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libagdb_file_get_number_of_volumes(
	          file,
	          &number_of_volumes,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_file_get_number_of_volumes(
	          NULL,
	          &number_of_volumes,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_get_number_of_volumes(
	          file,
	          NULL,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libagdb_file_get_volume_information function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_get_volume_information(
     libagdb_file_t *file )
{
	libagdb_volume_information_t *volume_information = 0;
	libcerror_error_t *error                         = NULL;
	int number_of_volumes                            = 0;
	int result                                       = 0;

	/* Initialize test
	 */
	result = libagdb_file_get_number_of_volumes(
	          file,
	          &number_of_volumes,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( number_of_volumes == 0 )
	{
		return( 1 );
	}
	/* Test regular cases
	 */
	result = libagdb_file_get_volume_information(
	          file,
	          0,
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "volume_information",
	 volume_information );

	/* Test error case: *volume_information != NULL
	 */
	result = libagdb_file_get_volume_information(
	          file,
	          0,
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_volume_information_free(
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_file_get_volume_information(
	          NULL,
	          0,
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "volume_information",
	 volume_information );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_get_volume_information(
	          file,
	          -1,
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "volume_information",
	 volume_information );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_get_volume_information(
	          file,
	          0,
	          NULL,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "volume_information",
	 volume_information );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libagdb_file_get_number_of_sources function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_get_number_of_sources(
     libagdb_file_t *file )
{
	libcerror_error_t *error = NULL;
	int number_of_sources    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libagdb_file_get_number_of_sources(
	          file,
	          &number_of_sources,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_file_get_number_of_sources(
	          NULL,
	          &number_of_sources,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_get_number_of_sources(
	          file,
	          NULL,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libagdb_file_get_source_information function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_get_source_information(
     libagdb_file_t *file )
{
	libagdb_source_information_t *source_information = 0;
	libcerror_error_t *error                         = NULL;
	int number_of_sources                            = 0;
	int result                                       = 0;

	/* Initialize test
	 */
	result = libagdb_file_get_number_of_sources(
	          file,
	          &number_of_sources,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( number_of_sources == 0 )
	{
		return( 1 );
	}
	/* Test regular cases
	 */
	result = libagdb_file_get_source_information(
	          file,
	          0,
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "source_information",
	 source_information );

	/* Test error case: *source_information != NULL
	 */
	result = libagdb_file_get_source_information(
	          file,
	          0,
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_source_information_free(
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_file_get_source_information(
	          NULL,
	          0,
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "source_information",
	 source_information );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_get_source_information(
	          file,
	          -1,
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "source_information",
	 source_information );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_file_get_source_information(
	          file,
	          0,
	          NULL,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "source_information",
	 source_information );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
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

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

/* Tests the libagdb_file_open_read function and compressed file open/close
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_open_read(
     void )
{
	uint8_t file_data[ 620 ];
	uint8_t bad_compressed[ 16 ] = { 'M', 'E', 'M', 'O', 0x40, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

	libagdb_file_t *file                = NULL;
	libagdb_internal_file_t *internal   = NULL;
	libagdb_io_handle_t *saved_io       = NULL;
	libbfio_handle_t *file_io_handle    = NULL;
	libcerror_error_t *error            = NULL;
	int result                          = 0;

	/* Test compressed Vista MEMO file open_file_io_handle and close
	 */
	result = libagdb_file_initialize(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          agdb_test_file_compressed_vista_data,
	          182,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_file_close(
	          file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = agdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases of libagdb_file_open_read and libagdb_file_signal_abort
	 */
	internal = (libagdb_internal_file_t *) file;

	result = libagdb_file_open_read(
	          NULL,
	          file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	saved_io            = internal->io_handle;
	internal->io_handle = NULL;

	result = libagdb_file_open_read(
	          internal,
	          file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libagdb_file_signal_abort(
	          file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal->io_handle = saved_io;

	internal->compressed_blocks_list = (libfdata_list_t *) 0x12345678UL;

	result = libagdb_file_open_read(
	          internal,
	          file_io_handle,
	          &error );

	internal->compressed_blocks_list = NULL;

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal->compressed_blocks_cache = (libfcache_cache_t *) 0x12345678UL;

	result = libagdb_file_open_read(
	          internal,
	          file_io_handle,
	          &error );

	internal->compressed_blocks_cache = NULL;

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test abort flag reset and error paths:
	 * 1) truncated compressed file header (4 bytes)
	 * 2) invalid compressed blocks (Vista size 0)
	 * 3) invalid file header (uncompressed sig 0x0e with bad header_size)
	 * 4) truncated volume 0
	 * 5) truncated alignment padding before volume 1 (462 bytes)
	 * 6) truncated source 0 (550 bytes)
	 */
	agdb_test_file_build_uncompressed_data(
	 file_data );

	internal->io_handle->abort = 1;

	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          4,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = agdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Invalid compressed blocks
	 */
	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          bad_compressed,
	          16,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = agdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Compressed Vista file with corrupted compressed block payload (triggers compressed_blocks_cache cleanup on error)
	 */
	{
		uint8_t corrupt_vista[ 182 ];

		memory_copy(
		 corrupt_vista,
		 agdb_test_file_compressed_vista_data,
		 182 );

		corrupt_vista[ 20 ] ^= 0xff;

		result = agdb_test_open_file_io_handle(
		          &file_io_handle,
		          corrupt_vista,
		          182,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libagdb_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBAGDB_OPEN_READ,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = agdb_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}

	/* Invalid file header (header_size == 4)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 8 ] ),
	 4 );

	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          620,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBAGDB_OPEN_READ,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = agdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Truncated volume 0, truncated alignment padding (462), truncated source 0 (550)
	 */
	{
		size_t trunc_sizes[ 3 ] = { 100, 462, 550 };
		int idx                 = 0;

		for( idx = 0;
		     idx < 3;
		     idx++ )
		{
			agdb_test_file_build_uncompressed_data(
			 file_data );

			byte_stream_copy_from_uint32_little_endian(
			 &( file_data[ 4 ] ),
			 (uint32_t) trunc_sizes[ idx ] );

			result = agdb_test_open_file_io_handle(
			          &file_io_handle,
			          file_data,
			          trunc_sizes[ idx ],
			          &error );

			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libagdb_file_open_file_io_handle(
			          file,
			          file_io_handle,
			          LIBAGDB_OPEN_READ,
			          &error );

			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );

			result = agdb_test_close_file_io_handle(
			          &file_io_handle,
			          &error );

			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
	}
	/* Clean up
	 */
	result = libagdb_file_free(
	          &file,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	AGDB_TEST_ASSERT_IS_NULL(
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
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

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
	libagdb_file_t *file             = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	system_character_t *source       = NULL;
	system_integer_t option          = 0;
	size_t string_length             = 0;
	int created_temp_file            = 0;
	int result                       = 0;

	while( ( option = agdb_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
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
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	else
	{
		uint8_t temp_data[ 620 ];
		FILE *temp_file = NULL;

		agdb_test_file_build_uncompressed_data(
		 temp_data );

		temp_file = fopen(
		             "agdb_test_file_temp.agdb",
		             "wb" );

		if( temp_file != NULL )
		{
			if( fwrite(
			     temp_data,
			     1,
			     620,
			     temp_file ) == 620 )
			{
				source            = _SYSTEM_STRING( "agdb_test_file_temp.agdb" );
				created_temp_file = 1;
			}
			fclose(
			 temp_file );
		}
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( AGDB_TEST_FILE_VERBOSE )
	libagdb_notify_set_verbose(
	 1 );
	libagdb_notify_set_stream(
	 stderr,
	 NULL );
#endif

	AGDB_TEST_RUN(
	 "libagdb_file_initialize",
	 agdb_test_file_initialize );

	AGDB_TEST_RUN(
	 "libagdb_file_free",
	 agdb_test_file_free );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        AGDB_TEST_ASSERT_IS_NOT_NULL(
	         "file_io_handle",
	         file_io_handle );

	        AGDB_TEST_ASSERT_IS_NULL(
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
		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        AGDB_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		result = libagdb_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		AGDB_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( result != 0 )
	{
		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_open",
		 agdb_test_file_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_open_wide",
		 agdb_test_file_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_open_file_io_handle",
		 agdb_test_file_open_file_io_handle,
		 source );

		AGDB_TEST_RUN(
		 "libagdb_file_close",
		 agdb_test_file_close );

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_open_close",
		 agdb_test_file_open_close,
		 source );

		/* Initialize file for tests
		 */
		result = agdb_test_file_open_source(
		          &file,
		          file_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NOT_NULL(
		 "file",
		 file );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_signal_abort",
		 agdb_test_file_signal_abort,
		 file );

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

		AGDB_TEST_RUN(
		 "libagdb_file_open_read",
		 agdb_test_file_open_read );

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_get_number_of_volumes",
		 agdb_test_file_get_number_of_volumes,
		 file );

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_get_volume_information",
		 agdb_test_file_get_volume_information,
		 file );

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_get_number_of_sources",
		 agdb_test_file_get_number_of_sources,
		 file );

		AGDB_TEST_RUN_WITH_ARGS(
		 "libagdb_file_get_source_information",
		 agdb_test_file_get_source_information,
		 file );

		/* Clean up
		 */
		result = agdb_test_file_close_source(
		          &file,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
	         "file_io_handle",
	         file_io_handle );

	        AGDB_TEST_ASSERT_IS_NULL(
	         "error",
	         error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	if( created_temp_file != 0 )
	{
		remove(
		 "agdb_test_file_temp.agdb" );
	}
	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libagdb_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( created_temp_file != 0 )
	{
		remove(
		 "agdb_test_file_temp.agdb" );
	}
	return( EXIT_FAILURE );
}

