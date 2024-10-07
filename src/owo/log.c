/*********************************************************************\
 *                         Thoth Game Engine                         *
 *                                                                   *
 *               Copyright (C) 2019-2024 ARQADIUM LLC.               *
 *                        All rights reserved                        *
\*********************************************************************/

#include <owo/log.h>

#include <stdio.h>
#include <stdarg.h>

const char * const k_levels[OWO_LOG_MAX_LEVEL] = {
	"?????", "error", "warn ", "note ", "debug" };
const char * const k_prefix = "[owo/%s] ";

static void log(
	enum owo_log_level level, const chr * fmt, va_list args )
{
	/* ensure it is in range */
	level = level >= OWO_LOG_MAX_LEVEL ? OWO_LOG_LEVEL_INVAL
					   : level;

	printf( k_prefix, k_levels[level] );
	vprintf( fmt, args );
}

void owo_log( enum owo_log_level level, const chr * fmt, ... )
{
	va_list args;

	va_start( args, fmt );
	log( level, fmt, args );
	va_end( args );
}

void owo_logln( enum owo_log_level level, const chr * fmt, ... )
{
	va_list args;

	va_start( args, fmt );
	log( level, fmt, args );
	va_end( args );

	printf( "\n" );
}
