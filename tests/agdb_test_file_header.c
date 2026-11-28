/*
 * Library file_header type test program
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
#include "agdb_test_libfdata.h"
#include "agdb_test_macros.h"
#include "agdb_test_memory.h"
#include "agdb_test_unused.h"

#include "../libagdb/libagdb_definitions.h"
#include "../libagdb/libagdb_file_header.h"
#include "../libagdb/libagdb_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

/* Tests the libagdb_file_header_initialize function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_header_initialize(
     void )
{
	libagdb_file_header_t *file_header = NULL;
	libcerror_error_t *error           = NULL;
	int result                         = 0;

#if defined( HAVE_AGDB_TEST_MEMORY )
	int number_of_malloc_fail_tests    = 1;
	int number_of_memset_fail_tests    = 1;
	int test_number                    = 0;
#endif

	/* Test regular cases
	 */
	result = libagdb_file_header_initialize(
	          &file_header,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_header",
	 file_header );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_file_header_free(
	          &file_header,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file_header",
	 file_header );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_file_header_initialize(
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

	file_header = (libagdb_file_header_t *) 0x12345678UL;

	result = libagdb_file_header_initialize(
	          &file_header,
	          &error );

	file_header = NULL;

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
		/* Test libagdb_file_header_initialize with malloc failing
		 */
		agdb_test_malloc_attempts_before_fail = test_number;

		result = libagdb_file_header_initialize(
		          &file_header,
		          &error );

		if( agdb_test_malloc_attempts_before_fail != -1 )
		{
			agdb_test_malloc_attempts_before_fail = -1;

			if( file_header != NULL )
			{
				libagdb_file_header_free(
				 &file_header,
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
			 "file_header",
			 file_header );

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
		/* Test libagdb_file_header_initialize with memset failing
		 */
		agdb_test_memset_attempts_before_fail = test_number;

		result = libagdb_file_header_initialize(
		          &file_header,
		          &error );

		if( agdb_test_memset_attempts_before_fail != -1 )
		{
			agdb_test_memset_attempts_before_fail = -1;

			if( file_header != NULL )
			{
				libagdb_file_header_free(
				 &file_header,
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
			 "file_header",
			 file_header );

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
	if( file_header != NULL )
	{
		libagdb_file_header_free(
		 &file_header,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_file_header_free function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_header_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libagdb_file_header_free(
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

/* Tests the libagdb_file_header_read_stream function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_file_header_read_stream(
     void )
{
	uint8_t header_data[ 80 ];

	libagdb_file_header_t *file_header = NULL;
	libagdb_io_handle_t *io_handle     = NULL;
	libbfio_handle_t *file_io_handle   = NULL;
	libcerror_error_t *error           = NULL;
	libfdata_stream_t *data_stream     = NULL;
	int result                         = 0;
	int segment_index                  = 0;

	/* Initialize test
	 */
	memory_set(
	 header_data,
	 0,
	 80 );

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

	result = libagdb_file_header_initialize(
	          &file_header,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_header",
	 file_header );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_initialize(
	          &data_stream,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          (ssize_t (*)(intptr_t *, intptr_t *, int, int, uint8_t *, size_t, uint32_t, uint8_t, libcerror_error_t **)) &libagdb_io_handle_read_segment_data,
	          NULL,
	          (off64_t (*)(intptr_t *, intptr_t *, int, int, off64_t, libcerror_error_t **)) &libagdb_io_handle_seek_segment_offset,
	          0,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "data_stream",
	 data_stream );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_append_segment(
	          data_stream,
	          &segment_index,
	          0,
	          0,
	          80,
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
	          header_data,
	          80,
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

	/* Test regular case: uncompressed signature 0x05 (no database header)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( header_data[ 0 ] ),
	 0x00000005UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( header_data[ 4 ] ),
	 80 );
	byte_stream_copy_from_uint32_little_endian(
	 &( header_data[ 8 ] ),
	 80 );

	io_handle->file_type              = LIBAGDB_FILE_TYPE_UNCOMPRESSED;
	io_handle->uncompressed_data_size = 80;

	result = libagdb_file_header_read_stream(
	          file_header,
	          io_handle,
	          data_stream,
	          file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_UINT32(
	 "file_header->signature",
	 file_header->signature,
	 (uint32_t) 0x00000005UL );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: uncompressed signature 0x0e with database header
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( header_data[ 0 ] ),
	 0x0000000eUL );
	/* number_of_volumes = 1 at offset 12 + 40 = 52
	 */
	header_data[ 52 ] = 1;
	/* number_of_sources = 2 at offset 12 + 52 = 64
	 */
	header_data[ 64 ] = 2;

	result = libagdb_file_header_read_stream(
	          file_header,
	          io_handle,
	          data_stream,
	          file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_UINT32(
	 "file_header->signature",
	 file_header->signature,
	 (uint32_t) 0x0000000eUL );

	AGDB_TEST_ASSERT_EQUAL_UINT32(
	 "file_header->size",
	 file_header->size,
	 (uint32_t) 80 );

	AGDB_TEST_ASSERT_EQUAL_UINT32(
	 "file_header->number_of_volumes",
	 file_header->number_of_volumes,
	 (uint32_t) 1 );

	AGDB_TEST_ASSERT_EQUAL_UINT32(
	 "file_header->number_of_sources",
	 file_header->number_of_sources,
	 (uint32_t) 2 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: uncompressed signature 0x0f
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( header_data[ 0 ] ),
	 0x0000000fUL );

	result = libagdb_file_header_read_stream(
	          file_header,
	          io_handle,
	          data_stream,
	          file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: compressed Vista & Windows 7 with signature 0x0e
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( header_data[ 0 ] ),
	 0x0000000eUL );

	io_handle->file_type = LIBAGDB_FILE_TYPE_COMPRESSED_VISTA;

	result = libagdb_file_header_read_stream(
	          file_header,
	          io_handle,
	          data_stream,
	          file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->file_type = LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS7;

	result = libagdb_file_header_read_stream(
	          file_header,
	          io_handle,
	          data_stream,
	          file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: compressed Windows 8.0 & 8.1 with signature 0x03
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( header_data[ 0 ] ),
	 0x00000003UL );

	io_handle->file_type = LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS8_0;

	result = libagdb_file_header_read_stream(
	          file_header,
	          io_handle,
	          data_stream,
	          file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->file_type = LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS8_1;

	result = libagdb_file_header_read_stream(
	          file_header,
	          io_handle,
	          data_stream,
	          file_io_handle,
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
	result = libagdb_file_header_read_stream(
	          NULL,
	          io_handle,
	          data_stream,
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

	result = libagdb_file_header_read_stream(
	          file_header,
	          NULL,
	          data_stream,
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

	result = libagdb_file_header_read_stream(
	          file_header,
	          io_handle,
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

	/* Test uncompressed data size mismatch
	 */
	io_handle->uncompressed_data_size = 999;

	result = libagdb_file_header_read_stream(
	          file_header,
	          io_handle,
	          data_stream,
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

	io_handle->uncompressed_data_size = 80;

	/* Test unsupported signatures for each file type
	 */
	io_handle->file_type = LIBAGDB_FILE_TYPE_UNCOMPRESSED;
	byte_stream_copy_from_uint32_little_endian(
	 &( header_data[ 0 ] ),
	 0x00000003UL );

	result = libagdb_file_header_read_stream(
	          file_header,
	          io_handle,
	          data_stream,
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

	io_handle->file_type = LIBAGDB_FILE_TYPE_COMPRESSED_VISTA;

	result = libagdb_file_header_read_stream(
	          file_header,
	          io_handle,
	          data_stream,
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

	io_handle->file_type = LIBAGDB_FILE_TYPE_COMPRESSED_WINDOWS8_0;
	byte_stream_copy_from_uint32_little_endian(
	 &( header_data[ 0 ] ),
	 0x0000000eUL );

	result = libagdb_file_header_read_stream(
	          file_header,
	          io_handle,
	          data_stream,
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

	io_handle->file_type = 0;

	result = libagdb_file_header_read_stream(
	          file_header,
	          io_handle,
	          data_stream,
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

	/* Test header_size < sizeof( agdb_file_header_t )
	 */
	io_handle->file_type = LIBAGDB_FILE_TYPE_UNCOMPRESSED;
	byte_stream_copy_from_uint32_little_endian(
	 &( header_data[ 0 ] ),
	 0x0000000eUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( header_data[ 8 ] ),
	 4 );

	result = libagdb_file_header_read_stream(
	          file_header,
	          io_handle,
	          data_stream,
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

	/* Test database_header_read_stream failure (database header size < 60)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( header_data[ 8 ] ),
	 20 );

	result = libagdb_file_header_read_stream(
	          file_header,
	          io_handle,
	          data_stream,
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

	result = libfdata_stream_free(
	          &data_stream,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "data_stream",
	 data_stream );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_file_header_free(
	          &file_header,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file_header",
	 file_header );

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
	if( data_stream != NULL )
	{
		libfdata_stream_free(
		 &data_stream,
		 NULL );
	}
	if( file_header != NULL )
	{
		libagdb_file_header_free(
		 &file_header,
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
	 "libagdb_file_header_initialize",
	 agdb_test_file_header_initialize );

	AGDB_TEST_RUN(
	 "libagdb_file_header_free",
	 agdb_test_file_header_free );

	AGDB_TEST_RUN(
	 "libagdb_file_header_read_stream",
	 agdb_test_file_header_read_stream );

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
