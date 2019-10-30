/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#ifndef INC__TRIG_ENTITY_H
#define INC__TRIG_ENTITY_H

#include <stddef.h>

struct point2
{
	int x, y;
};

struct bound2
{
	unsigned l, w;
};

struct gfx_rast
{
	SDL_Texture* tex;
	unsigned tex_w, tex_h;
	unsigned nom_w, nom_h;
	int nom_x, nom_y;
};

struct gfx_vec
{
	unsigned nom_w, nom_h;
	int nom_x, nom_y;
};

struct str
{
	char *content; /* UTF-8 always */
	size_t len;
};

enum
{
	NTT_TYPE_NONE = 0,
	NTT_TYPE_RAST,
	NTT_TYPE_VEC,
	NTT_TYPE_TEXT
};

#endif /* INC__TRIG_ENTITY_H */
