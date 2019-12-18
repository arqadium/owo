/****************************************************************************\
 *                                mkbmpx CLI                                *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#include "readpng.h"

#include <assert.h>
#include <limits.h>
#include <lodepng/lodepng.h>
#include <stdio.h>

#include "fformat.h"

int bmpx_readpng32( const char* fname, struct bmpx_image* ret )
{
	unsigned e, w, h;
	unsigned char* d;

	assert( fname != NULL );
	assert( ret != NULL );

	e = lodepng_decode32_file( &d, &w, &h, fname );

	if(e)
	{
		fprintf( stderr, "error %u: %s\n", e, lodepng_error_text( e ) );

		return 1;
	}

	ret->ver = 1;
	ret->colspc = BMPX_COLSPC_RGBA32;
	ret->palsz = 0;
	ret->w = w > USHRT_MAX ? USHRT_MAX : (unsigned short)(w);
	ret->h = h > USHRT_MAX ? USHRT_MAX : (unsigned short)(h);
	ret->pal = NULL;
	ret->img = (void*)(d);

	return 0;
}
