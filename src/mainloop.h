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
#include <unilib/array.h>
#include <unilib/shand.h>
#include <owo/tables.h>

struct owo_state
{
	SDL_Window* win;
	SDL_Renderer* ren;

	struct owo_keycfg keyconf;
	struct bound2 real_res;
	const char* game_name;
	f32 res_ratio_l, res_ratio_w;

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
	struct uni_vec ntt_ids;

	struct owo_tbl_ntt rast, tex, nomlw, intlw, xypos, zindex, text;

	/* TODO: Implement a table for graphics entity grouping */
};

#endif /* INC__OWO_MAINLOOP_H */
