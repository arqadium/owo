/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#include "title.h"

#include <assert.h>
#include <stdio.h>

#include <trig/err.h>
#include <trig/media.h>
#include <trig/tables.h>

static const char* tilogo_path = "res/gfx/test-gfx-big-16-9.png";
static const char* system_font = "res/ttf/MPLUS1p-Regular.ttf";

static unsigned tilogo_ntt = 0;

void free_title( struct game_state* s )
{
	if(tilogo_ntt != 0)
	{
		free_nttid( s, tilogo_ntt );
		del_nttid( s, tilogo_ntt );
	}
}

void init_title( struct game_state* s )
{
	struct raster big;
	struct bound2 wh;
	struct point2 xy;
	int r;

	printf( "init_title() fired\n" );

	r          = read_imgf( tilogo_path, &big );
	tilogo_ntt = new_nttid( s );
	ASSERT_RET( tilogo_ntt != 0 );

	ASSERT_RET( r == 0 );
	tbl_add_rast( s, &big, tilogo_ntt );
	upd8_texcache( s );
	wh.w = big.w;
	wh.h = big.h;
	tbl_add_intwh( s, &wh, tilogo_ntt );
	wh.w = NOM_RES_W;
	wh.h = NOM_RES_H;
	tbl_add_nomwh( s, &wh, tilogo_ntt );
	xy.x = xy.y = 0;
	tbl_add_xypos( s, &xy, tilogo_ntt );
}
