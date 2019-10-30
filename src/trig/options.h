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

typedef void ( *PFN_init_cb )( struct game_state* );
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
	struct bound2 real_res;
	/* raster graphics */
	unsigned* rast_ntt_id;
	SDL_Texture** rast_tex;
	size_t rast_sz;
	/* vector graphics */
	unsigned* vect_ntt_id;
	struct pvdata* vect_data;
	size_t vect_sz;
	/* nominal length/width */
	unsigned* nomlw_ntt_id;
	struct bound2* nomlw;
	size_t nomlw_sz;
	/* internal length/width */
	unsigned* intlw_ntt_id;
	struct bound2* intlw;
	size_t intlw_sz;
	/* X/Y position */
	unsigned* xypos_ntt_id;
	struct point2* xypos;
	size_t xypos_sz;
	/* Z index */
	unsigned* zindex_ntt_id;
	int* zindex;
	size_t zindex_sz;

	const char* game_name;
};

struct cb_oneshot_init
{
	PFN_init_cb cb;
};

struct keycfg
{
	short up, down, left, right, a, b, x, y, sel, start, l, r, zl, zr,
	  plus, minus;
};

extern const struct keycfg k_default_keys;
extern const struct bound2 k_default_res;

#endif /* INC__TRIG_OPTIONS_H */
