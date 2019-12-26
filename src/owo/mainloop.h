/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC__OWO_MAINLOOP_H
#define INC__OWO_MAINLOOP_H

/* Nominal screen resolution */
#define OWO_NOM_RES_L 640
#define OWO_NOM_RES_W 360

#include <stddef.h>

#include <SDL2/SDL.h>
#include <owo/media.h>
#include <owo/options.h>
#include <unilib/geometry.h>
#include <unilib/decl.h>

struct owo_state;

typedef void ( *PFN_init_cb )( struct owo_state* );
typedef void ( *PFN_fini_cb )( struct owo_state* );

struct owo_ntt_group
{
	unsigned* ntt;
	size_t ntt_sz;
};

struct owo_state
{
	SDL_Window* win;
	SDL_Renderer* ren;

	struct owo_keycfg keyconf;
	struct bound2 real_res;
	const char* game_name;
	float res_ratio_l, res_ratio_w;

	/* *** entity data ***
	 * this is a relational-style table series containing all graphics
	 * entity data, both raster and vector. everything is keyed by
	 * *_ntt_id. some fields are marked [cache] and are used and maintained
	 * by the engine loop internally, not meant to be addressed by the user
	 * directly.
	 *
	 * defaults when no data is present:
	 *   rast, vect: no image, not rendered
	 *   nomlw: internal width/height used instead
	 *   intlw: no size data, not rendered (does NOT borrow nomlw)
	 *   xypos: (0, 0)
	 *   zindex: undefined, may be rendered in any order
	 */

	/* used ntt IDs */
	unsigned* ntt_ids;
	size_t ntt_ids_sz;

	/* raster graphics */
	unsigned* rast_ntt_id;
	struct owo_raster** rast;
	size_t rast_sz;
	/* vector graphics */
	unsigned* vect_ntt_id;
	struct pvdata** vect;
	size_t vect_sz;
	/* [cache] texture data */
	unsigned* tex_ntt_id;
	SDL_Texture** tex;
	size_t tex_sz;
	/* nominal width/height */
	unsigned* nomlw_ntt_id;
	struct bound2** nomlw;
	size_t nomlw_sz;
	/* internal width/height */
	unsigned* intlw_ntt_id;
	struct bound2** intlw;
	size_t intlw_sz;
	/* X/Y position */
	unsigned* xypos_ntt_id;
	struct point2** xypos;
	size_t xypos_sz;
	/* Z index */
	unsigned* zindex_ntt_id;
	int** zindex;
	size_t zindex_sz;
	/* [cache] Z index ordering */
	unsigned* zindex_ord;
	/* TODO: Implement a table for graphics entity grouping */
	struct owo_ntt_group* gnttgrp;
	size_t gnttgrp_sz;
	/* text */
	unsigned* text_ntt_id;
	const char*** text;
	size_t text_sz;
};

UNI_API void owo_del_tex_cache( struct owo_state* );
UNI_API void owo_upd8_tex_cache( struct owo_state* );
UNI_API int owo_mainloop( struct owo_state* );

#endif /* INC__OWO_MAINLOOP_H */
