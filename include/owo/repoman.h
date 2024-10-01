/*********************************************************************\
 *                         Thoth Game Engine                         *
 *                                                                   *
 *               Copyright (C) 2019-2024 ARQADIUM LLC.               *
 *                        All rights reserved                        *
\*********************************************************************/

#ifndef INC_API__OWO_REPOMAN_H
#define INC_API__OWO_REPOMAN_H

enum owo_repoman_filetypes
{
	OWO_REPOMAN_GENERIC,
	OWO_REPOMAN_TEXT,
	OWO_REPOMAN_WAVEFORM,
	OWO_REPOMAN_RASTER
};

struct owo_repoman_fs_opts
{
	/* picks up .txt into UTF-32 */
	u32 aware_text : 1;
	/* picks up .aac into PCM s16le */
	u32 aware_waveform : 1;
	/* picks up .png into raw RGBA bitmaps */
	u32 aware_raster : 1;
};

struct owo_repoman_fs;

struct owo_repoman_fs * owo_repoman_fs_make( const chr * );

#endif /* INC_API__OWO_REPOMAN_H */
