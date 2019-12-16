/****************************************************************************\
 *                                mkbmpx CLI                                *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC__MKBMPX_FFORMAT_H
#define INC__MKBMPX_FFORMAT_H

/* TYPES MODULE */

/* ***
 * High level description of BMPX file format
 *
 * $0000 :: const ascii("BMPX") :: Magic byte sequence for file format
 * $0004 :: const u8(0x01)      :: Version code
 * $0005 :: var u8()            :: Colour space [note 1]
 * $0006 :: var u16()           :: Palette size [note 2]
 * $0008 :: var u32()           :: CRC-32 of all data hereafter
 * $000C :: var u16()           :: Image width (horizontal)
 * $000E :: var u16()           :: Image height (vertical)
 * $...? :: var void[]()        :: Palette data [note 3]
 * $...? :: var void[]()        :: Payload! [note 3]
 *
 * Note 1: bit depth may range from 1 to 64 bits per pixel. See the enum
 *     below for all available spaces; their comments specify bits per pixel;
 *     enums with suffix ‘_D’ use a default palette and omit palette
 *     information; if a space does not use a custom palette it is omitted
 *     from the file entirely
 * Note 2: palette size may range from 1 to 65,536 colours; if the colour
 *     space does not use a palette, this field is present but its value is
 *     ignored. stored as the value - 1 in a 16-bit unsigned int
 * Note 3: storage of this data is bit-packed; the number of bits used is the
 *     smallest power of 2 that can hold the number of colours specified in
 *     the header, and filler bits are used at the end to the next whole byte
 *     if necessary
 */

enum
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
