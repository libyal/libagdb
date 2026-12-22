/*
 * Library debug functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "agdb_test_functions.h"
#include "agdb_test_libbfio.h"
#include "agdb_test_libcerror.h"
#include "agdb_test_macros.h"
#include "agdb_test_unused.h"

#include "../libagdb/libagdb_debug.h"
#include "../libagdb/libagdb_libfdatetime.h"
#include "../libagdb/libagdb_libuna.h"

#if defined( HAVE_DEBUG_OUTPUT )

#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

/* Tests the libagdb_debug_print_filetime_value function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_debug_print_filetime_value(
     void )
{
	uint8_t byte_stream[ 8 ] = { 0 };

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libagdb_debug_print_filetime_value(
	          "agdb_test_debug_print_filetime_value",
	          "creation time\t\t\t",
	          byte_stream,
	          8,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME_NANO_SECONDS,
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
	result = libagdb_debug_print_filetime_value(
	          "agdb_test_debug_print_filetime_value",
	          "creation time\t\t\t",
	          NULL,
	          8,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME_NANO_SECONDS,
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

/* Tests the libagdb_debug_print_string_value function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_debug_print_string_value(
     void )
{
	static const uint8_t byte_stream[ 9 ] = {
		'T', 'E', 'S', 'T', '.', 'E', 'X', 'E', 0
	};

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libagdb_debug_print_string_value(
	          "agdb_test_debug_print_string_value",
	          "executable filename\t\t",
	          byte_stream,
	          9,
	          LIBUNA_CODEPAGE_ASCII,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test invocation with an empty byte stream
	 */
	result = libagdb_debug_print_string_value(
	          "agdb_test_debug_print_string_value",
	          "executable filename\t\t",
	          NULL,
	          0,
	          LIBUNA_CODEPAGE_ASCII,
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
	return( 0 );
}

/* Tests the libagdb_debug_print_utf16_string_value function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_debug_print_utf16_string_value(
     void )
{
	static const uint8_t byte_stream[ 8 ] = {
		'T', 0, 'E', 0, 'S', 0, 'T', 0
	};

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libagdb_debug_print_utf16_string_value(
	          "agdb_test_debug_print_utf16_string_value",
	          "file path\t\t",
	          byte_stream,
	          8,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test invocation with an empty byte stream
	 */
	result = libagdb_debug_print_utf16_string_value(
	          "agdb_test_debug_print_utf16_string_value",
	          "file path\t\t",
	          NULL,
	          0,
	          LIBUNA_ENDIAN_LITTLE,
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
	return( 0 );
}

/* Tests the libagdb_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_debug_print_read_offsets(
     void )
{
	uint8_t data[ 16 ] = { 0 };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = libagdb_debug_print_read_offsets(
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

	/* Test regular cases
	 */
	result = agdb_test_open_file_io_handle(
	          &file_io_handle,
	          data,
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

	result = libbfio_handle_set_track_offsets_read(
	          file_io_handle,
	          1,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( libbfio_handle_read_buffer_at_offset(
	     file_io_handle,
	     data,
	     16,
	     (off64_t) 0,
	     &error ) != 16 )
	{
		goto on_error;
	}
	result = libagdb_debug_print_read_offsets(
	          file_io_handle,
	          &error );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	AGDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( agdb_test_close_file_io_handle(
	     &file_io_handle,
	     &error ) != 0 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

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

#if defined( HAVE_DEBUG_OUTPUT )
#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

	AGDB_TEST_RUN(
	 "libagdb_debug_print_filetime_value",
	 agdb_test_debug_print_filetime_value );

	AGDB_TEST_RUN(
	 "libagdb_debug_print_string_value",
	 agdb_test_debug_print_string_value );

	AGDB_TEST_RUN(
	 "libagdb_debug_print_utf16_string_value",
	 agdb_test_debug_print_utf16_string_value );

	AGDB_TEST_RUN(
	 "libagdb_debug_print_read_offsets",
	 agdb_test_debug_print_read_offsets );

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */
#endif /* defined( HAVE_DEBUG_OUTPUT ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_DEBUG_OUTPUT )
#if defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBAGDB_DLL_IMPORT ) */
#endif /* defined( HAVE_DEBUG_OUTPUT ) */
}
