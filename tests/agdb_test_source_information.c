/*
 * Library source_information type test program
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

#include "../libagdb/libagdb_io_handle.h"
#include "../libagdb/libagdb_source_information.h"

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

/* Tests the libagdb_source_information_initialize function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_source_information_initialize(
     void )
{
	libagdb_source_information_t *source_information = NULL;
	libcerror_error_t *error                         = NULL;
	int result                                       = 0;

#if defined( HAVE_AGDB_TEST_MEMORY )
	int number_of_malloc_fail_tests                  = 1;
	int number_of_memset_fail_tests                  = 1;
	int test_number                                  = 0;
#endif

	/* Test regular cases
	 */
	result = libagdb_source_information_initialize(
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "source_information",
	 source_information );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_internal_source_information_free(
	          (libagdb_internal_source_information_t **) &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "source_information",
	 source_information );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_source_information_initialize(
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

	source_information = (libagdb_source_information_t *) 0x12345678UL;

	result = libagdb_source_information_initialize(
	          &source_information,
	          &error );

	source_information = NULL;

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
		/* Test libagdb_source_information_initialize with malloc failing
		 */
		agdb_test_malloc_attempts_before_fail = test_number;

		result = libagdb_source_information_initialize(
		          &source_information,
		          &error );

		if( agdb_test_malloc_attempts_before_fail != -1 )
		{
			agdb_test_malloc_attempts_before_fail = -1;

			if( source_information != NULL )
			{
				libagdb_internal_source_information_free(
				 (libagdb_internal_source_information_t **) &source_information,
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
			 "source_information",
			 source_information );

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
		/* Test libagdb_source_information_initialize with memset failing
		 */
		agdb_test_memset_attempts_before_fail = test_number;

		result = libagdb_source_information_initialize(
		          &source_information,
		          &error );

		if( agdb_test_memset_attempts_before_fail != -1 )
		{
			agdb_test_memset_attempts_before_fail = -1;

			if( source_information != NULL )
			{
				libagdb_internal_source_information_free(
				 (libagdb_internal_source_information_t **) &source_information,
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
			 "source_information",
			 source_information );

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
	if( source_information != NULL )
	{
		libagdb_internal_source_information_free(
		 (libagdb_internal_source_information_t **) &source_information,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

/* Tests the libagdb_source_information_free function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_source_information_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libagdb_source_information_free(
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

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

/* Tests the libagdb_internal_source_information_free function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_internal_source_information_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libagdb_internal_source_information_free(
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

/* Tests the libagdb_source_information_read_data function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_source_information_read_data(
     void )
{
	uint8_t source_data[ 144 ];

	libagdb_io_handle_t *io_handle                   = NULL;
	libagdb_source_information_t *source_information = NULL;
	libcerror_error_t *error                         = NULL;
	uint32_t number_of_entries                       = 0;
	int result                                       = 0;

	/* Initialize test
	 */
	memory_set(
	 source_data,
	 0,
	 144 );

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

	result = libagdb_source_information_initialize(
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test signature 0x03: entry sizes 60, 80 (with number_of_entries), 88
	 */
	io_handle->file_header_signature         = 0x00000003UL;
	io_handle->source_information_entry_size = 60;

	result = libagdb_source_information_read_data(
	          (libagdb_internal_source_information_t *) source_information,
	          io_handle,
	          source_data,
	          60,
	          &number_of_entries,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->source_information_entry_size = 80;
	byte_stream_copy_from_uint32_little_endian(
	 &( source_data[ 56 ] ),
	 2 );

	result = libagdb_source_information_read_data(
	          (libagdb_internal_source_information_t *) source_information,
	          io_handle,
	          source_data,
	          80,
	          &number_of_entries,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_entries",
	 number_of_entries,
	 (uint32_t) 2 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->source_information_entry_size = 88;

	result = libagdb_source_information_read_data(
	          (libagdb_internal_source_information_t *) source_information,
	          io_handle,
	          source_data,
	          88,
	          &number_of_entries,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test signature 0x0e: entry sizes 60, 88, 100 (null-terminated name), 144 (16-char full name)
	 */
	memory_set(
	 source_data,
	 0,
	 144 );

	io_handle->file_header_signature         = 0x0000000eUL;
	io_handle->source_information_entry_size = 60;
	byte_stream_copy_from_uint32_little_endian(
	 &( source_data[ 8 ] ),
	 1 );

	result = libagdb_source_information_read_data(
	          (libagdb_internal_source_information_t *) source_information,
	          io_handle,
	          source_data,
	          60,
	          &number_of_entries,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_entries",
	 number_of_entries,
	 (uint32_t) 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->source_information_entry_size = 88;
	byte_stream_copy_from_uint32_little_endian(
	 &( source_data[ 16 ] ),
	 3 );

	result = libagdb_source_information_read_data(
	          (libagdb_internal_source_information_t *) source_information,
	          io_handle,
	          source_data,
	          88,
	          &number_of_entries,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_entries",
	 number_of_entries,
	 (uint32_t) 3 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->source_information_entry_size = 100;
	memory_copy(
	 &( source_data[ 44 ] ),
	 "TEST.EXE",
	 9 );

	result = libagdb_source_information_read_data(
	          (libagdb_internal_source_information_t *) source_information,
	          io_handle,
	          source_data,
	          100,
	          &number_of_entries,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->source_information_entry_size = 144;
	memory_copy(
	 &( source_data[ 72 ] ),
	 "0123456789ABCDEF",
	 16 );

	result = libagdb_source_information_read_data(
	          (libagdb_internal_source_information_t *) source_information,
	          io_handle,
	          source_data,
	          144,
	          &number_of_entries,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test signature 0x0f: entry sizes 100, 144
	 */
	io_handle->file_header_signature         = 0x0000000fUL;
	io_handle->source_information_entry_size = 100;
	memory_copy(
	 &( source_data[ 24 ] ),
	 "APP.EXE",
	 8 );

	result = libagdb_source_information_read_data(
	          (libagdb_internal_source_information_t *) source_information,
	          io_handle,
	          source_data,
	          100,
	          &number_of_entries,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->source_information_entry_size = 144;
	memory_copy(
	 &( source_data[ 40 ] ),
	 "APP64.EXE",
	 10 );

	result = libagdb_source_information_read_data(
	          (libagdb_internal_source_information_t *) source_information,
	          io_handle,
	          source_data,
	          144,
	          &number_of_entries,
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
	result = libagdb_source_information_read_data(
	          NULL,
	          io_handle,
	          source_data,
	          144,
	          &number_of_entries,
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

	result = libagdb_source_information_read_data(
	          (libagdb_internal_source_information_t *) source_information,
	          NULL,
	          source_data,
	          144,
	          &number_of_entries,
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

	result = libagdb_source_information_read_data(
	          (libagdb_internal_source_information_t *) source_information,
	          io_handle,
	          NULL,
	          144,
	          &number_of_entries,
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

	result = libagdb_source_information_read_data(
	          (libagdb_internal_source_information_t *) source_information,
	          io_handle,
	          source_data,
	          10,
	          &number_of_entries,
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

	result = libagdb_source_information_read_data(
	          (libagdb_internal_source_information_t *) source_information,
	          io_handle,
	          source_data,
	          (size_t) SSIZE_MAX + 1,
	          &number_of_entries,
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

	result = libagdb_source_information_read_data(
	          (libagdb_internal_source_information_t *) source_information,
	          io_handle,
	          source_data,
	          144,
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

	/* Unsupported signature and entry size
	 */
	io_handle->file_header_signature         = 0x00000005UL;
	io_handle->source_information_entry_size = 100;

	result = libagdb_source_information_read_data(
	          (libagdb_internal_source_information_t *) source_information,
	          io_handle,
	          source_data,
	          100,
	          &number_of_entries,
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

	io_handle->file_header_signature         = 0x00000003UL;
	io_handle->source_information_entry_size = 99;

	result = libagdb_source_information_read_data(
	          (libagdb_internal_source_information_t *) source_information,
	          io_handle,
	          source_data,
	          100,
	          &number_of_entries,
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
	result = libagdb_internal_source_information_free(
	          (libagdb_internal_source_information_t **) &source_information,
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
	if( source_information != NULL )
	{
		libagdb_internal_source_information_free(
		 (libagdb_internal_source_information_t **) &source_information,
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

/* Tests the libagdb_source_information_read function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_source_information_read(
     void )
{
	uint8_t stream_data[ 148 ];

	libagdb_io_handle_t *io_handle                   = NULL;
	libagdb_source_information_t *source_information = NULL;
	libbfio_handle_t *file_io_handle                 = NULL;
	libcerror_error_t *error                         = NULL;
	libfdata_stream_t *data_stream                   = NULL;
	ssize_t read_count                               = 0;
	int result                                       = 0;
	int segment_index                                = 0;

	/* Initialize test
	 */
	memory_set(
	 stream_data,
	 0,
	 148 );

	/* 2 sub-entries at offset 8 for sig 0x0e 32-bit (entry size 100) + filename at offset 44
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( stream_data[ 8 ] ),
	 2 );
	memory_copy(
	 &( stream_data[ 44 ] ),
	 "CMD.EXE",
	 8 );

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

	io_handle->file_header_signature                 = 0x0000000eUL;
	io_handle->source_information_entry_size         = 100;
	io_handle->file_information_sub_entry_type2_size = 24;

	result = libagdb_source_information_initialize(
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_stream_append_segment(
	          data_stream,
	          &segment_index,
	          0,
	          0,
	          148,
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
	          stream_data,
	          148,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: 2 sub-entries of size 24 (total 148 bytes)
	 */
	read_count = libagdb_source_information_read(
	              (libagdb_internal_source_information_t *) source_information,
	              io_handle,
	              data_stream,
	              file_io_handle,
	              0,
	              0,
	              &error );

	AGDB_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 148 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: 2 sub-entries of size 16 (total 132 bytes)
	 */
	io_handle->file_information_sub_entry_type2_size = 16;

	read_count = libagdb_source_information_read(
	              (libagdb_internal_source_information_t *) source_information,
	              io_handle,
	              data_stream,
	              file_io_handle,
	              0,
	              0,
	              &error );

	AGDB_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 132 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: 0 sub-entries (total 100 bytes)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( stream_data[ 8 ] ),
	 0 );

	read_count = libagdb_source_information_read(
	              (libagdb_internal_source_information_t *) source_information,
	              io_handle,
	              data_stream,
	              file_io_handle,
	              0,
	              0,
	              &error );

	AGDB_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 100 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libagdb_source_information_read(
	              NULL,
	              io_handle,
	              data_stream,
	              file_io_handle,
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

	read_count = libagdb_source_information_read(
	              (libagdb_internal_source_information_t *) source_information,
	              NULL,
	              data_stream,
	              file_io_handle,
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

	io_handle->source_information_entry_size = 0;

	read_count = libagdb_source_information_read(
	              (libagdb_internal_source_information_t *) source_information,
	              io_handle,
	              data_stream,
	              file_io_handle,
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

	io_handle->source_information_entry_size = (uint32_t) MEMORY_MAXIMUM_ALLOCATION_SIZE + 1;

	read_count = libagdb_source_information_read(
	              (libagdb_internal_source_information_t *) source_information,
	              io_handle,
	              data_stream,
	              file_io_handle,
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

	/* Read failure (NULL stream)
	 */
	io_handle->source_information_entry_size = 100;

	read_count = libagdb_source_information_read(
	              (libagdb_internal_source_information_t *) source_information,
	              io_handle,
	              NULL,
	              file_io_handle,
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

	/* read_data failure (unsupported entry size 99)
	 */
	io_handle->source_information_entry_size = 99;

	read_count = libagdb_source_information_read(
	              (libagdb_internal_source_information_t *) source_information,
	              io_handle,
	              data_stream,
	              file_io_handle,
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

	/* Unsupported sub_entry_type2_size
	 */
	io_handle->source_information_entry_size         = 100;
	io_handle->file_information_sub_entry_type2_size = 8;
	byte_stream_copy_from_uint32_little_endian(
	 &( stream_data[ 8 ] ),
	 1 );

	read_count = libagdb_source_information_read(
	              (libagdb_internal_source_information_t *) source_information,
	              io_handle,
	              data_stream,
	              file_io_handle,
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

	/* Truncated sub-entries (ask for 10 sub-entries of 24 bytes > 48 remaining bytes)
	 */
	io_handle->file_information_sub_entry_type2_size = 24;
	byte_stream_copy_from_uint32_little_endian(
	 &( stream_data[ 8 ] ),
	 10 );

	read_count = libagdb_source_information_read(
	              (libagdb_internal_source_information_t *) source_information,
	              io_handle,
	              data_stream,
	              file_io_handle,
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

	result = libfdata_stream_free(
	          &data_stream,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_internal_source_information_free(
	          (libagdb_internal_source_information_t **) &source_information,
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
	if( data_stream != NULL )
	{
		libfdata_stream_free(
		 &data_stream,
		 NULL );
	}
	if( source_information != NULL )
	{
		libagdb_internal_source_information_free(
		 (libagdb_internal_source_information_t **) &source_information,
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

/* Tests the libagdb_source_information_get_utf8_executable_filename_size function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_source_information_get_utf8_executable_filename_size(
     void )
{
	libagdb_source_information_t *source_information = NULL;
	libcerror_error_t *error                         = NULL;
	size_t utf8_executable_filename_size             = 0;
	int result                                       = 0;
	int utf8_executable_filename_size_is_set         = 0;

	/* Initialize test
	 */
	result = libagdb_source_information_initialize(
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "source_information",
	 source_information );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_copy(
	 ( (libagdb_internal_source_information_t *) source_information )->executable_filename,
	 "TEST.EXE",
	 9 );
	( (libagdb_internal_source_information_t *) source_information )->executable_filename_size = 9;

	/* Test regular cases
	 */
	result = libagdb_source_information_get_utf8_executable_filename_size(
	          source_information,
	          &utf8_executable_filename_size,
	          &error );

	AGDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_executable_filename_size_is_set = result;

	/* Test error cases
	 */
	result = libagdb_source_information_get_utf8_executable_filename_size(
	          NULL,
	          &utf8_executable_filename_size,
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

	if( utf8_executable_filename_size_is_set != 0 )
	{
		result = libagdb_source_information_get_utf8_executable_filename_size(
		          source_information,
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
	}
	/* Clean up
	 */
	result = libagdb_internal_source_information_free(
	          (libagdb_internal_source_information_t **) &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "source_information",
	 source_information );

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
	if( source_information != NULL )
	{
		libagdb_internal_source_information_free(
		 (libagdb_internal_source_information_t **) &source_information,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_source_information_get_utf8_executable_filename function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_source_information_get_utf8_executable_filename(
     void )
{
	uint8_t utf8_executable_filename[ 512 ];

	libagdb_source_information_t *source_information = NULL;
	libcerror_error_t *error                         = NULL;
	int result                                       = 0;
	int utf8_executable_filename_is_set              = 0;

	/* Initialize test
	 */
	result = libagdb_source_information_initialize(
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "source_information",
	 source_information );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_copy(
	 ( (libagdb_internal_source_information_t *) source_information )->executable_filename,
	 "TEST.EXE",
	 9 );
	( (libagdb_internal_source_information_t *) source_information )->executable_filename_size = 9;

	/* Test regular cases
	 */
	result = libagdb_source_information_get_utf8_executable_filename(
	          source_information,
	          utf8_executable_filename,
	          512,
	          &error );

	AGDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_executable_filename_is_set = result;

	/* Test error cases
	 */
	result = libagdb_source_information_get_utf8_executable_filename(
	          NULL,
	          utf8_executable_filename,
	          512,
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

	if( utf8_executable_filename_is_set != 0 )
	{
		result = libagdb_source_information_get_utf8_executable_filename(
		          source_information,
		          NULL,
		          512,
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

		result = libagdb_source_information_get_utf8_executable_filename(
		          source_information,
		          utf8_executable_filename,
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

		result = libagdb_source_information_get_utf8_executable_filename(
		          source_information,
		          utf8_executable_filename,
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
	}
	/* Clean up
	 */
	result = libagdb_internal_source_information_free(
	          (libagdb_internal_source_information_t **) &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "source_information",
	 source_information );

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
	if( source_information != NULL )
	{
		libagdb_internal_source_information_free(
		 (libagdb_internal_source_information_t **) &source_information,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_source_information_get_utf16_executable_filename_size function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_source_information_get_utf16_executable_filename_size(
     void )
{
	libagdb_source_information_t *source_information = NULL;
	libcerror_error_t *error                         = NULL;
	size_t utf16_executable_filename_size            = 0;
	int result                                       = 0;
	int utf16_executable_filename_size_is_set        = 0;

	/* Initialize test
	 */
	result = libagdb_source_information_initialize(
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "source_information",
	 source_information );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_copy(
	 ( (libagdb_internal_source_information_t *) source_information )->executable_filename,
	 "TEST.EXE",
	 9 );
	( (libagdb_internal_source_information_t *) source_information )->executable_filename_size = 9;

	/* Test regular cases
	 */
	result = libagdb_source_information_get_utf16_executable_filename_size(
	          source_information,
	          &utf16_executable_filename_size,
	          &error );

	AGDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_executable_filename_size_is_set = result;

	/* Test error cases
	 */
	result = libagdb_source_information_get_utf16_executable_filename_size(
	          NULL,
	          &utf16_executable_filename_size,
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

	if( utf16_executable_filename_size_is_set != 0 )
	{
		result = libagdb_source_information_get_utf16_executable_filename_size(
		          source_information,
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
	}
	/* Clean up
	 */
	result = libagdb_internal_source_information_free(
	          (libagdb_internal_source_information_t **) &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "source_information",
	 source_information );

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
	if( source_information != NULL )
	{
		libagdb_internal_source_information_free(
		 (libagdb_internal_source_information_t **) &source_information,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_source_information_get_utf16_executable_filename function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_source_information_get_utf16_executable_filename(
     void )
{
	uint16_t utf16_executable_filename[ 512 ];

	libagdb_source_information_t *source_information = NULL;
	libcerror_error_t *error                         = NULL;
	int result                                       = 0;
	int utf16_executable_filename_is_set             = 0;

	/* Initialize test
	 */
	result = libagdb_source_information_initialize(
	          &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "source_information",
	 source_information );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_copy(
	 ( (libagdb_internal_source_information_t *) source_information )->executable_filename,
	 "TEST.EXE",
	 9 );
	( (libagdb_internal_source_information_t *) source_information )->executable_filename_size = 9;

	/* Test regular cases
	 */
	result = libagdb_source_information_get_utf16_executable_filename(
	          source_information,
	          utf16_executable_filename,
	          512,
	          &error );

	AGDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_executable_filename_is_set = result;

	/* Test error cases
	 */
	result = libagdb_source_information_get_utf16_executable_filename(
	          NULL,
	          utf16_executable_filename,
	          512,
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

	if( utf16_executable_filename_is_set != 0 )
	{
		result = libagdb_source_information_get_utf16_executable_filename(
		          source_information,
		          NULL,
		          512,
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

		result = libagdb_source_information_get_utf16_executable_filename(
		          source_information,
		          utf16_executable_filename,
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

		result = libagdb_source_information_get_utf16_executable_filename(
		          source_information,
		          utf16_executable_filename,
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
	}
	/* Clean up
	 */
	result = libagdb_internal_source_information_free(
	          (libagdb_internal_source_information_t **) &source_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "source_information",
	 source_information );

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
	if( source_information != NULL )
	{
		libagdb_internal_source_information_free(
		 (libagdb_internal_source_information_t **) &source_information,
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
	 "libagdb_source_information_initialize",
	 agdb_test_source_information_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

	AGDB_TEST_RUN(
	 "libagdb_source_information_free",
	 agdb_test_source_information_free );

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

	AGDB_TEST_RUN(
	 "libagdb_internal_source_information_free",
	 agdb_test_internal_source_information_free );

	AGDB_TEST_RUN(
	 "libagdb_source_information_read_data",
	 agdb_test_source_information_read_data );

	AGDB_TEST_RUN(
	 "libagdb_source_information_read",
	 agdb_test_source_information_read );

	AGDB_TEST_RUN(
	 "libagdb_source_information_get_utf8_executable_filename_size",
	 agdb_test_source_information_get_utf8_executable_filename_size );

	AGDB_TEST_RUN(
	 "libagdb_source_information_get_utf8_executable_filename",
	 agdb_test_source_information_get_utf8_executable_filename );

	AGDB_TEST_RUN(
	 "libagdb_source_information_get_utf16_executable_filename_size",
	 agdb_test_source_information_get_utf16_executable_filename_size );

	AGDB_TEST_RUN(
	 "libagdb_source_information_get_utf16_executable_filename",
	 agdb_test_source_information_get_utf16_executable_filename );

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

