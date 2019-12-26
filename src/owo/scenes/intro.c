/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#include "intro.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

#include <owo/events.h>
#include <owo/mainloop.h>
#include <owo/media.h>
#include <owo/scenes/title.h>
#include <owo/tables.h>
#include <unilib/err.h>

static const char* logofile_path = "res/gfx/arqadium-logo.png";
unsigned arqlogo_ntt;

void free_intro( struct game_state* s )
{
	if( arqlogo_ntt != 0 )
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
	struct bound2 lw;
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
	lw.l   = big.l;
	lw.w   = big.w;
	propor = (float)( NOM_RES_L ) / (float)( lw.l );
	tbl_add_intlw( s, &lw, arqlogo_ntt );
	lw.l = NOM_RES_L;
	lw.w = big.w * propor;
	/* printf( "lw.l := %u\nlw.w := %u\n", lw.l, lw.w ); */
	tbl_add_nomlw( s, &lw, arqlogo_ntt );
	xy.x = 0;
	xy.y = ( NOM_RES_W / 2 ) - ( lw.w / 2 );
	tbl_add_xypos( s, &xy, arqlogo_ntt );

	int i = SDL_AddTimer( 4000, fire_init_title, (void*)( s ) );

	if( !i )
	{
		fprintf(
		  stderr, "Failed to add timer for ‘fire_init_title’!\n" );
	}
}

void fini_intro( struct game_state* s ) { tbl_del_rast( s, arqlogo_ntt ); }
