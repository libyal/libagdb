/*
 * Library volume_information type test program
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

#include "../libagdb/libagdb_io_handle.h"
#include "../libagdb/libagdb_volume_information.h"

uint8_t agdb_test_volume_information_data1[ 380 ] = {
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

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

/* Reads data from the current offset into a buffer
 * Callback for the compressed block descriptor data stream
 * Returns the number of bytes read or -1 on error
 */
ssize_t agdb_test_volume_information_read_segment_data(
         intptr_t *data_handle AGDB_TEST_ATTRIBUTE_UNUSED,
         libbfio_handle_t *file_io_handle,
         int segment_index AGDB_TEST_ATTRIBUTE_UNUSED,
         int segment_file_index AGDB_TEST_ATTRIBUTE_UNUSED,
         uint8_t *segment_data,
         size_t segment_data_size,
         uint32_t segment_flags AGDB_TEST_ATTRIBUTE_UNUSED,
         uint8_t read_flags AGDB_TEST_ATTRIBUTE_UNUSED,
         libcerror_error_t **error )
{
	static char *function = "agdb_test_volume_information_read_segment_data";
	ssize_t read_count    = 0;

	AGDB_TEST_UNREFERENCED_PARAMETER( data_handle )
	AGDB_TEST_UNREFERENCED_PARAMETER( segment_index )
	AGDB_TEST_UNREFERENCED_PARAMETER( segment_file_index )
	AGDB_TEST_UNREFERENCED_PARAMETER( segment_flags )
	AGDB_TEST_UNREFERENCED_PARAMETER( read_flags )

	read_count = libbfio_handle_read_buffer(
	              file_io_handle,
	              segment_data,
	              segment_data_size,
	              error );

	if( read_count != (ssize_t) segment_data_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_READ_FAILED,
		 "%s: unable to read segment data.",
		 function );

		return( -1 );
	}
	return( read_count );
}

/* Seeks a certain offset of the data
 * Callback for the cluster block stream
 * Returns the offset if seek is successful or -1 on error
 */
off64_t agdb_test_volume_information_seek_segment_offset(
         intptr_t *data_handle AGDB_TEST_ATTRIBUTE_UNUSED,
         libbfio_handle_t *file_io_handle,
         int segment_index AGDB_TEST_ATTRIBUTE_UNUSED,
         int segment_file_index AGDB_TEST_ATTRIBUTE_UNUSED,
         off64_t segment_offset,
         libcerror_error_t **error )
{
	static char *function = "agdb_test_volume_information_seek_segment_offset";

	AGDB_TEST_UNREFERENCED_PARAMETER( data_handle )
	AGDB_TEST_UNREFERENCED_PARAMETER( segment_index )
	AGDB_TEST_UNREFERENCED_PARAMETER( segment_file_index )

	if( libbfio_handle_seek_offset(
	     file_io_handle,
	     segment_offset,
	     SEEK_SET,
	     error ) == -1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_SEEK_FAILED,
		 "%s: unable to seek segment offset: %" PRIi64 " (0x%08" PRIx64 ").",
		 function,
		 segment_offset,
		 segment_offset );

		return( -1 );
	}
	return( segment_offset );
}

