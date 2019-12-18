/****************************************************************************\
 *                                mkbmpx CLI                                *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#include "serialise.h"

#include <assert.h>
#include <stddef.h>

static int colspc_ispal( unsigned v )
{
	return v > BMPX_COLSPC_INVALID && v <= BMPX_COLSPC_16PAL;
}

static int colspc2bpp( unsigned v )
{
	if(v >= BMPX_MAX_COLSPC)
	{
		return -1;
	}

	switch(v)
	{
	case BMPX_COLSPC_RGBA64:
		return 64;
	case BMPX_COLSPC_RGB48:
		return 48;
	case BMPX_COLSPC_RGBA32:
		return 32;
	case BMPX_COLSPC_RGB24:
		return 24;
	case BMPX_COLSPC_16PAL:
	case BMPX_COLSPC_RGBA5551:
	case BMPX_COLSPC_RGB565:
	case BMPX_COLSPC_RGB555:
		return 16;
	case BMPX_COLSPC_RGB223:
	case BMPX_COLSPC_8PAL:
	case BMPX_COLSPC_8PAL_D:
		return 8;
	case BMPX_COLSPC_4PAL:
	case BMPX_COLSPC_4PAL_D:
		return 4;
	case BMPX_COLSPC_2PAL:
	case BMPX_COLSPC_2PAL_D:
		return 2;
	case BMPX_COLSPC_1PAL:
	case BMPX_COLSPC_1PAL_D:
		return 1;
	case BMPX_COLSPC_INVALID:
	default:
		return -1;
	}
}

/* PURE FUNCTION */
static long long getbufsz( const struct bmpx_image* img )
{
	int bpp, bpp2;
	long long ret;

	assert( img != NULL );

	bpp = colspc2bpp( img->colspc );
	assert( bpp > 0 );

	ret = 0x10;

	if(colspc_ispal( img->colspc ))
	{
		unsigned msb, palsz;

		/* image is paletted */
		/* add buffer bits to get to the next whole byte */
		bpp2 = bpp * img->palsz;
		bpp2 = ((bpp2 >> 3) << 3) < bpp2 ? (bpp2 >> 3) + 1 : bpp2 >> 3;

		/* get the smallest power of 2 that can contain all palette indices */
		palsz = img->palsz;
		for(msb = 0; (palsz >>= 1) != 0; msb++);

		/* do the same for the image data */
		bpp2 = img->w * img->h;
		/* round up to nearest power of two */
		palsz = (img->palsz & (1 << msb)) | (1 << msb);
		bpp2 *= msb;
		/* add buffer bits (again) */
		bpp2 = ((bpp2 >> 3) << 3) < bpp2 ? (bpp2 >> 3) + 1 : bpp2 >> 3;
	}

	return ret;
}

int bmpx_tobuf( const struct bmpx_image* img, unsigned char* out )
{
	return 0;
}
