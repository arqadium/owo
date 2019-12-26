/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC__OWO_MEDIA_H
#define INC__OWO_MEDIA_H

#include <stddef.h>

#include <SDL2/SDL.h>
#include <unilib/geometry.h>
#include <unilib/shand.h>

struct raster
{
	u8* data;
	u32 l, w;
};

int create_rect( u32, struct bound2*, struct raster* );
int read_img( u8*, size_t, struct raster* );
int read_imgf( const char*, struct raster* );
void rast2tex( SDL_Renderer*, struct raster*, SDL_Texture** );

#endif /* INC__OWO_MEDIA_H */
