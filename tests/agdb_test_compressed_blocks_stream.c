/*
 * Library compressed_blocks_stream functions test program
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

#include "agdb_test_functions.h"
#include "agdb_test_libagdb.h"
#include "agdb_test_libbfio.h"
#include "agdb_test_libcerror.h"
#include "agdb_test_libfcache.h"
#include "agdb_test_libfdata.h"
#include "agdb_test_macros.h"
#include "agdb_test_memory.h"
#include "agdb_test_unused.h"

#include "../libagdb/libagdb_compressed_block.h"
#include "../libagdb/libagdb_compressed_blocks_stream.h"
#include "../libagdb/libagdb_definitions.h"
#include "../libagdb/libagdb_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

/* Tests the libagdb_compressed_blocks_stream_initialize function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_compressed_blocks_stream_initialize(
     void )
{
	/* Two LZNT1 blocks: "ABCDEFGH" (11 bytes) + "12345678" (11 bytes)
	 */
	uint8_t compressed_data[ 22 ] = {
		0x08, 0x80, 0x00, 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H',
		0x08, 0x80, 0x00, '1', '2', '3', '4', '5', '6', '7', '8' };

	uint8_t read_buffer[ 16 ];

	libagdb_io_handle_t *io_handle             = NULL;
	libbfio_handle_t *file_io_handle           = NULL;
	libcerror_error_t *error                   = NULL;
	libfcache_cache_t *compressed_blocks_cache = NULL;
	libfdata_list_t *compressed_blocks_list    = NULL;
	libfdata_stream_t *compressed_blocks_stream = NULL;
	ssize_t read_count                         = 0;
	int element_index                          = 0;
	int result                                 = 0;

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

	io_handle->file_type               = LIBAGDB_FILE_TYPE_COMPRESSED_VISTA;
	io_handle->uncompressed_block_size = 4096;

	result = libfdata_list_initialize(
	          &compressed_blocks_list,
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

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_blocks_list",
	 compressed_blocks_list );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_initialize(
	          &compressed_blocks_cache,
	          16,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_blocks_cache",
	 compressed_blocks_cache );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: empty list
	 */
	result = libagdb_compressed_blocks_stream_initialize(
	          &compressed_blocks_stream,
	          compressed_blocks_list,
	          compressed_blocks_cache,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_blocks_stream",
	 compressed_blocks_stream );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: stream already set
	 */
	result = libagdb_compressed_blocks_stream_initialize(
	          &compressed_blocks_stream,
	          compressed_blocks_list,
	          compressed_blocks_cache,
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

	/* Notice on_error freed compressed_blocks_stream when it was non-NULL
	 */
	AGDB_TEST_ASSERT_IS_NULL(
	 "compressed_blocks_stream",
	 compressed_blocks_stream );

	/* Append two compressed blocks and test reading through the stream
	 */
	result = libfdata_list_append_element_with_mapped_size(
	          compressed_blocks_list,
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

	result = libfdata_list_append_element_with_mapped_size(
	          compressed_blocks_list,
	          &element_index,
	          0,
	          11,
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

	result = libagdb_compressed_blocks_stream_initialize(
	          &compressed_blocks_stream,
	          compressed_blocks_list,
	          compressed_blocks_cache,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_blocks_stream",
	 compressed_blocks_stream );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          compressed_data,
	          22,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libfdata_stream_read_buffer_at_offset(
	              compressed_blocks_stream,
	              (intptr_t *) file_io_handle,
	              read_buffer,
	              16,
	              0,
	              0,
	              &error );

	AGDB_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          read_buffer,
	          "ABCDEFGH12345678",
	          16 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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

	result = libfdata_stream_free(
	          &compressed_blocks_stream,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "compressed_blocks_stream",
	 compressed_blocks_stream );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_compressed_blocks_stream_initialize(
	          NULL,
	          compressed_blocks_list,
	          compressed_blocks_cache,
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

	result = libagdb_compressed_blocks_stream_initialize(
	          &compressed_blocks_stream,
	          NULL,
	          compressed_blocks_cache,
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
	result = libfcache_cache_free(
	          &compressed_blocks_cache,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "compressed_blocks_cache",
	 compressed_blocks_cache );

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
	 "compressed_blocks_list",
	 compressed_blocks_list );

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
	if( compressed_blocks_stream != NULL )
	{
		libfdata_stream_free(
		 &compressed_blocks_stream,
		 NULL );
	}
	if( compressed_blocks_cache != NULL )
	{
		libfcache_cache_free(
		 &compressed_blocks_cache,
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
	 "libagdb_compressed_blocks_stream_initialize",
	 agdb_test_compressed_blocks_stream_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
