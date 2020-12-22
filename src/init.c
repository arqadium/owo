/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2020 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#include <owo/init.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include <owo/options.h>
#include <owo/utility.h>
#include <uni/decl.h>
#include <uni/err.h>

#include "mainloop.h"

UNI_OPTIONP( owo_state ) owo_init( const struct owo_init_opts* opts )
{
	UNI_OPTIONP( owo_state ) state;
	int r;
	ptri i;

	state.is = 0;

	state.val = malloc( sizeof( struct owo_state ) );
	ASSERT_NOP( state.val != NULL, state );
	memset( state.val, 0, sizeof( struct owo_state ) );
	state.val->keyconf     = owo_default_keys;
	state.val->real_res    = opts->real_res.w == 0 ? owo_default_res : opts->real_res;
	state.val->res_ratio_l = 0.0f;
	state.val->res_ratio_w = 0.0f;
	state.val->game_name =
		opts->win_title == NULL ? "OwO" : opts->win_title;

	state.val->ntt_ids = qvector( 16,
		sizeof( owo_ntt_t ),
		QVECTOR_THREADSAFE | QVECTOR_RESIZE_DOUBLE );
	state.val->zorder  = qvector( 16,
                sizeof( s32 ),
                QVECTOR_THREADSAFE | QVECTOR_RESIZE_DOUBLE );

	for( i = 0; i < OWO_MAX_TBL; ++i )
	{
		state.val->tbl[i] = qhashtbl( 16, QHASHTBL_THREADSAFE );
	}

	/* set up SDL */
	r = SDL_Init( SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER );
	ASSERT_NOP( r >= 0, state );
	/* ASSERT_NOP( TTF_Init( ) >= 0, state ); */

	state.val->win = SDL_CreateWindow( state.val->game_name,
		0,
		0,
		state.val->real_res.l,
		state.val->real_res.w,
		SDL_WINDOW_ALLOW_HIGHDPI );

	ASSERT_NOP( state.val->win != NULL, state );

	state.val->ren = SDL_CreateRenderer(
		state.val->win, -1, SDL_RENDERER_ACCELERATED );

	if( state.val->ren == NULL )
	{
		/* Fall back to a software renderer */
		state.val->ren = SDL_CreateRenderer(
			state.val->win, -1, SDL_RENDERER_SOFTWARE );

		ASSERT_NOP( state.val->ren != NULL, state );
	}

	/* this is to give game programmers nominal units to work with,
	 * separating conceptually real asset sizes and screen resolutions, for
	 * lowest common denominator */
	state.val->res_ratio_l =
		(float)( state.val->real_res.l ) / OWO_NOM_RES_W;
	state.val->res_ratio_w =
		(float)( state.val->real_res.w ) / OWO_NOM_RES_L;

	/* default setting, SDL housekeeping */
	SDL_RenderSetLogicalSize(
		state.val->ren, state.val->real_res.l, state.val->real_res.w );

	SDL_SetRenderDrawColor( state.val->ren, 160, 160, 160, 255 );

	SDL_RenderClear( state.val->ren );

	/* event mgmt substruct */
	state.val->event_s.sem1 = SDL_CreateSemaphore( 1 );
	state.val->event_s.sem2 = SDL_CreateSemaphore( 1 );
	state.val->event_s.mut  = SDL_CreateMutex( );
	state.val->event_s.cb   = NULL;

	state.is = 1;
	return state;
}

void owo_fini( struct owo_state* s )
{
	ptri i;

	ASSERT_RET( s != NULL );

	owo_del_tex_cache( s );
	SDL_DestroyRenderer( s->ren );
	SDL_DestroyWindow( s->win );

	for( i = 0; i < OWO_MAX_TBL; ++i )
	{
		qhashtbl_free( s->tbl[i] );
	}

	qvector_free( s->ntt_ids );
	TTF_Quit( );
	SDL_Quit( );
	free( s );
}
