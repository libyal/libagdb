/*
 * Tools getopt functions test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "agdb_test_libcerror.h"
#include "agdb_test_macros.h"
#include "agdb_test_memory.h"
#include "agdb_test_unused.h"

#include "../agdbtools/agdbtools_getopt.h"

/* Tests the agdbtools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_getopt_get_options_string(
     void )
{
	agdbtools_option_t options[ ] = {
		{ 'h', NULL, "shows this help" },
		{ 'v', NULL, "verbose output to stderr" },
		{ 'V', NULL, "print version" },
		{ 0, "source", "the source file" },
	};

	system_character_t options_string[ 32 ] = { 0 };
	size_t options_string_index             = 0;
	int result                              = 0;

	/* Test regular cases
	 */
	result = agdbtools_getopt_get_options_string(
	          options,
	          4,
	          options_string,
	          32 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_index = system_string_length(
	                         options_string );

	AGDB_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_index",
	 options_string_index,
	 (size_t) 3 );

	result = system_string_compare(
	          options_string,
	          _SYSTEM_STRING( "hvV" ),
	          3 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = agdbtools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          32 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = agdbtools_getopt_get_options_string(
	          options,
	          4,
	          NULL,
	          32 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = agdbtools_getopt_get_options_string(
	          options,
	          4,
	          options_string,
	          2 );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the agdbtools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_getopt_wrapped_fprint(
     void )
{
	const char *text = \
		"The quick brown fox jumps over the lazy dog.";

	FILE *stream       = NULL;
	size_t text_length = 0;

	text_length = narrow_string_length(
	               text );

	/* Test invocation of function only
	 */
	stream = file_stream_open(
	          "agdb_test_tools_getopt.log",
	          FILE_STREAM_OPEN_WRITE );

	if( stream == NULL )
	{
		return( 0 );
	}
	agdbtools_getopt_wrapped_fprint(
	 stream,
	 40,
	 0,
	 "",
	 text,
	 text_length );

	agdbtools_getopt_wrapped_fprint(
	 stream,
	 40,
	 3,
	 "\t",
	 text,
	 text_length );

	/* Test invocation with NULL arguments
	 */
	agdbtools_getopt_wrapped_fprint(
	 NULL,
	 40,
	 0,
	 "",
	 text,
	 text_length );

	agdbtools_getopt_wrapped_fprint(
	 stream,
	 40,
	 0,
	 "",
	 NULL,
	 0 );

	agdbtools_getopt_wrapped_fprint(
	 stream,
	 40,
	 0,
	 NULL,
	 text,
	 text_length );

	if( file_stream_close(
	     stream ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

/* Tests the agdbtools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_getopt_usage_fprint(
     void )
{
	agdbtools_option_t options[ ] = {
		{ 'h', NULL, "shows this help" },
		{ 'v', NULL, "verbose output to stderr" },
		{ 'V', NULL, "print version" },
		{ 0, "source", "the source file" },
	};

	const char *description = \
		"Use agdbinfo to determine information about a Windows SuperFetch database file.";

	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = file_stream_open(
	          "agdb_test_tools_getopt.log",
	          FILE_STREAM_OPEN_WRITE );

	if( stream == NULL )
	{
		return( 0 );
	}
	agdbtools_getopt_usage_fprint(
	 stream,
	 "agdbinfo",
	 description,
	 options,
	 4 );

	agdbtools_getopt_usage_fprint(
	 stream,
	 "agdbinfo",
	 NULL,
	 options,
	 4 );

	/* Test invocation with NULL arguments
	 */
	agdbtools_getopt_usage_fprint(
	 NULL,
	 "agdbinfo",
	 description,
	 options,
	 4 );

	agdbtools_getopt_usage_fprint(
	 stream,
	 NULL,
	 description,
	 options,
	 4 );

	agdbtools_getopt_usage_fprint(
	 stream,
	 "agdbinfo",
	 description,
	 NULL,
	 4 );

	if( file_stream_close(
	     stream ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

#if !defined( HAVE_GETOPT )

/* Tests the agdbtools_getopt function
 * Returns 1 if successful or 0 if not
 */
int agdb_test_tools_getopt(
     void )
{
	system_character_t options_string[]    = _SYSTEM_STRING( "hvc:" );
	system_character_t *argument_values[ ] = {
		_SYSTEM_STRING( "agdb_test_tools_getopt" ),
		_SYSTEM_STRING( "-h" ),
		_SYSTEM_STRING( "-v" ),
		_SYSTEM_STRING( "-c" ),
		_SYSTEM_STRING( "value" ),
		_SYSTEM_STRING( "-x" ),
		_SYSTEM_STRING( "non_option" ),
	};

	system_character_t *result_string = NULL;
	system_integer_t option           = 0;

	/* Test regular cases
	 */
	optind = 1;

	option = agdbtools_getopt(
	          7,
	          argument_values,
	          options_string );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 option,
	 (system_integer_t) 'h' );

	option = agdbtools_getopt(
	          7,
	          argument_values,
	          options_string );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 option,
	 (system_integer_t) 'v' );

	option = agdbtools_getopt(
	          7,
	          argument_values,
	          options_string );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 option,
	 (system_integer_t) 'c' );

	AGDB_TEST_ASSERT_IS_NOT_NULL(
	 "optarg",
	 optarg );

	if( optarg != NULL )
	{
		result_string = system_string_search_string(
		              optarg,
		              _SYSTEM_STRING( "value" ),
		              system_string_length(
		                      optarg ) );

		AGDB_TEST_ASSERT_IS_NOT_NULL(
		 "result_string",
		 result_string );
	}
	/* Test the unknown option and the non option argument
	 */
	option = agdbtools_getopt(
	          7,
	          argument_values,
	          options_string );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 option,
	 (system_integer_t) '?' );

	option = agdbtools_getopt(
	          7,
	          argument_values,
	          options_string );

	AGDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 option,
	 (system_integer_t) -1 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* !defined( HAVE_GETOPT ) */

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

	AGDB_TEST_RUN(
	 "agdbtools_getopt_get_options_string",
	 agdb_test_tools_getopt_get_options_string );

	AGDB_TEST_RUN(
	 "agdbtools_getopt_wrapped_fprint",
	 agdb_test_tools_getopt_wrapped_fprint );

	AGDB_TEST_RUN(
	 "agdbtools_getopt_usage_fprint",
	 agdb_test_tools_getopt_usage_fprint );

#if !defined( HAVE_GETOPT )

	AGDB_TEST_RUN(
	 "agdbtools_getopt",
	 agdb_test_tools_getopt );

#endif /* !defined( HAVE_GETOPT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
