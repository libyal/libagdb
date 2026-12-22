/*
 * Functions for testing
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

#include "agdb_test_libbfio.h"
#include "agdb_test_libcerror.h"
#include "agdb_test_libclocale.h"
#include "agdb_test_libuna.h"

/* Retrieves source as a narrow string
 * Returns 1 if successful or -1 on error
 */
int agdb_test_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error )
{
	static char *function     = "agdb_test_get_narrow_source";
	size_t narrow_source_size = 0;
	size_t source_length      = 0;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result                = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( narrow_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid narrow string.",
		 function );

		return( -1 );
	}
	if( narrow_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid narrow string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine narrow string size.",
		 function );

		return( -1 );
	}
#else
	narrow_source_size = source_length + 1;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( narrow_string_size < narrow_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: narrow string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_copy_from_utf32(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_copy_from_utf16(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_copy_from_utf32(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_copy_from_utf16(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
#else
	if( system_string_copy(
	     narrow_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
	narrow_string[ source_length ] = 0;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Retrieves source as a wide string
 * Returns 1 if successful or -1 on error
 */
int agdb_test_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error )
{
	static char *function   = "agdb_test_get_wide_source";
	size_t wide_source_size = 0;
	size_t source_length    = 0;

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result              = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( wide_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid wide string.",
		 function );

		return( -1 );
	}
	if( wide_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid wide string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	wide_source_size = source_length + 1;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine wide string size.",
		 function );

		return( -1 );
	}
#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( wide_string_size < wide_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: wide string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( system_string_copy(
	     wide_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}
	wide_string[ source_length ] = 0;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_utf8(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_utf8(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_byte_stream(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_byte_stream(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Creates a file IO handle for test data
 * Returns 1 if successful or -1 on error
 */
int agdb_test_open_file_io_handle(
     libbfio_handle_t **file_io_handle,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	static char *function = "agdb_test_open_file_io_handle";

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
	if( libbfio_memory_range_initialize(
	     file_io_handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to create file IO handle.",
		 function );

		goto on_error;
	}
	if( libbfio_memory_range_set(
	     *file_io_handle,
	     data,
	     data_size,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set memory range of file IO handle.",
		 function );

		goto on_error;
	}
	if( libbfio_handle_open(
	     *file_io_handle,
	     LIBBFIO_OPEN_READ,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file IO handle.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *file_io_handle != NULL )
	{
		libbfio_handle_free(
		 file_io_handle,
		 NULL );
	}
	return( -1 );
}

/* Closes a file IO handle for test data
 * Returns 0 if successful or -1 on error
 */
int agdb_test_close_file_io_handle(
     libbfio_handle_t **file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "agdb_test_close_file_io_handle";
	int result            = 0;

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
	if( libbfio_handle_close(
	     *file_io_handle,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file IO handle.",
		 function );

		result = -1;
	}
	if( libbfio_handle_free(
	     file_io_handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file IO handle.",
		 function );

		result = -1;
	}
	return( result );
}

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

/* Volume 1 device path sample (4 characters \"TEST\" in UTF-16LE, 10 bytes)
 */
static const uint8_t agdb_test_file_volume_1_device_path[ 10 ] = {
	'T', 0, 'E', 0, 'S', 0, 'T', 0, 0, 0
};

/* Builds a valid 632-byte uncompressed AGDB file with 2 volumes (with alignment padding) and 1 source
 */
void agdb_test_file_build_uncompressed_data(
      uint8_t *buffer )
{
	memory_set(
	 buffer,
	 0,
	 632 );

	/* File header (12 bytes): signature 0x0e, data_size 632, header_size 80
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0 ] ),
	 0x0000000eUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 4 ] ),
	 632 );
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

	/* Volume 1 at offset 464 (56-byte entry + 10-byte UTF-16 device path \"TEST\" + 2-byte alignment padding -> ends at 532)
	 * Source 0 at offset 532 (100 bytes -> ends at 632), executable filename at offset 532 + 44 = 576
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 508 ] ),
	 4 );

	memory_copy(
	 &( buffer[ 520 ] ),
	 agdb_test_file_volume_1_device_path,
	 10 );

	memory_copy(
	 &( buffer[ 576 ] ),
	 "TEST.EXE",
	 9 );
}
