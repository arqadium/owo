/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#ifndef INC__TRIG_MEDIA_H
#define INC__TRIG_MEDIA_H

#include <trig/main.h>
#include <trig/err.h>
#include <trig/options.h>

struct rect
{
	int x, y, w, h;
};

struct gfx
{
	SDL_Texture* tex;
	unsigned tex_w, tex_h;
	unsigned nom_w, nom_h;
	int nom_x, nom_y;
};

err_t load_image_file( game_state_t*, const char*, struct gfx* );
err_t register_gfx( game_state_t*, struct gfx* );
void unload_gfx( struct gfx** );

#endif /* INC__TRIG_MEDIA_H */
