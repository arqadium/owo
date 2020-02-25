#include <tes/battery.h>

#include <owo/options.h>
#include <owo/tables.h>
#include <qlibc/qlibc.h>
#include <SDL2/SDL.h>
#include <unilib/shand.h>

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
	qvector_t* ntt_ids;
	qvector_t* zorder;

	qhashtbl_t* tbl[7];

	/* TODO: Implement a table for graphics entity grouping */
};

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

TES_OPEN( )
{
	struct owo_state state;
	ptri i;

	SDL_Init( SDL_INIT_TIMER | SDL_INIT_EVENTS );

	state.win = NULL;
	state.ren = NULL;
	state.keyconf = owo_default_keys;
	state.real_res = owo_default_res;
	state.game_name = "tables.c test suite";
	state.res_ratio_l = state.res_ratio_w = 1.0f;
	state.ntt_ids = qvector( 0, sizeof( owo_ntt_t ),
		QVECTOR_THREADSAFE | QVECTOR_RESIZE_DOUBLE );
	TES_EXPECT_NE( state.ntt_ids, NULL );
	state.zorder = qvector( 0, sizeof( s32 ),
		QVECTOR_THREADSAFE | QVECTOR_RESIZE_DOUBLE );
	TES_EXPECT_NE( state.ntt_ids, NULL );

	for(i = 0; i < OWO_MAX_TBL; ++i)
	{
		state.tbl[i] = qhashtbl( 0, QHASHTBL_THREADSAFE );
		TES_EXPECT_NE( state.tbl[i], NULL );
	}

	SDL_Quit( );
}
TES_CLOSE( );
