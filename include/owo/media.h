/*********************************************************************\
 *                         Thoth Game Engine                         *
 *                                                                   *
 *               Copyright (C) 2019-2024 ARQADIUM LLC.               *
 *                        All rights reserved                        *
\*********************************************************************/

#ifndef INC_API__OWO_MEDIA_H
#define INC_API__OWO_MEDIA_H

#include <hn/types/base.h>
#include <hn/types/int.h>
#include <hn/types/intvec.h>

struct owo_raster
{
	u8 * data;
	u32 l, w;
};

void owo_create_rect( u32, u32v2 *, struct owo_raster * );
int owo_read_img( u8 *, ptri, struct owo_raster * );
int owo_read_imgf( const char *, struct owo_raster * );

#endif /* INC_API__OWO_MEDIA_H */
