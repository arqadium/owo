/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC_API__OWO_MEDIA_H
#define INC_API__OWO_MEDIA_H

#include <stddef.h>

#include <unilib/decl.h>
#include <unilib/geometry.h>
#include <unilib/shand.h>

struct owo_raster
{
	u8* data;
	u32 l, w;
};

#if 0
UNI_API int owo_create_rect( u32, struct bound2*, struct owo_raster* );
#endif
UNI_API int owo_read_img( u8*, size_t, struct owo_raster* );
UNI_API int owo_read_imgf( const char*, struct owo_raster* );

#endif /* INC_API__OWO_MEDIA_H */
