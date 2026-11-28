/*
 * Library compressed_blocks_stream_data_handle type test program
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
#include "../libagdb/libagdb_compressed_blocks_stream_data_handle.h"
#include "../libagdb/libagdb_definitions.h"
#include "../libagdb/libagdb_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

/* Tests the libagdb_compressed_blocks_stream_data_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_compressed_blocks_stream_data_handle_initialize(
     void )
{
	libagdb_compressed_blocks_stream_data_handle_t *compressed_blocks_stream_data_handle = NULL;
	libcerror_error_t *error                                                             = NULL;
	int result                                                                           = 0;

#if defined( HAVE_AGDB_TEST_MEMORY )
	int number_of_malloc_fail_tests                                                      = 1;
	int number_of_memset_fail_tests                                                      = 1;
	int test_number                                                                      = 0;
#endif

	/* Test regular cases
	 */
	result = libagdb_compressed_blocks_stream_data_handle_initialize(
	          &compressed_blocks_stream_data_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_blocks_stream_data_handle",
	 compressed_blocks_stream_data_handle );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_compressed_blocks_stream_data_handle_free(
	          &compressed_blocks_stream_data_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "compressed_blocks_stream_data_handle",
	 compressed_blocks_stream_data_handle );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_compressed_blocks_stream_data_handle_initialize(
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

	compressed_blocks_stream_data_handle = (libagdb_compressed_blocks_stream_data_handle_t *) 0x12345678UL;

	result = libagdb_compressed_blocks_stream_data_handle_initialize(
	          &compressed_blocks_stream_data_handle,
	          &error );

	compressed_blocks_stream_data_handle = NULL;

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
		/* Test libagdb_compressed_blocks_stream_data_handle_initialize with malloc failing
		 */
		agdb_test_malloc_attempts_before_fail = test_number;

		result = libagdb_compressed_blocks_stream_data_handle_initialize(
		          &compressed_blocks_stream_data_handle,
		          &error );

		if( agdb_test_malloc_attempts_before_fail != -1 )
		{
			agdb_test_malloc_attempts_before_fail = -1;

			if( compressed_blocks_stream_data_handle != NULL )
			{
				libagdb_compressed_blocks_stream_data_handle_free(
				 &compressed_blocks_stream_data_handle,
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
			 "compressed_blocks_stream_data_handle",
			 compressed_blocks_stream_data_handle );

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
		/* Test libagdb_compressed_blocks_stream_data_handle_initialize with memset failing
		 */
		agdb_test_memset_attempts_before_fail = test_number;

		result = libagdb_compressed_blocks_stream_data_handle_initialize(
		          &compressed_blocks_stream_data_handle,
		          &error );

		if( agdb_test_memset_attempts_before_fail != -1 )
		{
			agdb_test_memset_attempts_before_fail = -1;

			if( compressed_blocks_stream_data_handle != NULL )
			{
				libagdb_compressed_blocks_stream_data_handle_free(
				 &compressed_blocks_stream_data_handle,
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
			 "compressed_blocks_stream_data_handle",
			 compressed_blocks_stream_data_handle );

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
	if( compressed_blocks_stream_data_handle != NULL )
	{
		libagdb_compressed_blocks_stream_data_handle_free(
		 &compressed_blocks_stream_data_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_compressed_blocks_stream_data_handle_free function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_compressed_blocks_stream_data_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libagdb_compressed_blocks_stream_data_handle_free(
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

/* Tests the libagdb_compressed_blocks_stream_data_handle_read_segment_data function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_compressed_blocks_stream_data_handle_read_segment_data(
     void )
{
	uint8_t compressed_data[ 11 ] = {
		0x08, 0x80, 0x00, 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H' };

	uint8_t segment_data[ 16 ];

	libagdb_compressed_blocks_stream_data_handle_t *data_handle = NULL;
	libagdb_io_handle_t *io_handle                              = NULL;
	libbfio_handle_t *file_io_handle                            = NULL;
	libcerror_error_t *error                                    = NULL;
	libfcache_cache_t *cache                                    = NULL;
	libfdata_list_t *list                                       = NULL;
	ssize_t read_count                                          = 0;
	int element_index                                           = 0;
	int result                                                  = 0;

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

	result = libagdb_compressed_blocks_stream_data_handle_initialize(
	          &data_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	data_handle->compressed_blocks_list  = list;
	data_handle->compressed_blocks_cache = cache;

	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          compressed_data,
	          11,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: read partial block (4 bytes)
	 */
	read_count = libagdb_compressed_blocks_stream_data_handle_read_segment_data(
	              data_handle,
	              (intptr_t *) file_io_handle,
	              0,
	              0,
	              segment_data,
	              4,
	              0,
	              0,
	              &error );

	AGDB_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          segment_data,
	          "ABCD",
	          4 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular case: read requesting more than remaining block size (clamps to 4 bytes)
	 */
	read_count = libagdb_compressed_blocks_stream_data_handle_read_segment_data(
	              data_handle,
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
	 (ssize_t) 4 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          segment_data,
	          "EFGH",
	          4 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	read_count = libagdb_compressed_blocks_stream_data_handle_read_segment_data(
	              NULL,
	              (intptr_t *) file_io_handle,
	              0,
	              0,
	              segment_data,
	              4,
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

	read_count = libagdb_compressed_blocks_stream_data_handle_read_segment_data(
	              data_handle,
	              (intptr_t *) file_io_handle,
	              0,
	              0,
	              NULL,
	              4,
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

	read_count = libagdb_compressed_blocks_stream_data_handle_read_segment_data(
	              data_handle,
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

	/* Test reading past end of list (current_offset == 8)
	 */
	read_count = libagdb_compressed_blocks_stream_data_handle_read_segment_data(
	              data_handle,
	              (intptr_t *) file_io_handle,
	              0,
	              0,
	              segment_data,
	              4,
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

	/* Test element whose mapped size exceeds decompressed data_size (segment_data_offset >= compressed_block->data_size)
	 */
	result = libfdata_list_append_element_with_mapped_size(
	          list,
	          &element_index,
	          0,
	          0,
	          11,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
	          16,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	data_handle->current_offset = 18;

	read_count = libagdb_compressed_blocks_stream_data_handle_read_segment_data(
	              data_handle,
	              (intptr_t *) file_io_handle,
	              1,
	              0,
	              segment_data,
	              4,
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

	result = libagdb_compressed_blocks_stream_data_handle_free(
	          &data_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( data_handle != NULL )
	{
		libagdb_compressed_blocks_stream_data_handle_free(
		 &data_handle,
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

/* Tests the libagdb_compressed_blocks_stream_data_handle_seek_segment_offset function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_compressed_blocks_stream_data_handle_seek_segment_offset(
     void )
{
	libagdb_compressed_blocks_stream_data_handle_t *data_handle = NULL;
	libcerror_error_t *error                                    = NULL;
	off64_t offset                                              = 0;
	int result                                                  = 0;

	/* Initialize test
	 */
	result = libagdb_compressed_blocks_stream_data_handle_initialize(
	          &data_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "data_handle",
	 data_handle );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	offset = libagdb_compressed_blocks_stream_data_handle_seek_segment_offset(
	          data_handle,
	          NULL,
	          0,
	          0,
	          16,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 16 );

	AGDB_TEST_ASSERT_EQUAL_INT64(
	 "data_handle->current_offset",
	 data_handle->current_offset,
	 (int64_t) 16 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libagdb_compressed_blocks_stream_data_handle_seek_segment_offset(
	          NULL,
	          NULL,
	          0,
	          0,
	          16,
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

	offset = libagdb_compressed_blocks_stream_data_handle_seek_segment_offset(
	          data_handle,
	          NULL,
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
	result = libagdb_compressed_blocks_stream_data_handle_free(
	          &data_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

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
	if( data_handle != NULL )
	{
		libagdb_compressed_blocks_stream_data_handle_free(
		 &data_handle,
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
	 "libagdb_compressed_blocks_stream_data_handle_initialize",
	 agdb_test_compressed_blocks_stream_data_handle_initialize );

	AGDB_TEST_RUN(
	 "libagdb_compressed_blocks_stream_data_handle_free",
	 agdb_test_compressed_blocks_stream_data_handle_free );

	AGDB_TEST_RUN(
	 "libagdb_compressed_blocks_stream_data_handle_read_segment_data",
	 agdb_test_compressed_blocks_stream_data_handle_read_segment_data );

	AGDB_TEST_RUN(
	 "libagdb_compressed_blocks_stream_data_handle_seek_segment_offset",
	 agdb_test_compressed_blocks_stream_data_handle_seek_segment_offset );

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

