/*
 * Library compressed_file_header type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "agdb_test_functions.h"
#include "agdb_test_libagdb.h"
#include "agdb_test_libbfio.h"
#include "agdb_test_libcerror.h"
#include "agdb_test_macros.h"
#include "agdb_test_memory.h"
#include "agdb_test_unused.h"

#include "../libagdb/libagdb_compressed_file_header.h"
#include "../libagdb/libagdb_definitions.h"

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

/* Tests the libagdb_compressed_file_header_initialize function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_compressed_file_header_initialize(
     void )
{
	libagdb_compressed_file_header_t *compressed_file_header = NULL;
	libcerror_error_t *error                                 = NULL;
	int result                                               = 0;

#if defined( HAVE_AGDB_TEST_MEMORY )
	int number_of_malloc_fail_tests                          = 1;
	int number_of_memset_fail_tests                          = 1;
	int test_number                                          = 0;
#endif

	/* Test regular cases
	 */
	result = libagdb_compressed_file_header_initialize(
	          &compressed_file_header,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_file_header",
	 compressed_file_header );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_compressed_file_header_free(
	          &compressed_file_header,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "compressed_file_header",
	 compressed_file_header );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_compressed_file_header_initialize(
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

	compressed_file_header = (libagdb_compressed_file_header_t *) 0x12345678UL;

	result = libagdb_compressed_file_header_initialize(
	          &compressed_file_header,
	          &error );

	compressed_file_header = NULL;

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
		/* Test libagdb_compressed_file_header_initialize with malloc failing
		 */
		agdb_test_malloc_attempts_before_fail = test_number;

		result = libagdb_compressed_file_header_initialize(
		          &compressed_file_header,
		          &error );

		if( agdb_test_malloc_attempts_before_fail != -1 )
		{
			agdb_test_malloc_attempts_before_fail = -1;

			if( compressed_file_header != NULL )
			{
				libagdb_compressed_file_header_free(
				 &compressed_file_header,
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
			 "compressed_file_header",
			 compressed_file_header );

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
		/* Test libagdb_compressed_file_header_initialize with memset failing
		 */
		agdb_test_memset_attempts_before_fail = test_number;

		result = libagdb_compressed_file_header_initialize(
		          &compressed_file_header,
		          &error );

		if( agdb_test_memset_attempts_before_fail != -1 )
		{
			agdb_test_memset_attempts_before_fail = -1;

			if( compressed_file_header != NULL )
			{
				libagdb_compressed_file_header_free(
				 &compressed_file_header,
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
			 "compressed_file_header",
			 compressed_file_header );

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
	if( compressed_file_header != NULL )
	{
		libagdb_compressed_file_header_free(
		 &compressed_file_header,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_compressed_file_header_free function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_compressed_file_header_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libagdb_compressed_file_header_free(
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

/* Tests the libagdb_compressed_file_header_read_data function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_compressed_file_header_read_data(
     void )
{
	uint8_t vista_data[ 12 ]        = { 'M', 'E', 'M', 'O', 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
	uint8_t win7_data[ 12 ]         = { 'M', 'E', 'M', '0', 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
	uint8_t win8_0_data[ 12 ]       = { 'M', 'E', 'M', 0xb0, 0x00, 0x30, 0x00, 0x00, 0x11, 0x22, 0x33, 0x44 };
	uint8_t win8_1_data[ 12 ]       = { 'M', 'A', 'M', 0x84, 0x00, 0x40, 0x00, 0x00, 0x55, 0x66, 0x77, 0x88 };
	uint8_t uncompressed_data[ 12 ] = { 0x0e, 0x00, 0x00, 0x00, 0x90, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00 };
	uint8_t unknown_sig_data[ 12 ]  = { 0x99, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

	libagdb_compressed_file_header_t *compressed_file_header = NULL;
	libcerror_error_t *error                                 = NULL;
	int result                                               = 0;

	/* Initialize test
	 */
	result = libagdb_compressed_file_header_initialize(
	          &compressed_file_header,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_file_header",
	 compressed_file_header );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases: Vista, Win7, Win8.0, Win8.1, Uncompressed (0x0e, 0x05, 0x0f, matching file_size)
	 */
	result = libagdb_compressed_file_header_read_data(
	          compressed_file_header,
	          vista_data,
	          8,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_UINT8(
	 "compressed_file_header->file_type",
	 compressed_file_header->file_type,
	 (uint8_t) LIBAGDB_FILE_TYPE_COMPRESSED_VISTA );

	AGDB_TEST_ASSERT_EQUAL_UINT32(
	 "compressed_file_header->uncompressed_block_size",
	 compressed_file_header->uncompressed_block_size,
	 (uint32_t) 4096 );

	AGDB_TEST_ASSERT_EQUAL_UINT32(
	 "compressed_file_header->uncompressed_data_size",
	 compressed_file_header->uncompressed_data_size,
	 (uint32_t) 0x1000UL );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_compressed_file_header_read_data(
	          compressed_file_header,
	          win7_data,
	          8,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_UINT8(
	 "compressed_file_header->file_type",
	 compressed_file_header->file_type,
	 (uint8_t) LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS7 );

	AGDB_TEST_ASSERT_EQUAL_UINT32(
	 "compressed_file_header->uncompressed_block_size",
	 compressed_file_header->uncompressed_block_size,
	 (uint32_t) 65536 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_compressed_file_header_read_data(
	          compressed_file_header,
	          win8_0_data,
	          12,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_UINT8(
	 "compressed_file_header->file_type",
	 compressed_file_header->file_type,
	 (uint8_t) LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS8_0 );

	AGDB_TEST_ASSERT_EQUAL_UINT32(
	 "compressed_file_header->uncompressed_block_size",
	 compressed_file_header->uncompressed_block_size,
	 (uint32_t) 65536 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_compressed_file_header_read_data(
	          compressed_file_header,
	          win8_1_data,
	          12,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_UINT8(
	 "compressed_file_header->file_type",
	 compressed_file_header->file_type,
	 (uint8_t) LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS8_1 );

	AGDB_TEST_ASSERT_EQUAL_UINT32(
	 "compressed_file_header->uncompressed_block_size",
	 compressed_file_header->uncompressed_block_size,
	 (uint32_t) 1441792 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_compressed_file_header_read_data(
	          compressed_file_header,
	          uncompressed_data,
	          12,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_UINT8(
	 "compressed_file_header->file_type",
	 compressed_file_header->file_type,
	 (uint8_t) LIBAGDB_FILE_TYPE_UNCOMPRESSED );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	uncompressed_data[ 0 ] = 0x05;

	result = libagdb_compressed_file_header_read_data(
	          compressed_file_header,
	          uncompressed_data,
	          12,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	uncompressed_data[ 0 ] = 0x0f;

	result = libagdb_compressed_file_header_read_data(
	          compressed_file_header,
	          uncompressed_data,
	          12,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compressed_file_header->file_size = 0x40;

	result = libagdb_compressed_file_header_read_data(
	          compressed_file_header,
	          unknown_sig_data,
	          12,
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
	result = libagdb_compressed_file_header_read_data(
	          NULL,
	          vista_data,
	          12,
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

	result = libagdb_compressed_file_header_read_data(
	          compressed_file_header,
	          NULL,
	          12,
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

	result = libagdb_compressed_file_header_read_data(
	          compressed_file_header,
	          vista_data,
	          7,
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

	result = libagdb_compressed_file_header_read_data(
	          compressed_file_header,
	          vista_data,
	          (size_t) SSIZE_MAX + 1,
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

	/* Test invalid signature with mismatching file size
	 */
	compressed_file_header->file_size = 0x80;

	result = libagdb_compressed_file_header_read_data(
	          compressed_file_header,
	          unknown_sig_data,
	          12,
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

	/* Test Win8.0 and Win8.1 with data_size < 12
	 */
	result = libagdb_compressed_file_header_read_data(
	          compressed_file_header,
	          win8_0_data,
	          8,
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

	result = libagdb_compressed_file_header_read_data(
	          compressed_file_header,
	          win8_1_data,
	          8,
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
	result = libagdb_compressed_file_header_free(
	          &compressed_file_header,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "compressed_file_header",
	 compressed_file_header );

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
	if( compressed_file_header != NULL )
	{
		libagdb_compressed_file_header_free(
		 &compressed_file_header,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_compressed_file_header_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_compressed_file_header_read_file_io_handle(
     void )
{
	uint8_t valid_data[ 16 ]   = { 'M', 'E', 'M', 'O', 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
	uint8_t invalid_data[ 16 ] = { 0x99, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

	libagdb_compressed_file_header_t *compressed_file_header = NULL;
	libbfio_handle_t *file_io_handle                         = NULL;
	libcerror_error_t *error                                 = NULL;
	int result                                               = 0;

	/* Initialize test
	 */
	result = libagdb_compressed_file_header_initialize(
	          &compressed_file_header,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_file_header",
	 compressed_file_header );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          valid_data,
	          16,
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

	/* Test regular cases
	 */
	result = libagdb_compressed_file_header_read_file_io_handle(
	          compressed_file_header,
	          file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_UINT8(
	 "compressed_file_header->file_type",
	 compressed_file_header->file_type,
	 (uint8_t) LIBAGDB_FILE_TYPE_COMPRESSED_VISTA );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_compressed_file_header_read_file_io_handle(
	          NULL,
	          file_io_handle,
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

	result = libagdb_compressed_file_header_read_file_io_handle(
	          compressed_file_header,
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

	result = agdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test data too small
	 */
	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          valid_data,
	          4,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_compressed_file_header_read_file_io_handle(
	          compressed_file_header,
	          file_io_handle,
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

	result = agdb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test invalid header data
	 */
	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          invalid_data,
	          16,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_compressed_file_header_read_file_io_handle(
	          compressed_file_header,
	          file_io_handle,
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

	result = agdb_test_close_file_io_handle(
	          &file_io_handle,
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
	result = libagdb_compressed_file_header_free(
	          &compressed_file_header,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "compressed_file_header",
	 compressed_file_header );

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
	if( compressed_file_header != NULL )
	{
		libagdb_compressed_file_header_free(
		 &compressed_file_header,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc AGDB_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] AGDB_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc AGDB_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] AGDB_TEST_ATTRIBUTE_UNUSED )
#endif
{
	AGDB_TEST_UNREFERENCED_PARAMETER( argc )
	AGDB_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

	AGDB_TEST_RUN(
	 "libagdb_compressed_file_header_initialize",
	 agdb_test_compressed_file_header_initialize );

	AGDB_TEST_RUN(
	 "libagdb_compressed_file_header_free",
	 agdb_test_compressed_file_header_free );

	AGDB_TEST_RUN(
	 "libagdb_compressed_file_header_read_data",
	 agdb_test_compressed_file_header_read_data );

	AGDB_TEST_RUN(
	 "libagdb_compressed_file_header_read_file_io_handle",
	 agdb_test_compressed_file_header_read_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

