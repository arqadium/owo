/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC__OWO_MAINLOOP_H
#define INC__OWO_MAINLOOP_H

#include <owo/mainloop.h>

#include <SDL2/SDL.h>
#include <unilib/shand.h>

struct owo_ntt_group
{
	unsigned* ntt;
	ptri ntt_sz;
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
	owo_ntt_t* ntt_ids;
	ptri ntt_ids_sz;

	/* raster graphics */
	owo_ntt_t* rast_ntt_id;
	struct owo_raster** rast;
	ptri rast_sz;
	/* vector graphics */
	owo_ntt_t* vect_ntt_id;
	struct pvdata** vect;
	ptri vect_sz;
	/* [cache] texture data */
	owo_ntt_t* tex_ntt_id;
	SDL_Texture** tex;
	ptri tex_sz;
	/* nominal width/height */
	owo_ntt_t* nomlw_ntt_id;
	struct bound2** nomlw;
	ptri nomlw_sz;
	/* internal width/height */
	owo_ntt_t* intlw_ntt_id;
	struct bound2** intlw;
	ptri intlw_sz;
	/* X/Y position */
	owo_ntt_t* xypos_ntt_id;
	struct point2** xypos;
	ptri xypos_sz;
	/* Z index */
	owo_ntt_t* zindex_ntt_id;
	int** zindex;
	ptri zindex_sz;
	/* TODO: Implement a table for graphics entity grouping */
	struct owo_ntt_group* nttgrp;
	ptri nttgrp_sz;
	/* text */
	owo_ntt_t* text_ntt_id;
	const char*** text;
	ptri text_sz;
};

#endif /* INC__OWO_MAINLOOP_H */
