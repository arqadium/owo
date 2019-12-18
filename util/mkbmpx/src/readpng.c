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
#include "helpers.h"

/* PURE FUNCTION */
OPTION(bmpx_image) bmpx_readpng32( const char* fname )
{
	OPTION(bmpx_image) ret;
	unsigned e, w, h;
	unsigned char* d;

	assert( fname != NULL );

	ret.is = 0;

	e = lodepng_decode32_file( &d, &w, &h, fname );

	if(e)
	{
		return ret;
	}

	ret.val.ver = 1;
	ret.val.colspc = BMPX_COLSPC_RGBA32;
	ret.val.palsz = 0;
	ret.val.w = w > USHRT_MAX ? USHRT_MAX : (unsigned short)(w);
	ret.val.h = h > USHRT_MAX ? USHRT_MAX : (unsigned short)(h);
	ret.val.pal = NULL;
	ret.val.img = (const unsigned char*)d;

	ret.is = 1;

	return ret;
}
