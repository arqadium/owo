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
	"error", "warn ", "note ", "debug", "?????" };

void owo_log( enum owo_log_level level, const chr * fmt, ... )
{
	va_list args;

	/* ensure it is in range */
	level = level >= OWO_LOG_MAX_LEVEL ? OWO_LOG_LEVEL_INVAL
					   : level;

	printf( "[owo/%s] ", k_levels[level] );

	va_start( args, fmt );
	vprintf( fmt, args );
	va_end( args );
}

void owo_logln( enum owo_log_level level, const chr * fmt, ... )
{
	va_list args;

	/* ensure it is in range */
	level = level >= OWO_LOG_MAX_LEVEL ? OWO_LOG_LEVEL_INVAL
					   : level;

	printf( "[owo/%s] ", k_levels[level] );

	va_start( args, fmt );
	vprintf( fmt, args );
	va_end( args );

	printf( "\n" );
}
