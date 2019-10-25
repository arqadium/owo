/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#ifndef INC__TRIG_ENTITY_H
#define INC__TRIG_ENTITY_H

#include <stddef.h>

struct gfx
{
	SDL_Texture* tex;
	unsigned tex_w, tex_h;
	unsigned nom_w, nom_h;
	int nom_x, nom_y;
};

struct text
{
	char *content;
	size_t len;
};

enum
{
	NTT_TYPE_NONE = 0,
	NTT_TYPE_GFX,
	NTT_TYPE_TEXT
};

struct ntt
{
	unsigned id;
	unsigned short type;
	union
	{
		struct gfx gfx;
		struct text text;
	};
};

#endif /* INC__TRIG_ENTITY_H */
