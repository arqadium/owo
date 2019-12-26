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
#include <unilib/err.h>
#include <unilib/decl.h>
#include <unilib/option.h>
#include <owo/mainloop.h>
#include <owo/options.h>

#define IMPL_ASSERT_NOP( x, o, file, line )  \
	do \
	{ \
		if( x ) \
		{ \
		} \
		else \
		{ \
			fprintf( stderr, \
			  "!!! Assert failed @ %s L%u: %s\n", \
			  file, \
			  line, \
			  #x ); \
			o.is = 0; \
			return (o); \
		} \
	} while( 0 )

#define ASSERT_NOP( x, o ) IMPL_ASSERT_NOP( (x), (o), __FILE__, __LINE__)

#define IMPL_ASSERT_SDLNOP( x, o, file, line )  \
	do \
	{ \
		if( x ) \
		{ \
		} \
		else \
		{ \
			fprintf( stderr, \
			  "SDL error @ %s L%u: %s\n", \
			  file, \
			  line, \
			  SDL_GetError( ) ); \
			(o).is = 0; \
			return (o); \
		} \
	} while( 0 )

#define ASSERT_SDLNOP( x, o ) IMPL_ASSERT_SDLNOP( (x), (o), __FILE__, __LINE__)

UNI_API UNI_OPTION(owo_state) owo_init( const struct owo_init_opts* opts )
{
	UNI_OPTION(owo_state) state;
	int r;
	SDL_Event init_ev;

	state.is = 0;
	state.val.win         = NULL;
	state.val.ren         = NULL;
	state.val.keyconf     = owo_default_keys;
	state.val.real_res.l  = owo_default_res.l;
	state.val.real_res.w  = owo_default_res.w;
	state.val.res_ratio_l = 0.0f;
	state.val.res_ratio_w = 0.0f;
	state.val.ntt_ids     = NULL;
	state.val.ntt_ids_sz  = 0;
	state.val.game_name   = opts->win_title == NULL ? "OwO" : opts->win_title;
#define INIT_TABLE( VAR ) \
	do \
	{ \
		state.val.VAR##_ntt_id = NULL; \
		state.val.VAR          = NULL; \
		state.val.VAR##_sz     = 0; \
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
	ASSERT_SDLNOP( r >= 0, state );
	ASSERT_NOP( TTF_Init( ) >= 0, state );

	state.val.win = SDL_CreateWindow( state.val.game_name,
	  0,
	  0,
	  state.val.real_res.l,
	  state.val.real_res.w,
	  SDL_WINDOW_ALLOW_HIGHDPI );

	ASSERT_SDLNOP( state.val.win != NULL, state );

	state.val.ren = SDL_CreateRenderer( state.val.win, -1, SDL_RENDERER_ACCELERATED );

	if( state.val.ren == NULL )
	{
		state.val.ren = SDL_CreateRenderer( state.val.win, -1, SDL_RENDERER_SOFTWARE );

		ASSERT_SDLNOP( state.val.ren != NULL, state );
	}

	/* this is to give game programmers nominal units to work with,
	 * separating conceptually real asset sizes and screen resolutions, for
	 * lowest common denominator */
	state.val.res_ratio_l = (float)( state.val.real_res.l ) / OWO_NOM_RES_L;
	state.val.res_ratio_w = (float)( state.val.real_res.w ) / OWO_NOM_RES_W;

	/* default setting, SDL housekeeping */
	SDL_RenderSetLogicalSize(
	  state.val.ren, state.val.real_res.l, state.val.real_res.w );

	SDL_SetRenderDrawColor( state.val.ren, 222, 222, 222, 255 );

	SDL_RenderClear( state.val.ren );

	state.is = 1;
	return state;

#if 0
	/* set up our initial event */
	init_ev.type       = SDL_USEREVENT;
	init_ev.user.code  = 1;
	init_ev.user.data1 = (void*)( &init_intro );
	init_ev.user.data2 = (void*)( &state );

	SDL_PushEvent( &init_ev );

	/* core game loop */
	while( !owo_mainloop( &state ) )
		;

	owo_del_tex_cache( &state );
	SDL_DestroyRenderer( state.ren );
	SDL_DestroyWindow( state.win );
	TTF_Quit( );
	SDL_Quit( );

	return 0;
#endif
}
