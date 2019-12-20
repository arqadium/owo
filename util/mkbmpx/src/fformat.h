/****************************************************************************\
 *                                mkbmpx CLI                                *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC__MKBMPX_FFORMAT_H
#define INC__MKBMPX_FFORMAT_H

enum /* bmpx_colspc */
{
	BMPX_COLSPC_INVALID = 0,
	/* 1 bit/px */
	BMPX_COLSPC_1PAL,
	BMPX_COLSPC_1PAL_D,
	/* 2 bits/px */
	BMPX_COLSPC_2PAL,
	BMPX_COLSPC_2PAL_D,
	/* 4 bits/px */
	BMPX_COLSPC_4PAL,
	BMPX_COLSPC_4PAL_D,
	/* 8 bits/px */
	BMPX_COLSPC_8PAL,
	BMPX_COLSPC_8PAL_D,
	/* 16 bits/px */
	BMPX_COLSPC_16PAL,
	/* 8 bits/px */
	/* R 2-bit, G 2-bit, B 3-bit */
	BMPX_COLSPC_RGB223,
	/* 16 bits/px */
	/* the bits for each channel are in the mnemonic */
	BMPX_COLSPC_RGB555,
	BMPX_COLSPC_RGB565,
	BMPX_COLSPC_RGBA5551,
	/* these two have 8 bits per channel */
	/* 24 bits/px */
	BMPX_COLSPC_RGB24,
	/* 32 bits/px */
	BMPX_COLSPC_RGBA32,
	/* these two have 16 bits per channel */
	/* 48 bits/px */
	BMPX_COLSPC_RGB48,
	/* 64 bits/px */
	BMPX_COLSPC_RGBA64,
	BMPX_MAX_COLSPC
};

struct bmpx_image
{
	unsigned char ver, colspc;
	unsigned short palsz, w, h;
	unsigned crc32;
	const unsigned char* pal;
	const unsigned char* img;
};

#endif /* INC__MKBMPX_FFORMAT_H */
