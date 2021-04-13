/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2021 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC_API__OWO_MEDIA_H
#define INC_API__OWO_MEDIA_H

#include <uni/decl.h>
#include <uni/types/geo.h>
#include <uni/types/int.h>

struct owo_raster
{
	u8 * data;
	u32 l, w;
};

void owo_create_rect( u32, struct bound2 *, struct owo_raster * );
int owo_read_img( u8 *, ptri, struct owo_raster * );
int owo_read_imgf( const char *, struct owo_raster * );

#endif /* INC_API__OWO_MEDIA_H */
