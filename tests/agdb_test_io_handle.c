/*
 * Library io_handle type test program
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

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )
#include "agdb_test_functions.h"
#include "agdb_test_libbfio.h"
#include "agdb_test_libfdata.h"
#endif

#include "agdb_test_libagdb.h"
#include "agdb_test_libcerror.h"
#include "agdb_test_macros.h"
#include "agdb_test_memory.h"
#include "agdb_test_unused.h"

#include "../libagdb/libagdb_definitions.h"
#include "../libagdb/libagdb_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

/* Tests the libagdb_io_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_io_handle_initialize(
     void )
{
	libagdb_io_handle_t *io_handle  = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_AGDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libagdb_io_handle_initialize(
	          &io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_io_handle_free(
	          &io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_io_handle_initialize(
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

	io_handle = (libagdb_io_handle_t *) 0x12345678UL;

	result = libagdb_io_handle_initialize(
	          &io_handle,
	          &error );

	io_handle = NULL;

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
		/* Test libagdb_io_handle_initialize with malloc failing
		 */
		agdb_test_malloc_attempts_before_fail = test_number;

		result = libagdb_io_handle_initialize(
		          &io_handle,
		          &error );

		if( agdb_test_malloc_attempts_before_fail != -1 )
		{
			agdb_test_malloc_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libagdb_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
		/* Test libagdb_io_handle_initialize with memset failing
		 */
		agdb_test_memset_attempts_before_fail = test_number;

		result = libagdb_io_handle_initialize(
		          &io_handle,
		          &error );

		if( agdb_test_memset_attempts_before_fail != -1 )
		{
			agdb_test_memset_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libagdb_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
	if( io_handle != NULL )
	{
		libagdb_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_io_handle_free function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_io_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libagdb_io_handle_free(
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

/* Tests the libagdb_io_handle_clear function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_io_handle_clear(
     void )
{
	libagdb_io_handle_t *io_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Initialize test
	 */
	result = libagdb_io_handle_initialize(
	          &io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libagdb_io_handle_clear(
	          io_handle,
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
	result = libagdb_io_handle_clear(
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

#if defined( HAVE_AGDB_TEST_MEMORY )

	/* Test libagdb_io_handle_clear with memset failing
	 */
	agdb_test_memset_attempts_before_fail = 0;

	result = libagdb_io_handle_clear(
	          io_handle,
	          &error );

	if( agdb_test_memset_attempts_before_fail != -1 )
	{
		agdb_test_memset_attempts_before_fail = -1;
	}
	else
	{
		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		AGDB_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_AGDB_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libagdb_io_handle_free(
	          &io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( io_handle != NULL )
	{
		libagdb_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_io_handle_read_compressed_blocks function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_io_handle_read_compressed_blocks(
     void )
{
	uint8_t file_data[ 64 ];

	libagdb_io_handle_t *io_handle          = NULL;
	libbfio_handle_t *file_io_handle        = NULL;
	libcerror_error_t *error                = NULL;
	libfdata_list_t *compressed_blocks_list = NULL;
	int number_of_elements                  = 0;
	int result                              = 0;

	/* Initialize test
	 */
	memory_set(
	 file_data,
	 0,
	 64 );

	result = libagdb_io_handle_initialize(
	          &io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_initialize(
	          &compressed_blocks_list,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          64,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: Vista (2 blocks + trailing data)
	 * Block 0 at offset 8: size field 0x8008 -> block size (8 + 3) = 11 bytes, next at 19
	 * Block 1 at offset 19: size field 0x8005 -> block size (5 + 3) = 8 bytes, next at 27 (< 64 trailing)
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( file_data[ 8 ] ),
	 0x8008 );
	byte_stream_copy_from_uint16_little_endian(
	 &( file_data[ 19 ] ),
	 0x8005 );

	io_handle->file_type               = LIBAGDB_FILE_TYPE_COMPRESSED_VISTA;
	io_handle->file_size               = 64;
	io_handle->uncompressed_block_size = 4096;
	io_handle->uncompressed_data_size  = 5000;

	result = libagdb_io_handle_read_compressed_blocks(
	          io_handle,
	          file_io_handle,
	          compressed_blocks_list,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_get_number_of_elements(
	          compressed_blocks_list,
	          &number_of_elements,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_elements",
	 number_of_elements,
	 2 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_empty(
	          compressed_blocks_list,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case: Windows 7
	 */
	memory_set(
	 file_data,
	 0,
	 64 );
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 8 ] ),
	 10 );

	io_handle->file_type               = LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS7;
	io_handle->file_size               = 22;
	io_handle->uncompressed_block_size = 65536;
	io_handle->uncompressed_data_size  = 100;

	result = libagdb_io_handle_read_compressed_blocks(
	          io_handle,
	          file_io_handle,
	          compressed_blocks_list,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_empty(
	          compressed_blocks_list,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case: Windows 8.0
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 12 ] ),
	 12 );

	io_handle->file_type               = LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS8_0;
	io_handle->file_size               = 28;
	io_handle->uncompressed_block_size = 65536;
	io_handle->uncompressed_data_size  = 100;

	result = libagdb_io_handle_read_compressed_blocks(
	          io_handle,
	          file_io_handle,
	          compressed_blocks_list,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_empty(
	          compressed_blocks_list,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case: Windows 8.1 (uncompressed_data_size not multiple of block size, and exact multiple)
	 */
	io_handle->file_type               = LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS8_1;
	io_handle->file_size               = 32;
	io_handle->uncompressed_block_size = 1024;
	io_handle->uncompressed_data_size  = 500;

	result = libagdb_io_handle_read_compressed_blocks(
	          io_handle,
	          file_io_handle,
	          compressed_blocks_list,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_empty(
	          compressed_blocks_list,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->uncompressed_data_size = 1024;

	result = libagdb_io_handle_read_compressed_blocks(
	          io_handle,
	          file_io_handle,
	          compressed_blocks_list,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_empty(
	          compressed_blocks_list,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libagdb_io_handle_read_compressed_blocks(
	          NULL,
	          file_io_handle,
	          compressed_blocks_list,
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

	/* Unsupported file_type
	 */
	io_handle->file_type = LIBAGDB_FILE_TYPE_UNCOMPRESSED;

	result = libagdb_io_handle_read_compressed_blocks(
	          io_handle,
	          file_io_handle,
	          compressed_blocks_list,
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

	/* Invalid uncompressed_data_size vs file_size bounds check
	 */
	io_handle->file_type               = LIBAGDB_FILE_TYPE_COMPRESSED_VISTA;
	io_handle->file_size               = 16;
	io_handle->uncompressed_block_size = 4096;
	io_handle->uncompressed_data_size  = 4096 * 100;

	result = libagdb_io_handle_read_compressed_blocks(
	          io_handle,
	          file_io_handle,
	          compressed_blocks_list,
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

	/* Vista with compressed_block_size == 0
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( file_data[ 8 ] ),
	 0x8000 );
	io_handle->file_type               = LIBAGDB_FILE_TYPE_COMPRESSED_VISTA;
	io_handle->file_size               = 32;
	io_handle->uncompressed_block_size = 4096;
	io_handle->uncompressed_data_size  = 100;

	result = libagdb_io_handle_read_compressed_blocks(
	          io_handle,
	          file_io_handle,
	          compressed_blocks_list,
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

	/* Win7 with compressed_block_size == 0
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 8 ] ),
	 0 );
	io_handle->file_type               = LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS7;
	io_handle->file_size               = 32;
	io_handle->uncompressed_block_size = 65536;
	io_handle->uncompressed_data_size  = 100;

	result = libagdb_io_handle_read_compressed_blocks(
	          io_handle,
	          file_io_handle,
	          compressed_blocks_list,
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

	/* Win8.1 with file_size > UINT32_MAX
	 */
	io_handle->file_type               = LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS8_1;
	io_handle->file_size               = (size64_t) UINT32_MAX + 1;
	io_handle->uncompressed_block_size = 1441792;
	io_handle->uncompressed_data_size  = 100;

	result = libagdb_io_handle_read_compressed_blocks(
	          io_handle,
	          file_io_handle,
	          compressed_blocks_list,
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

	/* Read failure (NULL file_io_handle)
	 */
	io_handle->file_type               = LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS7;
	io_handle->file_size               = 32;
	io_handle->uncompressed_block_size = 65536;
	io_handle->uncompressed_data_size  = 100;

	result = libagdb_io_handle_read_compressed_blocks(
	          io_handle,
	          NULL,
	          compressed_blocks_list,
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

	/* Append failure (NULL compressed_blocks_list)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 8 ] ),
	 10 );

	result = libagdb_io_handle_read_compressed_blocks(
	          io_handle,
	          file_io_handle,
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

	/* Clean up
	 */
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

	result = libfdata_list_free(
	          &compressed_blocks_list,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_io_handle_free(
	          &io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( compressed_blocks_list != NULL )
	{
		libfdata_list_free(
		 &compressed_blocks_list,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libagdb_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_io_handle_read_segment_data function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_io_handle_read_segment_data(
     void )
{
	uint8_t file_data[ 16 ] = "0123456789abcdef";
	uint8_t segment_data[ 16 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          16,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_count = libagdb_io_handle_read_segment_data(
	              NULL,
	              (intptr_t *) file_io_handle,
	              0,
	              0,
	              segment_data,
	              8,
	              0,
	              0,
	              &error );

	AGDB_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          segment_data,
	          "01234567",
	          8 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	read_count = libagdb_io_handle_read_segment_data(
	              NULL,
	              (intptr_t *) file_io_handle,
	              0,
	              0,
	              segment_data,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              0,
	              &error );

	AGDB_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libagdb_io_handle_read_segment_data(
	              NULL,
	              (intptr_t *) file_io_handle,
	              0,
	              0,
	              segment_data,
	              16,
	              0,
	              0,
	              &error );

	AGDB_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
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

/* Tests the libagdb_io_handle_seek_segment_offset function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_io_handle_seek_segment_offset(
     void )
{
	uint8_t file_data[ 16 ] = "0123456789abcdef";

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	off64_t offset                   = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          16,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	offset = libagdb_io_handle_seek_segment_offset(
	          NULL,
	          (intptr_t *) file_io_handle,
	          0,
	          0,
	          8,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 8 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libagdb_io_handle_seek_segment_offset(
	          NULL,
	          NULL,
	          0,
	          0,
	          8,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libagdb_io_handle_seek_segment_offset(
	          NULL,
	          (intptr_t *) file_io_handle,
	          0,
	          0,
	          -1,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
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
	 "libagdb_io_handle_initialize",
	 agdb_test_io_handle_initialize );

	AGDB_TEST_RUN(
	 "libagdb_io_handle_free",
	 agdb_test_io_handle_free );

	AGDB_TEST_RUN(
	 "libagdb_io_handle_clear",
	 agdb_test_io_handle_clear );

	AGDB_TEST_RUN(
	 "libagdb_io_handle_read_compressed_blocks",
	 agdb_test_io_handle_read_compressed_blocks );

	AGDB_TEST_RUN(
	 "libagdb_io_handle_read_segment_data",
	 agdb_test_io_handle_read_segment_data );

	AGDB_TEST_RUN(
	 "libagdb_io_handle_seek_segment_offset",
	 agdb_test_io_handle_seek_segment_offset );

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

