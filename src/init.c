/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#include <owo/init.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include <owo/options.h>
#include <unilib/decl.h>
#include <unilib/err.h>
#include <unilib/option.h>

#include "mainloop.h"

UNI_API UNI_OPTIONP( owo_state ) owo_init( const struct owo_init_opts* opts )
{
	UNI_OPTIONP( owo_state ) state;
	int r;

	state.is = 0;

	state.val = malloc( sizeof( struct owo_state ) );
	ASSERT_NOP( state.val != NULL, state );
	state.val->win         = NULL;
	state.val->ren         = NULL;
	state.val->keyconf     = owo_default_keys;
	state.val->real_res    = owo_default_res;
	state.val->res_ratio_l = 0.0f;
	state.val->res_ratio_w = 0.0f;
	state.val->ntt_ids     = uni_vec_init( sizeof( owo_ntt_t ), 16 );
	state.val->game_name   = opts->win_title == NULL ? "OwO" : opts->win_title;
	state.val->rast        = owo_tbl_ntt_init( sizeof( struct owo_raster ), 0 );
	state.val->tex         = owo_tbl_ntt_init( sizeof( SDL_Texture* ), 0 );
	state.val->nomlw       = owo_tbl_ntt_init( sizeof( struct bound2 ), 0 );
	state.val->intlw       = owo_tbl_ntt_init( sizeof( struct bound2 ), 0 );
	state.val->xypos       = owo_tbl_ntt_init( sizeof( struct point2 ), 0 );
	state.val->zindex      = owo_tbl_ntt_init( sizeof( s32 ), 0 );
	state.val->text        = owo_tbl_ntt_init( sizeof( char* ), 0 );

	/* set up SDL */
	r = SDL_Init( SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER );
	ASSERT_SDLNOP( r >= 0, state );
	ASSERT_NOP( TTF_Init( ) >= 0, state );

	state.val->win = SDL_CreateWindow( state.val->game_name,
	   0,
	   0,
	   state.val->real_res.l,
	   state.val->real_res.w,
	   SDL_WINDOW_ALLOW_HIGHDPI );

	ASSERT_SDLNOP( state.val->win != NULL, state );

	state.val->ren =
	   SDL_CreateRenderer( state.val->win, -1, SDL_RENDERER_ACCELERATED );

	if( state.val->ren == NULL )
	{
		/* Fall back to a software renderer */
		state.val->ren =
		   SDL_CreateRenderer( state.val->win, -1, SDL_RENDERER_SOFTWARE );

		ASSERT_SDLNOP( state.val->ren != NULL, state );
	}

	/* this is to give game programmers nominal units to work with,
	 * separating conceptually real asset sizes and screen resolutions, for
	 * lowest common denominator */
	state.val->res_ratio_l = (float)( state.val->real_res.l ) / OWO_NOM_RES_W;
	state.val->res_ratio_w = (float)( state.val->real_res.w ) / OWO_NOM_RES_L;

	/* default setting, SDL housekeeping */
	SDL_RenderSetLogicalSize(
	   state.val->ren, state.val->real_res.l, state.val->real_res.w );

	SDL_SetRenderDrawColor( state.val->ren, 222, 222, 222, 255 );

	SDL_RenderClear( state.val->ren );

	state.is = 1;
	return state;
}

UNI_API void owo_fini( struct owo_state* s )
{
	ASSERT_RET( s != NULL );
	owo_del_tex_cache( s );
	SDL_DestroyRenderer( s->ren );
	SDL_DestroyWindow( s->win );
	TTF_Quit( );
	SDL_Quit( );
	free( s );
}
