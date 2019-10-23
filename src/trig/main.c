/*****************************************************************************\
 *                                                                           *
 *                               BLAST TRIGGER                               *
 *                                  A 2D RPG                                 *
 *                                                                           *
 *                    Copyright © Arqadium LLC (@arqadium).                  *
 *                                                                           *
\*****************************************************************************/

#include <assert.h>
#include <stdio.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_TTF.h>

#include <trig/main.h>
#include <trig/err.h>
#include <trig/options.h>
#include <trig/scenes/intro.h>

#define GAME_NAME "Blast Trigger"

/** ============================ F U N C T I O N ============================ *
 * TITLE:       Main
 * DESCRIPTION: Functions that instantiate the game
 */

int main( int ac, char* av[] )
{
	game_state_t state = {.game_name = GAME_NAME,
		.opts =
			{
				.key_config = default_keys,
				.game_res   = default_resolution,
			},
		.gfxs    = NULL,
		.gfxs_sz = 0};

	if( SDL_Init( SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER ) < 0 )
	{
		fprintf( stderr,
			"SDL could not initialize! SDL_Error: %s\n",
			SDL_GetError( ) );
	}

	if( TTF_Init( ) < 0 )
	{
		fprintf( stderr,
			"TTF could not initialize! TTF_Error: %s\n",
			TTF_GetError( ) );
	}

	state.window = SDL_CreateWindow( state.game_name,
		state.opts.game_res.x,
		state.opts.game_res.y,
		state.opts.game_res.w,
		state.opts.game_res.h,
		0 );

	if( state.window == NULL )
	{
		fprintf( stderr, "Could not create window: %s\n", SDL_GetError( ) );
		return 2;
	}
	else
	{
		fprintf( stderr, "Window successfully created!\n" );
	}

	const int imgFlags = IMG_INIT_JPG | IMG_INIT_PNG;

	if( !( IMG_Init( imgFlags ) & imgFlags ) )
	{
		fprintf( stderr,
			"SDL_image could not initialize! SDL_image Error: %s\n",
			IMG_GetError( ) );
		return 2;
	}

	state.renderer =
		SDL_CreateRenderer( state.window, -1, SDL_RENDERER_SOFTWARE );

	if( state.renderer == NULL )
	{
		fprintf( stderr, "Failed to create renderer: %s\n", SDL_GetError( ) );
		return 2;
	}

	SDL_RenderSetLogicalSize(
		state.renderer, state.opts.game_res.w, state.opts.game_res.h );

	SDL_SetRenderDrawColor( state.renderer, 222, 222, 222, 255 );

	SDL_RenderClear( state.renderer );

	SDL_Event init_ev;
	init_ev.type       = SDL_USEREVENT;
	init_ev.user.code  = 1;
	init_ev.user.data1 = (void*)( &init_intro );
	init_ev.user.data2 = (void*)( &state );

	SDL_PushEvent( &init_ev );

	for( ;; )
	{
		SDL_Event ev;
		int i, quit;

		quit = 0;

		while( SDL_PollEvent( &ev ) )
		{
			switch( ev.type )
			{
			case SDL_QUIT:
			case SDL_KEYDOWN:
			case SDL_MOUSEBUTTONDOWN:
				quit = 1;
				break;
			case SDL_USEREVENT:
				if( ev.user.code == 1 )
				{
					void ( *p )( void* ) = ev.user.data1;
					p( ev.user.data2 );
				}
			default:
				break;
			}
		}

		if( quit )
		{
			break;
		}

		SDL_RenderClear( state.renderer );

		for( i = 0; i < state.gfxs_sz; ++i )
		{
			SDL_Rect s, d;
			err_t e;
			float res_ratio_w, res_ratio_h;

			if( state.gfxs[i] == NULL )
			{
				continue;
			}
			res_ratio_w = state.opts.game_res.w / NOM_RES_W;
			res_ratio_h = state.opts.game_res.h / NOM_RES_H;

			s.x = state.gfxs[i]->srcrect.x;
			s.y = state.gfxs[i]->srcrect.y;
			s.w = state.gfxs[i]->srcrect.w;
			s.h = state.gfxs[i]->srcrect.h;

			d.x = state.gfxs[i]->dstrect.x * res_ratio_w;
			d.y = state.gfxs[i]->dstrect.y * res_ratio_h;
			d.w = state.gfxs[i]->dstrect.w * res_ratio_w;
			d.h = state.gfxs[i]->dstrect.h * res_ratio_h;

			SDL_RenderCopy( state.renderer, state.gfxs[i]->tex, &s, &d );
		}

		SDL_RenderPresent( state.renderer );

		SDL_Delay( 16 );
	}

	SDL_DestroyRenderer( state.renderer );
	SDL_DestroyWindow( state.window );
	IMG_Quit( );
	TTF_Quit( );
	SDL_Quit( );

	return 0;
};
