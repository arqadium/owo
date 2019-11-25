/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#include <assert.h>
#include <stdio.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>

#include <trig/mainloop.h>
#include <trig/err.h>
#include <trig/options.h>
#include <trig/scenes/intro.h>

static const char* k_game_name  = "Blast Trigger";
static const int k_sdlimg_flags = IMG_INIT_JPG | IMG_INIT_PNG;

/** ============================ F U N C T I O N ============================ *
 * TITLE:       Main
 * DESCRIPTION: Functions that instantiate the game
 */

int main( int ac, char* av[] )
{
	struct game_state state;
	int r;
	SDL_Event init_ev;

	state = {/* */ NULL,
	  /* */ NULL,
	  /* */ k_default_keys,
	  /* */ k_default_res,
	  /* */ k_game_name,
	  /* */ NULL,
	  /* */ NULL,
	  /* */ 0,
	  /* */ NULL,
	  /* */ NULL,
	  /* */ 0,
	  /* */ NULL,
	  /* */ NULL,
	  /* */ 0,
	  /* */ NULL,
	  /* */ NULL,
	  /* */ 0,
	  /* */ NULL,
	  /* */ NULL,
	  /* */ 0,
	  /* */ NULL,
	  /* */ NULL,
	  /* */ 0};

	r = SDL_Init( SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER );
	ASSERT_SDLRET( r < 0 );
	ASSERT_TTFRET( TTF_Init( ) < 0 );

	state.win = SDL_CreateWindow( state.game_name,
	  0, 0,
	  state.real_res.w,
	  state.real_res.h,
	  0 );

	ASSERT_SDLRET( state.win != NULL );
	ASSERT_IMGRET( IMG_Init( k_sdlimg_flags ) & k_sdlimg_flags );

	state.ren = SDL_CreateRenderer( state.win, -1, SDL_RENDERER_SOFTWARE );
	ASSERT_SDLRET( state.ren != NULL );

	state.res_ratio_w = (float)(state.real_res.w) / NOM_RES_W;
	state.res_ratio_h = (float)(state.real_res.h) / NOM_RES_H;
	
	SDL_RenderSetLogicalSize(
	  state.ren, state.real_res.w, state.real_res.h );

	SDL_SetRenderDrawColor( state.ren, 222, 222, 222, 255 );

	SDL_RenderClear( state.ren );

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

			SDL_RenderCopy(
			  state.renderer, state.gfxs[i]->tex, &s, &d );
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
