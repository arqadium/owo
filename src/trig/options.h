/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#ifndef INC__TRIG_OPTIONS_H
#define INC__TRIG_OPTIONS_H

#define NOM_RES_W 640
#define NOM_RES_H 360

struct game_state;

#include <trig/media.h>

typedef void (*PFN_init_cb )(struct game_state*);
typedef void ( *PFN_fini_cb )( struct game_state* );

enum
{
	TRIG_CB_CODE_NONE = 0,
	TRIG_CB_CODE_ONESHOT
};

struct game_state
{
	SDL_Window* window;
	SDL_Renderer* renderer;

	struct keycfg keyconf;
	struct { unsigned w, h; } real_res;
	struct gfx** gfxs;
	size_t gfxs_sz;

	const char* game_name;
};

struct cb_oneshot_init
{
	PFN_init_cb cb;
};

struct keycfg
{
	short up, down, left, right, a, b, x, y, sel, start, l, r, zl, zr, plus,
		minus;
};

extern const struct keycfg k_default_keys;
extern const struct { unsigned w, h; } k_default_res;

#endif /* INC__TRIG_OPTIONS_H */
