/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#include "intro.h"

/** =========================== INTRO SCREEN ================================ *
 * Game Intro Screens including logo, FMV, etc.
 *
 * FMV := full metal vasectomy
 */

#include <assert.h>
#include <stdio.h>
#include <stdbool.h>

#include <trig/mainloop.h>
#include <trig/err.h>
#include <trig/events.h>
#include <trig/media.h>
#include <trig/scenes/title.h>
#include <trig/tables.h>

static const char* logofile_path = "res/gfx/arqadium-logo.png";
unsigned arqlogo_ntt;

void free_intro( struct game_state* s )
{
	if(arqlogo_ntt != 0)
	{
		free_nttid( s, arqlogo_ntt );
		del_nttid( s, arqlogo_ntt );
	}
}

void fini_intro( struct game_state* );

TRIG_DECL_CALLBACK( init_title, fini_intro );

void init_intro( struct game_state* s )
{
	struct raster big;
	struct bound2 wh;
	struct point2 xy;
	float propor;
	int r;

	printf( "init_intro() fired\n" );

	r           = read_imgf( logofile_path, &big );
	arqlogo_ntt = new_nttid( s );
	ASSERT_RET( arqlogo_ntt != 0 );

	ASSERT_RET( r == 0 );
	tbl_add_rast( s, &big, arqlogo_ntt );
	upd8_texcache( s );
	wh.w = big.w;
	wh.h = big.h;
	propor = (float)(wh.h) / (float)(wh.w);
	printf( "w: %u - h: %u\n", wh.w, wh.h );
	tbl_add_intwh( s, &wh, arqlogo_ntt );
	wh.w = NOM_RES_W;
	wh.h = NOM_RES_H * propor * 2;
	printf( "w: %u - h: %u\n", wh.w, wh.h );
	tbl_add_nomwh( s, &wh, arqlogo_ntt );
	xy.x = 0;
	xy.y = (NOM_RES_H / 2) - (wh.h / 2);
	tbl_add_xypos( s, &xy, arqlogo_ntt );

	int i = SDL_AddTimer( 2500, fire_init_title, (void*)( s ) );

	if( !i )
	{
		fprintf(
		  stderr, "Failed to add timer for ‘fire_init_title’!\n" );
	}
}

void fini_intro( struct game_state* s ) { tbl_del_rast( s, arqlogo_ntt ); }
