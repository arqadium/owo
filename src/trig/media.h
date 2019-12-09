/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#ifndef INC__TRIG_MEDIA_H
#define INC__TRIG_MEDIA_H

#include <stddef.h>

#include <SDL2/SDL.h>
#include <trig/helpers.h>

struct raster
{
	u8* data;
	u32 w, h;
};

int create_rect( u32, struct bound2*, struct raster* );
int read_img( u8*, size_t, struct raster* );
int read_imgf( const char*, struct raster* );
void rast2tex( SDL_Renderer*, struct raster*, SDL_Texture** );

#endif /* INC__TRIG_MEDIA_H */
