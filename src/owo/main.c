/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#include <assert.h>
#include <stdio.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>

#include <owo/mainloop.h>
#include <owo/options.h>
#include <owo/scenes/intro.h>
#include <owo/scenes/title.h>
#include <unilib/err.h>

static const char* k_game_name = "Blast Trigger";

int main( int ac, char* av[] )
{
	struct game_state state;
	int r;
	SDL_Event init_ev;

	state.win         = NULL;
	state.ren         = NULL;
	state.keyconf     = k_default_keys;
	state.real_res.l  = k_default_res.l;
	state.real_res.w  = k_default_res.w;
	state.res_ratio_l = 0.0f;
	state.res_ratio_w = 0.0f;
	state.ntt_ids     = NULL;
	state.ntt_ids_sz  = 0;
	state.game_name   = k_game_name;
#define INIT_TABLE( VAR ) \
	do \
	{ \
		state.VAR##_ntt_id = NULL; \
		state.VAR          = NULL; \
		state.VAR##_sz     = 0; \
	} while( 0 )
	INIT_TABLE( rast );
	INIT_TABLE( vect );
	INIT_TABLE( tex );
	INIT_TABLE( nomlw );
	INIT_TABLE( intlw );
	INIT_TABLE( xypos );
	INIT_TABLE( zindex );
	INIT_TABLE( text );
#undef INIT_TABLE

	/* set up SDL */
	r = SDL_Init( SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER );
	ASSERT_SDLRET( r >= 0 );
	ASSERT_TTFRET( TTF_Init( ) >= 0 );

	state.win = SDL_CreateWindow( state.game_name,
	  0,
	  0,
	  state.real_res.l,
	  state.real_res.w,
	  SDL_WINDOW_ALLOW_HIGHDPI );

	ASSERT_SDLRET( state.win != NULL );

	state.ren = SDL_CreateRenderer( state.win, -1, SDL_RENDERER_ACCELERATED );

	if( state.ren == NULL )
	{
		state.ren = SDL_CreateRenderer( state.win, -1, SDL_RENDERER_SOFTWARE );

		ASSERT_SDLRET( state.ren != NULL );
	}

	/* this is to give game programmers nominal units to work with,
	 * separating conceptually real asset sizes and screen resolutions, for
	 * lowest common denominator */
	state.res_ratio_l = (float)( state.real_res.l ) / NOM_RES_L;
	state.res_ratio_w = (float)( state.real_res.w ) / NOM_RES_W;

	/* default setting, SDL housekeeping */
	SDL_RenderSetLogicalSize(
	  state.ren, state.real_res.l, state.real_res.w );

	SDL_SetRenderDrawColor( state.ren, 222, 222, 222, 255 );

	SDL_RenderClear( state.ren );

	/* set up our initial event */
	init_ev.type       = SDL_USEREVENT;
	init_ev.user.code  = 1;
	init_ev.user.data1 = (void*)( &init_intro );
	init_ev.user.data2 = (void*)( &state );

	SDL_PushEvent( &init_ev );

	/* core game loop */
	while( !mainloop( &state ) )
		;

	free_intro( &state );
	free_title( &state );
	del_texcache( &state );
	SDL_DestroyRenderer( state.ren );
	SDL_DestroyWindow( state.win );
	TTF_Quit( );
	SDL_Quit( );

	return 0;
};
