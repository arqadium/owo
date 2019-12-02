/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#include "title.h"

#include <assert.h>
#include <stdio.h>

#include <trig/main.h>
#include <trig/media.h>

const char* title_logo_path = "res/gfx/test-gfx-big-16-9.png";
const char* system_font     = "res/ttf/MPLUS1p-Regular.ttf";

unsigned title_logo_ntt = 0;

void init_title( struct game_state* s )
{
	struct raster big;
	int r;

	r = read_imgf( title_logo_path, &big );
	title_logo_ntt = new_nttid( s );
	ASSERT_RET( title_logo_ntt != 0 );

	ASSERT_RET( r == 0 );
	tbl_add_rast( s, big, title_logo_ntt );
}

void init_title( struct game_state* s )
{
	gfx_t* game_logo;
	gfx_t* start_text;

	SDL_Color white = {255, 255, 255, 255}; // white
	SDL_Color black = {0, 0, 0, 255}; // black

	assert( s != NULL );

	printf( "Initialising title...\n" );

#if 0

	game_logo = malloc( sizeof( gfx_t ) );
	assert( game_logo != NULL );
	load_image_file( s, title_logo_path, game_logo );

	printf( "Game logo loaded\n" );

	SET_FULL_RECT( game_logo->dstrect );
	game_logo->dstrect.w = 640 / 4;
	game_logo->dstrect.h = 360 / 4;
	game_logo->dstrect.x = 0;
	game_logo->dstrect.y = 0;
	SET_EMPTY_RECT( game_logo->srcrect );

	register_gfx( s, game_logo );

	printf( "Game logo registered\n" );

#endif

	start_text = malloc( sizeof( gfx_t ) );
	assert( start_text != NULL );
	load_text( s, system_font, 12, "START", black, start_text );

	printf( "Start text loaded\n" );

	SET_FULL_RECT( start_text->dstrect );
	start_text->dstrect.w = 640;
	start_text->dstrect.h = 360;
	start_text->dstrect.x = 0;
	start_text->dstrect.y = 0;
	SET_EMPTY_RECT( start_text->srcrect );

	register_gfx( s, start_text );

	printf( "Start text registered\n" );
}