/* Tests the libagdb_volume_information_initialize function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_volume_information_initialize(
     void )
{
	libagdb_volume_information_t *volume_information = NULL;
	libcerror_error_t *error                         = NULL;
	int result                                       = 0;

#if defined( HAVE_AGDB_TEST_MEMORY )
	int number_of_malloc_fail_tests                  = 1;
	int number_of_memset_fail_tests                  = 1;
	int test_number                                  = 0;
#endif

	/* Test regular cases
	 */
	result = libagdb_volume_information_initialize(
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "volume_information",
	 volume_information );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_internal_volume_information_free(
	          (libagdb_internal_volume_information_t **) &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "volume_information",
	 volume_information );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libagdb_volume_information_initialize(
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

	volume_information = (libagdb_volume_information_t *) 0x12345678UL;

	result = libagdb_volume_information_initialize(
	          &volume_information,
	          &error );

	volume_information = NULL;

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
		/* Test libagdb_volume_information_initialize with malloc failing
		 */
		agdb_test_malloc_attempts_before_fail = test_number;

		result = libagdb_volume_information_initialize(
		          &volume_information,
		          &error );

		if( agdb_test_malloc_attempts_before_fail != -1 )
		{
			agdb_test_malloc_attempts_before_fail = -1;

			if( volume_information != NULL )
			{
				libagdb_internal_volume_information_free(
				 (libagdb_internal_volume_information_t **) &volume_information,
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
			 "volume_information",
			 volume_information );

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
		/* Test libagdb_volume_information_initialize with memset failing
		 */
		agdb_test_memset_attempts_before_fail = test_number;

		result = libagdb_volume_information_initialize(
		          &volume_information,
		          &error );

		if( agdb_test_memset_attempts_before_fail != -1 )
		{
			agdb_test_memset_attempts_before_fail = -1;

			if( volume_information != NULL )
			{
				libagdb_internal_volume_information_free(
				 (libagdb_internal_volume_information_t **) &volume_information,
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
			 "volume_information",
			 volume_information );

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
	if( volume_information != NULL )
	{
		libagdb_internal_volume_information_free(
		 (libagdb_internal_volume_information_t **) &volume_information,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

/* Tests the libagdb_volume_information_free function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_volume_information_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libagdb_volume_information_free(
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

/* Tests the libagdb_internal_volume_information_free function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_internal_volume_information_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libagdb_internal_volume_information_free(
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

/* Tests the libagdb_internal_volume_information_read_data function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_internal_volume_information_read_data(
     void )
{
	libagdb_io_handle_t *io_handle                   = NULL;
	libagdb_volume_information_t *volume_information = NULL;
	libcerror_error_t *error                         = NULL;
	int result                                       = 0;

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

	io_handle->file_header_signature                 = 0x0000000eUL;
	io_handle->volume_information_entry_size         = 56;
	io_handle->file_information_entry_size           = 52;
	io_handle->file_information_sub_entry_type1_size = 16;
	io_handle->file_information_sub_entry_type2_size = 20;

	result = libagdb_volume_information_initialize(
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "volume_information",
	 volume_information );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libagdb_internal_volume_information_read_data(
	          (libagdb_internal_volume_information_t *) volume_information,
	          io_handle,
	          agdb_test_volume_information_data1,
	          56,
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
	result = libagdb_internal_volume_information_read_data(
	          NULL,
	          io_handle,
	          agdb_test_volume_information_data1,
	          56,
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

	result = libagdb_internal_volume_information_read_data(
	          (libagdb_internal_volume_information_t *) volume_information,
	          NULL,
	          agdb_test_volume_information_data1,
	          56,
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

	result = libagdb_internal_volume_information_read_data(
	          (libagdb_internal_volume_information_t *) volume_information,
	          io_handle,
	          NULL,
	          56,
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

	result = libagdb_internal_volume_information_read_data(
	          (libagdb_internal_volume_information_t *) volume_information,
	          io_handle,
	          agdb_test_volume_information_data1,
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

	result = libagdb_internal_volume_information_read_data(
	          (libagdb_internal_volume_information_t *) volume_information,
	          io_handle,
	          agdb_test_volume_information_data1,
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

	/* Test additional signatures and entry sizes (0x03: 72/96, 0x0e/0x0f: 56/72, unsupported)
	 */
	{
		uint8_t extra_data[ 96 ];

		memory_set(
		 extra_data,
		 0,
		 96 );

		io_handle->file_header_signature         = 0x00000003UL;
		io_handle->volume_information_entry_size = 72;

		result = libagdb_internal_volume_information_read_data(
		          (libagdb_internal_volume_information_t *) volume_information,
		          io_handle,
		          extra_data,
		          72,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		io_handle->volume_information_entry_size = 96;

		result = libagdb_internal_volume_information_read_data(
		          (libagdb_internal_volume_information_t *) volume_information,
		          io_handle,
		          extra_data,
		          96,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		io_handle->file_header_signature         = 0x0000000fUL;
		io_handle->volume_information_entry_size = 72;

		result = libagdb_internal_volume_information_read_data(
		          (libagdb_internal_volume_information_t *) volume_information,
		          io_handle,
		          extra_data,
		          72,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		io_handle->file_header_signature = 0x00000005UL;

		result = libagdb_internal_volume_information_read_data(
		          (libagdb_internal_volume_information_t *) volume_information,
		          io_handle,
		          extra_data,
		          72,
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
	result = libagdb_internal_volume_information_free(
	          (libagdb_internal_volume_information_t **) &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "volume_information",
	 volume_information );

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
	if( volume_information != NULL )
	{
		libagdb_internal_volume_information_free(
		 (libagdb_internal_volume_information_t **) &volume_information,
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

/* Tests the libagdb_internal_volume_information_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_internal_volume_information_read_file_io_handle(
     void )
{
	libagdb_io_handle_t *io_handle                   = NULL;
	libagdb_volume_information_t *volume_information = NULL;
	libbfio_handle_t *file_io_handle                 = NULL;
	libcerror_error_t *error                         = NULL;
	libfdata_stream_t *data_stream                   = NULL;
	ssize64_t read_count                             = 0;
	int element_index                                = 0;
	int result                                       = 0;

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

	io_handle->file_header_signature                 = 0x0000000eUL;
	io_handle->volume_information_entry_size         = 56;
	io_handle->file_information_entry_size           = 52;
	io_handle->file_information_sub_entry_type1_size = 16;
	io_handle->file_information_sub_entry_type2_size = 20;

	result = libfdata_stream_initialize(
	          &data_stream,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          (ssize_t (*)(intptr_t *, intptr_t *, int, int, uint8_t *, size_t, uint32_t, uint8_t, libcerror_error_t **)) &agdb_test_volume_information_read_segment_data,
	          NULL,
	          (off64_t (*)(intptr_t *, intptr_t *, int, int, off64_t, libcerror_error_t **)) &agdb_test_volume_information_seek_segment_offset,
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
	          &element_index,
	          0,
	          0,
	          380,
	          0,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_volume_information_initialize(
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "volume_information",
	 volume_information );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize file IO handle
	 */
	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          agdb_test_volume_information_data1,
	          380,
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
	read_count = libagdb_internal_volume_information_read_file_io_handle(
	              (libagdb_internal_volume_information_t *) volume_information,
	              io_handle,
	              data_stream,
	              file_io_handle,
	              0,
	              1,
	              &error );

	AGDB_TEST_ASSERT_EQUAL_INT64(
	 "read_count",
	 read_count,
	 (int64_t) 380 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libagdb_internal_volume_information_read_file_io_handle(
	              NULL,
	              io_handle,
	              data_stream,
	              file_io_handle,
	              0,
	              1,
	              &error );

	AGDB_TEST_ASSERT_EQUAL_INT64(
	 "read_count",
	 read_count,
	 (int64_t) -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libagdb_internal_volume_information_read_file_io_handle(
	              (libagdb_internal_volume_information_t *) volume_information,
	              NULL,
	              data_stream,
	              file_io_handle,
	              0,
	              1,
	              &error );

	AGDB_TEST_ASSERT_EQUAL_INT64(
	 "read_count",
	 read_count,
	 (int64_t) -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libagdb_internal_volume_information_read_file_io_handle(
	              (libagdb_internal_volume_information_t *) volume_information,
	              io_handle,
	              NULL,
	              file_io_handle,
	              0,
	              1,
	              &error );

	AGDB_TEST_ASSERT_EQUAL_INT64(
	 "read_count",
	 read_count,
	 (int64_t) -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libagdb_internal_volume_information_read_file_io_handle(
	              (libagdb_internal_volume_information_t *) volume_information,
	              io_handle,
	              data_stream,
	              NULL,
	              0,
	              1,
	              &error );

	AGDB_TEST_ASSERT_EQUAL_INT64(
	 "read_count",
	 read_count,
	 (int64_t) -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libagdb_internal_volume_information_read_file_io_handle(
	              (libagdb_internal_volume_information_t *) volume_information,
	              io_handle,
	              data_stream,
	              file_io_handle,
	              -1,
	              1,
	              &error );

	AGDB_TEST_ASSERT_EQUAL_INT64(
	 "read_count",
	 read_count,
	 (int64_t) -1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up file IO handle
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

	/* Test data too small
	 */
	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          agdb_test_volume_information_data1,
	          8,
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

	read_count = libagdb_internal_volume_information_read_file_io_handle(
	              (libagdb_internal_volume_information_t *) volume_information,
	              io_handle,
	              data_stream,
	              file_io_handle,
	              0,
	              1,
	              &error );

	AGDB_TEST_ASSERT_EQUAL_INT64(
	 "read_count",
	 read_count,
	 (int64_t) -1 );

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
	result = libagdb_internal_volume_information_free(
	          (libagdb_internal_volume_information_t **) &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "volume_information",
	 volume_information );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test additional read_file_io_handle cases: 64-bit alignment padding, entry size errors, device path already set, truncated reads
	 */
	{
		uint8_t extra_vol_data[ 128 ];

		memory_set(
		 extra_vol_data,
		 0,
		 128 );

		/* 64-bit 72-byte volume header with 1-char device path (4 bytes -> 4 bytes alignment padding to 8) and 0 files
		 */
		extra_vol_data[ 56 ] = 1;
		extra_vol_data[ 72 ] = 'A';

		result = libagdb_volume_information_initialize(
		          &volume_information,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = agdb_test_open_file_io_handle(
		          &file_io_handle,
		          extra_vol_data,
		          128,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		io_handle->file_header_signature         = 0x0000000eUL;
		io_handle->volume_information_entry_size = 72;

		read_count = libagdb_internal_volume_information_read_file_io_handle(
		              (libagdb_internal_volume_information_t *) volume_information,
		              io_handle,
		              data_stream,
		              file_io_handle,
		              0,
		              0,
		              &error );

		AGDB_TEST_ASSERT_EQUAL_INT64(
		 "read_count",
		 read_count,
		 (int64_t) 80 );

		AGDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test device_path already set error
		 */
		read_count = libagdb_internal_volume_information_read_file_io_handle(
		              (libagdb_internal_volume_information_t *) volume_information,
		              io_handle,
		              data_stream,
		              file_io_handle,
		              0,
		              0,
		              &error );

		AGDB_TEST_ASSERT_EQUAL_INT64(
		 "read_count",
		 read_count,
		 (int64_t) -1 );

		libcerror_error_free(
		 &error );

		result = libagdb_internal_volume_information_free(
		          (libagdb_internal_volume_information_t **) &volume_information,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Test entry_size 96 (sig 0x03) with 0 device path and 0 files
		 */
		{
			uint8_t vol96_data[ 96 ];

			memory_set(
			 vol96_data,
			 0,
			 96 );

			result = libagdb_volume_information_initialize(
			          &volume_information,
			          &error );

			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = agdb_test_close_file_io_handle(
			          &file_io_handle,
			          &error );

			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			result = agdb_test_open_file_io_handle(
			          &file_io_handle,
			          vol96_data,
			          96,
			          &error );

			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			io_handle->file_header_signature         = 0x00000003UL;
			io_handle->volume_information_entry_size = 96;

			read_count = libagdb_internal_volume_information_read_file_io_handle(
			              (libagdb_internal_volume_information_t *) volume_information,
			              io_handle,
			              data_stream,
			              file_io_handle,
			              0,
			              0,
			              &error );

			AGDB_TEST_ASSERT_EQUAL_INT64(
			 "read_count",
			 read_count,
			 (int64_t) 96 );

			AGDB_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libagdb_internal_volume_information_free(
			          (libagdb_internal_volume_information_t **) &volume_information,
			          &error );

			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = agdb_test_close_file_io_handle(
			          &file_io_handle,
			          &error );

			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			result = agdb_test_open_file_io_handle(
			          &file_io_handle,
			          extra_vol_data,
			          128,
			          &error );

			AGDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			io_handle->file_header_signature = 0x0000000eUL;
		}
		/* Test io_handle == NULL, entry_size == 0, > max, unsupported on fresh volume_information
		 */
		result = libagdb_volume_information_initialize(
		          &volume_information,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		read_count = libagdb_internal_volume_information_read_file_io_handle(
		              (libagdb_internal_volume_information_t *) volume_information,
		              NULL,
		              data_stream,
		              file_io_handle,
		              0,
		              0,
		              &error );

		AGDB_TEST_ASSERT_EQUAL_INT64(
		 "read_count",
		 read_count,
		 (int64_t) -1 );

		libcerror_error_free(
		 &error );

		io_handle->volume_information_entry_size = 0;

		read_count = libagdb_internal_volume_information_read_file_io_handle(
		              (libagdb_internal_volume_information_t *) volume_information,
		              io_handle,
		              data_stream,
		              file_io_handle,
		              0,
		              0,
		              &error );

		AGDB_TEST_ASSERT_EQUAL_INT64(
		 "read_count",
		 read_count,
		 (int64_t) -1 );

		libcerror_error_free(
		 &error );

		io_handle->volume_information_entry_size = (uint32_t) MEMORY_MAXIMUM_ALLOCATION_SIZE + 1;

		read_count = libagdb_internal_volume_information_read_file_io_handle(
		              (libagdb_internal_volume_information_t *) volume_information,
		              io_handle,
		              data_stream,
		              file_io_handle,
		              0,
		              0,
		              &error );

		AGDB_TEST_ASSERT_EQUAL_INT64(
		 "read_count",
		 read_count,
		 (int64_t) -1 );

		libcerror_error_free(
		 &error );

		io_handle->volume_information_entry_size = 60;

		read_count = libagdb_internal_volume_information_read_file_io_handle(
		              (libagdb_internal_volume_information_t *) volume_information,
		              io_handle,
		              data_stream,
		              file_io_handle,
		              0,
		              0,
		              &error );

		AGDB_TEST_ASSERT_EQUAL_INT64(
		 "read_count",
		 read_count,
		 (int64_t) -1 );

		libcerror_error_free(
		 &error );

		result = agdb_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		/* Test truncated device path, truncated alignment padding, truncated file info
		 */
		io_handle->volume_information_entry_size = 72;

		{
			size_t trunc_sizes[ 3 ] = { 74, 76, 80 };
			int idx                 = 0;

			for( idx = 0;
			     idx < 3;
			     idx++ )
			{
				if( idx == 2 )
				{
					extra_vol_data[ 16 ] = 1;
				}
				result = agdb_test_open_file_io_handle(
				          &file_io_handle,
				          extra_vol_data,
				          trunc_sizes[ idx ],
				          &error );

				AGDB_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				read_count = libagdb_internal_volume_information_read_file_io_handle(
				              (libagdb_internal_volume_information_t *) volume_information,
				              io_handle,
				              data_stream,
				              file_io_handle,
				              0,
				              0,
				              &error );

				AGDB_TEST_ASSERT_EQUAL_INT64(
				 "read_count",
				 read_count,
				 (int64_t) -1 );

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
		result = libagdb_internal_volume_information_free(
		          (libagdb_internal_volume_information_t **) &volume_information,
		          &error );

		AGDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}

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
	if( volume_information != NULL )
	{
		libagdb_internal_volume_information_free(
		 (libagdb_internal_volume_information_t **) &volume_information,
		 NULL );
	}
	if( data_stream != NULL )
	{
		libfdata_stream_free(
		 &data_stream,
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

/* Tests the libagdb_internal_volume_information_read_device_path_data function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_internal_volume_information_read_device_path_data(
     void )
{
	uint8_t path_data[ 8 ] = { 'A', 0x00, 'B', 0x00, 0x00, 0x00, 0x00, 0x00 };

	libagdb_volume_information_t *volume_information = NULL;
	libcerror_error_t *error                         = NULL;
	int result                                       = 0;

	/* Initialize test
	 */
	result = libagdb_volume_information_initialize(
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case: device_path_size == 0
	 */
	result = libagdb_internal_volume_information_read_device_path_data(
	          (libagdb_internal_volume_information_t *) volume_information,
	          path_data,
	          8,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: device_path_size == 6
	 */
	( (libagdb_internal_volume_information_t *) volume_information )->device_path_size = 6;

	result = libagdb_internal_volume_information_read_device_path_data(
	          (libagdb_internal_volume_information_t *) volume_information,
	          path_data,
	          8,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: device_path already set
	 */
	result = libagdb_internal_volume_information_read_device_path_data(
	          (libagdb_internal_volume_information_t *) volume_information,
	          path_data,
	          8,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libagdb_internal_volume_information_free(
	          (libagdb_internal_volume_information_t **) &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_volume_information_initialize(
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases: NULL, data_size bounds, device_path_size > max
	 */
	result = libagdb_internal_volume_information_read_device_path_data(
	          NULL,
	          path_data,
	          8,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libagdb_internal_volume_information_read_device_path_data(
	          (libagdb_internal_volume_information_t *) volume_information,
	          NULL,
	          8,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	( (libagdb_internal_volume_information_t *) volume_information )->device_path_size = 16;

	result = libagdb_internal_volume_information_read_device_path_data(
	          (libagdb_internal_volume_information_t *) volume_information,
	          path_data,
	          8,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libagdb_internal_volume_information_read_device_path_data(
	          (libagdb_internal_volume_information_t *) volume_information,
	          path_data,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	( (libagdb_internal_volume_information_t *) volume_information )->device_path_size = (uint32_t) MEMORY_MAXIMUM_ALLOCATION_SIZE + 1;

	result = libagdb_internal_volume_information_read_device_path_data(
	          (libagdb_internal_volume_information_t *) volume_information,
	          path_data,
	          (size_t) MEMORY_MAXIMUM_ALLOCATION_SIZE + 1,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libagdb_internal_volume_information_free(
	          (libagdb_internal_volume_information_t **) &volume_information,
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
	if( volume_information != NULL )
	{
		libagdb_internal_volume_information_free(
		 (libagdb_internal_volume_information_t **) &volume_information,
		 NULL );
	}
	return( 0 );
}

/* Tests the libagdb_volume_information_get_file_information function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_volume_information_get_file_information(
     void )
{
	libagdb_file_information_t *file_information     = NULL;
	libagdb_io_handle_t *io_handle                   = NULL;
	libagdb_volume_information_t *volume_information = NULL;
	libbfio_handle_t *file_io_handle                 = NULL;
	libcerror_error_t *error                         = NULL;
	libfdata_stream_t *data_stream                   = NULL;
	ssize64_t read_count                             = 0;
	int element_index                                = 0;
	int result                                       = 0;

	/* Initialize test with volume containing 1 file
	 */
	result = libagdb_io_handle_initialize(
	          &io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->file_header_signature                 = 0x0000000eUL;
	io_handle->volume_information_entry_size         = 56;
	io_handle->file_information_entry_size           = 52;
	io_handle->file_information_sub_entry_type1_size = 16;
	io_handle->file_information_sub_entry_type2_size = 20;

	result = libfdata_stream_initialize(
	          &data_stream,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          (ssize_t (*)(intptr_t *, intptr_t *, int, int, uint8_t *, size_t, uint32_t, uint8_t, libcerror_error_t **)) &agdb_test_volume_information_read_segment_data,
	          NULL,
	          (off64_t (*)(intptr_t *, intptr_t *, int, int, off64_t, libcerror_error_t **)) &agdb_test_volume_information_seek_segment_offset,
	          0,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_append_segment(
	          data_stream,
	          &element_index,
	          0,
	          0,
	          380,
	          0,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_volume_information_initialize(
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          agdb_test_volume_information_data1,
	          380,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libagdb_internal_volume_information_read_file_io_handle(
	              (libagdb_internal_volume_information_t *) volume_information,
	              io_handle,
	              data_stream,
	              file_io_handle,
	              0,
	              0,
	              &error );

	AGDB_TEST_ASSERT_EQUAL_INT64(
	 "read_count",
	 read_count,
	 (int64_t) 380 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case
	 */
	result = libagdb_volume_information_get_file_information(
	          volume_information,
	          0,
	          &file_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_information",
	 file_information );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: *file_information != NULL
	 */
	result = libagdb_volume_information_get_file_information(
	          volume_information,
	          0,
	          &file_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libagdb_file_information_free(
	          &file_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "file_information",
	 file_information );

	/* Test error cases: NULL volume_information, NULL file_information, invalid index
	 */
	result = libagdb_volume_information_get_file_information(
	          NULL,
	          0,
	          &file_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libagdb_volume_information_get_file_information(
	          volume_information,
	          0,
	          NULL,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libagdb_volume_information_get_file_information(
	          volume_information,
	          -1,
	          &file_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

	result = libagdb_internal_volume_information_free(
	          (libagdb_internal_volume_information_t **) &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_free(
	          &data_stream,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libagdb_io_handle_free(
	          &io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( volume_information != NULL )
	{
		libagdb_internal_volume_information_free(
		 (libagdb_internal_volume_information_t **) &volume_information,
		 NULL );
	}
	if( data_stream != NULL )
	{
		libfdata_stream_free(
		 &data_stream,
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

/* Tests the libagdb_volume_information_get_creation_time function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_volume_information_get_creation_time(
     libagdb_volume_information_t *volume_information )
{
	libcerror_error_t *error = NULL;
	uint64_t creation_time   = 0;
	int creation_time_is_set = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libagdb_volume_information_get_creation_time(
	          volume_information,
	          &creation_time,
	          &error );

	AGDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	creation_time_is_set = result;

	/* Test error cases
	 */
	result = libagdb_volume_information_get_creation_time(
	          NULL,
	          &creation_time,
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

	if( creation_time_is_set != 0 )
	{
		result = libagdb_volume_information_get_creation_time(
		          volume_information,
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
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libagdb_volume_information_get_serial_number function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_volume_information_get_serial_number(
     libagdb_volume_information_t *volume_information )
{
	libcerror_error_t *error = NULL;
	uint32_t serial_number   = 0;
	int result               = 0;
	int serial_number_is_set = 0;

	/* Test regular cases
	 */
	result = libagdb_volume_information_get_serial_number(
	          volume_information,
	          &serial_number,
	          &error );

	AGDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	serial_number_is_set = result;

	/* Test error cases
	 */
	result = libagdb_volume_information_get_serial_number(
	          NULL,
	          &serial_number,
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

	if( serial_number_is_set != 0 )
	{
		result = libagdb_volume_information_get_serial_number(
		          volume_information,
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
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libagdb_volume_information_get_utf8_device_path_size function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_volume_information_get_utf8_device_path_size(
     libagdb_volume_information_t *volume_information )
{
	libcerror_error_t *error         = NULL;
	size_t utf8_device_path_size     = 0;
	int result                       = 0;
	int utf8_device_path_size_is_set = 0;

	/* Test regular cases
	 */
	result = libagdb_volume_information_get_utf8_device_path_size(
	          volume_information,
	          &utf8_device_path_size,
	          &error );

	AGDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_device_path_size_is_set = result;

	/* Test error cases
	 */
	result = libagdb_volume_information_get_utf8_device_path_size(
	          NULL,
	          &utf8_device_path_size,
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

	if( utf8_device_path_size_is_set != 0 )
	{
		result = libagdb_volume_information_get_utf8_device_path_size(
		          volume_information,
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
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libagdb_volume_information_get_utf8_device_path function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_volume_information_get_utf8_device_path(
     libagdb_volume_information_t *volume_information )
{
	uint8_t utf8_device_path[ 512 ];

	libcerror_error_t *error    = NULL;
	int result                  = 0;
	int utf8_device_path_is_set = 0;

	/* Test regular cases
	 */
	result = libagdb_volume_information_get_utf8_device_path(
	          volume_information,
	          utf8_device_path,
	          512,
	          &error );

	AGDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_device_path_is_set = result;

	/* Test error cases
	 */
	result = libagdb_volume_information_get_utf8_device_path(
	          NULL,
	          utf8_device_path,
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

	if( utf8_device_path_is_set != 0 )
	{
		result = libagdb_volume_information_get_utf8_device_path(
		          volume_information,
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

		result = libagdb_volume_information_get_utf8_device_path(
		          volume_information,
		          utf8_device_path,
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

		result = libagdb_volume_information_get_utf8_device_path(
		          volume_information,
		          utf8_device_path,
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
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libagdb_volume_information_get_utf16_device_path_size function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_volume_information_get_utf16_device_path_size(
     libagdb_volume_information_t *volume_information )
{
	libcerror_error_t *error          = NULL;
	size_t utf16_device_path_size     = 0;
	int result                        = 0;
	int utf16_device_path_size_is_set = 0;

	/* Test regular cases
	 */
	result = libagdb_volume_information_get_utf16_device_path_size(
	          volume_information,
	          &utf16_device_path_size,
	          &error );

	AGDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_device_path_size_is_set = result;

	/* Test error cases
	 */
	result = libagdb_volume_information_get_utf16_device_path_size(
	          NULL,
	          &utf16_device_path_size,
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

	if( utf16_device_path_size_is_set != 0 )
	{
		result = libagdb_volume_information_get_utf16_device_path_size(
		          volume_information,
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
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libagdb_volume_information_get_utf16_device_path function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_volume_information_get_utf16_device_path(
     libagdb_volume_information_t *volume_information )
{
	uint16_t utf16_device_path[ 512 ];

	libcerror_error_t *error     = NULL;
	int result                   = 0;
	int utf16_device_path_is_set = 0;

	/* Test regular cases
	 */
	result = libagdb_volume_information_get_utf16_device_path(
	          volume_information,
	          utf16_device_path,
	          512,
	          &error );

	AGDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_device_path_is_set = result;

	/* Test error cases
	 */
	result = libagdb_volume_information_get_utf16_device_path(
	          NULL,
	          utf16_device_path,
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

	if( utf16_device_path_is_set != 0 )
	{
		result = libagdb_volume_information_get_utf16_device_path(
		          volume_information,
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

		result = libagdb_volume_information_get_utf16_device_path(
		          volume_information,
		          utf16_device_path,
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

		result = libagdb_volume_information_get_utf16_device_path(
		          volume_information,
		          utf16_device_path,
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
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libagdb_volume_information_get_number_of_files function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_volume_information_get_number_of_files(
     libagdb_volume_information_t *volume_information )
{
	libcerror_error_t *error   = NULL;
	int number_of_files        = 0;
	int number_of_files_is_set = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libagdb_volume_information_get_number_of_files(
	          volume_information,
	          &number_of_files,
	          &error );

	AGDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_files_is_set = result;

	/* Test error cases
	 */
	result = libagdb_volume_information_get_number_of_files(
	          NULL,
	          &number_of_files,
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

	if( number_of_files_is_set != 0 )
	{
		result = libagdb_volume_information_get_number_of_files(
		          volume_information,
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
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

	libagdb_io_handle_t *io_handle                   = NULL;
	libagdb_volume_information_t *volume_information = NULL;
	libcerror_error_t *error                         = NULL;
	int result                                       = 0;

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

	AGDB_TEST_UNREFERENCED_PARAMETER( argc )
	AGDB_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

	AGDB_TEST_RUN(
	 "libagdb_volume_information_initialize",
	 agdb_test_volume_information_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

	AGDB_TEST_RUN(
	 "libagdb_volume_information_free",
	 agdb_test_volume_information_free );

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

	AGDB_TEST_RUN(
	 "libagdb_internal_volume_information_free",
	 agdb_test_internal_volume_information_free );

	AGDB_TEST_RUN(
	 "libagdb_internal_volume_information_read_data",
	 agdb_test_internal_volume_information_read_data );

	AGDB_TEST_RUN(
	 "libagdb_internal_volume_information_read_device_path_data",
	 agdb_test_internal_volume_information_read_device_path_data );

	AGDB_TEST_RUN(
	 "libagdb_internal_volume_information_read_file_io_handle",
	 agdb_test_internal_volume_information_read_file_io_handle );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize volume_information for tests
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

	io_handle->file_header_signature                 = 0x0000000eUL;
	io_handle->volume_information_entry_size         = 56;
	io_handle->file_information_entry_size           = 52;
	io_handle->file_information_sub_entry_type1_size = 16;
	io_handle->file_information_sub_entry_type2_size = 20;

	result = libagdb_volume_information_initialize(
	          &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "volume_information",
	 volume_information );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_internal_volume_information_read_data(
	          (libagdb_internal_volume_information_t *) volume_information,
	          io_handle,
	          agdb_test_volume_information_data1,
	          56,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libagdb_internal_volume_information_read_device_path_data(
	          (libagdb_internal_volume_information_t *) volume_information,
	          &( agdb_test_volume_information_data1[ 56 ] ),
	          380 - 56,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Run tests
	 */
	AGDB_TEST_RUN_WITH_ARGS(
	 "libagdb_volume_information_get_creation_time",
	 agdb_test_volume_information_get_creation_time,
	 volume_information );

	AGDB_TEST_RUN_WITH_ARGS(
	 "libagdb_volume_information_get_serial_number",
	 agdb_test_volume_information_get_serial_number,
	 volume_information );

	AGDB_TEST_RUN_WITH_ARGS(
	 "libagdb_volume_information_get_utf8_device_path_size",
	 agdb_test_volume_information_get_utf8_device_path_size,
	 volume_information );

	AGDB_TEST_RUN_WITH_ARGS(
	 "libagdb_volume_information_get_utf8_device_path",
	 agdb_test_volume_information_get_utf8_device_path,
	 volume_information );

	AGDB_TEST_RUN_WITH_ARGS(
	 "libagdb_volume_information_get_utf16_device_path_size",
	 agdb_test_volume_information_get_utf16_device_path_size,
	 volume_information );

	AGDB_TEST_RUN_WITH_ARGS(
	 "libagdb_volume_information_get_utf16_device_path",
	 agdb_test_volume_information_get_utf16_device_path,
	 volume_information );

	AGDB_TEST_RUN_WITH_ARGS(
	 "libagdb_volume_information_get_number_of_files",
	 agdb_test_volume_information_get_number_of_files,
	 volume_information );

	AGDB_TEST_RUN(
	 "libagdb_volume_information_get_file_information",
	 agdb_test_volume_information_get_file_information );

	/* Clean up
	 */
	result = libagdb_internal_volume_information_free(
	          (libagdb_internal_volume_information_t **) &volume_information,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "volume_information",
	 volume_information );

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

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume_information != NULL )
	{
		libagdb_internal_volume_information_free(
		 (libagdb_internal_volume_information_t **) &volume_information,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libagdb_io_handle_free(
		 &io_handle,
		 NULL );
	}
#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

	return( EXIT_FAILURE );
}

