/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2021 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC__OWO_MAINLOOP_H
#define INC__OWO_MAINLOOP_H

#include <owo/mainloop.h>

#include <unistd.h>

#include <qlibc/qlibc.h>
#include <SDL2/SDL.h>
#include <owo/events.h>
#include <owo/options.h>
#include <owo/tables.h>
#include <uni/types/float.h>

enum /* owo_tbl */
{
	OWO_TBL_RAST = 0,
	OWO_TBL_INTLW,
	OWO_TBL_NOMLW,
	OWO_TBL_XYPOS,
	OWO_TBL_ZINDEX,
	OWO_TBL_TEXT,
	OWO_TBL_TEX,
	OWO_MAX_TBL
};

struct event_state
{
	SDL_sem * sem1;
	SDL_sem * sem2;
	SDL_mutex * mut;
	PFN_event_cb cb;

	SDL_Event e;
};

struct owo_state
{
	SDL_Window * win;
	SDL_Renderer * ren;

	struct event_state event_s;

	struct owo_keycfg keyconf;
	struct bound2 real_res;
	const char * game_name;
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
	qvector_t * ntt_ids;
	qvector_t * zorder;

	qhashtbl_t * tbl[OWO_MAX_TBL];

	/* TODO: Implement a table for graphics entity grouping */
};

#endif /* INC__OWO_MAINLOOP_H */
