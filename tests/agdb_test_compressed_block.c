/*
 * Library compressed_block type test program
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
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )
#include "agdb_test_functions.h"
#include "agdb_test_libbfio.h"
#include "agdb_test_libfcache.h"
#include "agdb_test_libfdata.h"
#endif

#include "agdb_test_libagdb.h"
#include "agdb_test_libcerror.h"
#include "agdb_test_macros.h"
#include "agdb_test_memory.h"
#include "agdb_test_unused.h"

#include "../libagdb/libagdb_compressed_block.h"
#include "../libagdb/libagdb_definitions.h"
#include "../libagdb/libagdb_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

/* Tests the libagdb_compressed_block_initialize function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_compressed_block_initialize(
     void )
{
	libagdb_compressed_block_t *compressed_block = NULL;
	libcerror_error_t *error                     = NULL;
	int result                                   = 0;

#if defined( HAVE_AGDB_TEST_MEMORY )
	int number_of_malloc_fail_tests              = 2;
	int number_of_memset_fail_tests              = 1;
	int test_number                              = 0;
#endif

	/* Test regular cases
	 */
	result = libagdb_compressed_block_initialize(
	          &compressed_block,
	          4096,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_block",
	 compressed_block );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_compressed_block_free(
	          &compressed_block,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "compressed_block",
	 compressed_block );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_compressed_block_initialize(
	          NULL,
	          4096,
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

	compressed_block = (libagdb_compressed_block_t *) 0x12345678UL;

	result = libagdb_compressed_block_initialize(
	          &compressed_block,
	          4096,
	          &error );

	compressed_block = NULL;

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libagdb_compressed_block_initialize(
	          &compressed_block,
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

	result = libagdb_compressed_block_initialize(
	          &compressed_block,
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

#if defined( HAVE_AGDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libagdb_compressed_block_initialize with malloc failing
		 */
		agdb_test_malloc_attempts_before_fail = test_number;

		result = libagdb_compressed_block_initialize(
		          &compressed_block,
		          4096,
		          &error );

		if( agdb_test_malloc_attempts_before_fail != -1 )
		{
			agdb_test_malloc_attempts_before_fail = -1;

			if( compressed_block != NULL )
			{
				libagdb_compressed_block_free(
				 &compressed_block,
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
			 "compressed_block",
			 compressed_block );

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
		/* Test libagdb_compressed_block_initialize with memset failing
		 */
		agdb_test_memset_attempts_before_fail = test_number;

		result = libagdb_compressed_block_initialize(
		          &compressed_block,
		          4096,
		          &error );

		if( agdb_test_memset_attempts_before_fail != -1 )
		{
			agdb_test_memset_attempts_before_fail = -1;

			if( compressed_block != NULL )
			{
				libagdb_compressed_block_free(
				 &compressed_block,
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
			 "compressed_block",
			 compressed_block );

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
	if( compressed_block != NULL )
	{
		libagdb_compressed_block_free(
		 &compressed_block,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_compressed_block_free function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_compressed_block_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libagdb_compressed_block_free(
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

/* LZNT1 compressed data that decompresses to "ABCDEFGH" (8 bytes)
 */
static uint8_t agdb_test_compressed_block_lznt1_data[ 11 ] = {
	0x08, 0x80, 0x00, 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H' };

/* LZXpress Huffman compressed data that decompresses to 26 bytes
 */
static uint8_t agdb_test_compressed_block_lzxpress_data[ 277 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x50, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x45, 0x44, 0x04, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xd8, 0x52, 0x3e, 0xd7, 0x94, 0x11, 0x5b, 0xe9, 0x19, 0x5f, 0xf9, 0xd6, 0x7c, 0xdf, 0x8d, 0x04,
	0x00, 0x00, 0x00, 0x00, 0x00 };

/* Tests the libagdb_compressed_block_read function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_compressed_block_read(
     void )
{
	uint8_t corrupt_data[ 16 ] = {
		0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
		0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };

	libagdb_compressed_block_t *compressed_block = NULL;
	libagdb_io_handle_t *io_handle               = NULL;
	libbfio_handle_t *file_io_handle             = NULL;
	libcerror_error_t *error                     = NULL;
	uint8_t file_types[ 3 ]                      = {
		LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS7,
		LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS8_0,
		LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS8_1 };
	int file_type_index                          = 0;
	int result                                   = 0;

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

	/* Test regular case: Vista LZNT1
	 */
	io_handle->file_type = LIBAGDB_FILE_TYPE_COMPRESSED_VISTA;

	result = libagdb_compressed_block_initialize(
	          &compressed_block,
	          8,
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
	          agdb_test_compressed_block_lznt1_data,
	          11,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_compressed_block_read(
	          compressed_block,
	          io_handle,
	          file_io_handle,
	          0,
	          11,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          compressed_block->data,
	          "ABCDEFGH",
	          8 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libagdb_compressed_block_read(
	          NULL,
	          io_handle,
	          file_io_handle,
	          0,
	          11,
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

	result = libagdb_compressed_block_read(
	          compressed_block,
	          io_handle,
	          file_io_handle,
	          0,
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

	result = libagdb_compressed_block_read(
	          compressed_block,
	          io_handle,
	          file_io_handle,
	          0,
	          (size_t) MEMORY_MAXIMUM_ALLOCATION_SIZE + 1,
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

	/* Test read past end of buffer
	 */
	result = libagdb_compressed_block_read(
	          compressed_block,
	          io_handle,
	          file_io_handle,
	          0,
	          64,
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

	/* Test unsupported file_type (decompress result remains 0)
	 */
	io_handle->file_type = LIBAGDB_FILE_TYPE_UNCOMPRESSED;

	result = libagdb_compressed_block_read(
	          compressed_block,
	          io_handle,
	          file_io_handle,
	          0,
	          11,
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

	/* Test corrupt data decompression failure
	 */
	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          corrupt_data,
	          16,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->file_type = LIBAGDB_FILE_TYPE_COMPRESSED_VISTA;

	result = libagdb_compressed_block_read(
	          compressed_block,
	          io_handle,
	          file_io_handle,
	          0,
	          16,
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

	result = libagdb_compressed_block_free(
	          &compressed_block,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases: Windows 7, 8.0, 8.1 LZXpress Huffman
	 */
	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          agdb_test_compressed_block_lzxpress_data,
	          277,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( file_type_index = 0;
	     file_type_index < 3;
	     file_type_index++ )
	{
		io_handle->file_type = file_types[ file_type_index ];

		result = libagdb_compressed_block_initialize(
		          &compressed_block,
		          26,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libagdb_compressed_block_read(
		          compressed_block,
		          io_handle,
		          file_io_handle,
		          0,
		          277,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libagdb_compressed_block_free(
		          &compressed_block,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( compressed_block != NULL )
	{
		libagdb_compressed_block_free(
		 &compressed_block,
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

/* Tests the libagdb_compressed_block_read_element_data function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_compressed_block_read_element_data(
     void )
{
	libagdb_compressed_block_t *compressed_block = NULL;
	libagdb_io_handle_t *io_handle               = NULL;
	libbfio_handle_t *file_io_handle             = NULL;
	libcerror_error_t *error                     = NULL;
	libfcache_cache_t *cache                     = NULL;
	libfdata_list_t *list                        = NULL;
	libfdata_list_element_t *element             = NULL;
	int element_index                            = 0;
	int result                                   = 0;

	/* Initialize test
	 */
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

	io_handle->file_type               = LIBAGDB_FILE_TYPE_COMPRESSED_VISTA;
	io_handle->uncompressed_block_size = 4096;

	result = libfdata_list_initialize(
	          &list,
	          (intptr_t *) io_handle,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_list_element_t *, libfdata_cache_t *, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libagdb_compressed_block_read_element_data,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_NON_MANAGED,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_append_element_with_mapped_size(
	          list,
	          &element_index,
	          0,
	          0,
	          11,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
	          8,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_initialize(
	          &cache,
	          16,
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
	          agdb_test_compressed_block_lznt1_data,
	          11,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case via libfdata_list_get_element_value_by_index
	 */
	result = libfdata_list_get_element_value_by_index(
	          list,
	          (intptr_t *) file_io_handle,
	          (libfdata_cache_t *) cache,
	          0,
	          (intptr_t **) &compressed_block,
	          0,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_block",
	 compressed_block );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_get_list_element_by_index(
	          list,
	          0,
	          &element,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "element",
	 element );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_compressed_block_read_element_data(
	          NULL,
	          file_io_handle,
	          element,
	          cache,
	          0,
	          0,
	          11,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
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

	io_handle->file_type = LIBAGDB_FILE_TYPE_UNCOMPRESSED;

	result = libagdb_compressed_block_read_element_data(
	          io_handle,
	          file_io_handle,
	          element,
	          cache,
	          0,
	          0,
	          11,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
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

	io_handle->file_type = LIBAGDB_FILE_TYPE_COMPRESSED_VISTA;

	result = libagdb_compressed_block_read_element_data(
	          io_handle,
	          file_io_handle,
	          element,
	          cache,
	          0,
	          0,
	          (size64_t) SSIZE_MAX + 1,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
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

	result = libagdb_compressed_block_read_element_data(
	          io_handle,
	          file_io_handle,
	          element,
	          cache,
	          0,
	          0,
	          11,
	          0,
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

	result = libagdb_compressed_block_read_element_data(
	          io_handle,
	          file_io_handle,
	          NULL,
	          cache,
	          0,
	          0,
	          11,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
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

	/* Test uncompressed_size > io_handle->uncompressed_block_size for Vista, Win7, Win8.0
	 * and Win8.1 skipping the block-size upper bound check
	 */
	io_handle->uncompressed_block_size = 4;

	{
		uint8_t file_types[ 3 ] = {
			LIBAGDB_FILE_TYPE_COMPRESSED_VISTA,
			LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS7,
			LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS8_0 };
		int type_index          = 0;

		for( type_index = 0;
		     type_index < 3;
		     type_index++ )
		{
			io_handle->file_type = file_types[ type_index ];

			result = libagdb_compressed_block_read_element_data(
			          io_handle,
			          file_io_handle,
			          element,
			          cache,
			          0,
			          0,
			          11,
			          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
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
		}
	}
	io_handle->file_type = LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS8_1;

	result = libagdb_compressed_block_read_element_data(
	          io_handle,
	          file_io_handle,
	          element,
	          cache,
	          0,
	          0,
	          11,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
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

	io_handle->file_type               = LIBAGDB_FILE_TYPE_COMPRESSED_VISTA;
	io_handle->uncompressed_block_size = 4096;

	/* Test libagdb_compressed_block_read failure (size 0)
	 */
	result = libagdb_compressed_block_read_element_data(
	          io_handle,
	          file_io_handle,
	          element,
	          cache,
	          0,
	          0,
	          0,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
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

	/* Test libfdata_list_element_set_element_value failure (cache == NULL)
	 */
	result = libagdb_compressed_block_read_element_data(
	          io_handle,
	          file_io_handle,
	          element,
	          NULL,
	          0,
	          0,
	          11,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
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

	/* Test element with mapped size 0 (initialize fails)
	 */
	result = libfdata_list_append_element_with_mapped_size(
	          list,
	          &element_index,
	          0,
	          0,
	          11,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
	          0,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_get_list_element_by_index(
	          list,
	          element_index,
	          &element,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_compressed_block_read_element_data(
	          io_handle,
	          file_io_handle,
	          element,
	          cache,
	          0,
	          0,
	          11,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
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

	result = libfcache_cache_free(
	          &cache,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_free(
	          &list,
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
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	if( list != NULL )
	{
		libfdata_list_free(
		 &list,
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
	 "libagdb_compressed_block_initialize",
	 agdb_test_compressed_block_initialize );

	AGDB_TEST_RUN(
	 "libagdb_compressed_block_free",
	 agdb_test_compressed_block_free );

	AGDB_TEST_RUN(
	 "libagdb_compressed_block_read",
	 agdb_test_compressed_block_read );

	AGDB_TEST_RUN(
	 "libagdb_compressed_block_read_element_data",
	 agdb_test_compressed_block_read_element_data );

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

