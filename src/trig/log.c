/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#include "log.h"

#include <stdarg.h>
#include <stdio.h>

#include <trig/err.h>

int trig_print( const char* fmt, ... )
{
	va_list args;

	ASSERT_RETNEG1( fmt != NULL );
	printf( "\n[TRiG/log ] " );
	va_start( args, fmt );
	vprintf( fmt, args );
	va_end( args );

	return 0;
}

int trig_pwarn( const char* fmt, ... )
{
	va_list args;

	ASSERT_RETNEG1( fmt != NULL );
	printf( "\n[TRiG/warn] " );
	va_start( args, fmt );
	vprintf( fmt, args );
	va_end( args );

	return 0;
}

int trig_perror( const char* fmt, ... )
{
	va_list args;

	ASSERT_RETNEG1( fmt != NULL );
	printf( "\n[TRiG/err ] " );
	va_start( args, fmt );
	vprintf( fmt, args );
	va_end( args );

	return 0;
}
