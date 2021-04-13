/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2021 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#include <tes/battery.h>

#include <stddef.h>
#include <stdlib.h>

#include <owo/mainloop.h>
#include <owo/options.h>
#include <owo/tables.h>
#include <qlibc/qlibc.h>
#include <SDL2/SDL.h>
#include <uni/types/int.h>
#include <uni/types/float.h>

#include "utility.h"

struct owo_state
{
	SDL_Window* win;
	SDL_Renderer* ren;

	struct owo_keycfg keyconf;
	struct bound2 real_res;
	const char* game_name;
	f32 res_ratio_l, res_ratio_w;

	/* *** entity data ***
	 * this is a relational-style table series containing all graphics
	 * entity data, both raster and vector. everything is keyed by
	 * *_ntt_id. some fields are marked [cache] and are used and maintained
	 * by the engine loop internally, not meant to be addressed by the user
	 * directly.
	 *
	 * defaults when no data is present:
	 *   rast, vect: no image, not rendered
	 *   nomlw: internal width/height used instead
	 *   intlw: no size data, not rendered (does NOT borrow nomlw)
	 *   xypos: (0, 0)
	 *   zindex: undefined, may be rendered in any order
	 */

	/* used ntt IDs */
	qvector_t* ntt_ids;
	qvector_t* zorder;

	qhashtbl_t* tbl[7];

	/* TODO: Implement a table for graphics entity grouping */
};

enum /* owo_tbl */
{
	OWO_TBL_RAST = 0,
	OWO_TBL_INTLW,
	OWO_TBL_NOMLW,
	OWO_TBL_XYPOS,
	OWO_TBL_ZINDEX,
	OWO_TBL_TEXT,
	OWO_TBL_TEX,
	OWO_MAX_TBL
};

static void create_rect( u32 col, struct bound2* lw, struct owo_raster* ret )
{
	ret->data = malloc( sizeof( u32 ) * lw->l * lw->w );

	ret->l = lw->l;
	ret->w = lw->w;

	{
		unsigned i;
		unsigned* d;
		const u32 sz = lw->l * lw->w;

		d = (u32*)( ret->data );

		for( i = 0; i < sz; d[i++] = col )
			;
	}
}

TES_OPEN( );

struct owo_state state;
ptri i;

SDL_Init( SDL_INIT_TIMER | SDL_INIT_VIDEO );

state.win = SDL_CreateWindow( "TES:tables",
	SDL_WINDOWPOS_CENTERED,
	SDL_WINDOWPOS_CENTERED,
	640,
	360,
	SDL_WINDOW_ALLOW_HIGHDPI );
TES_ASSERT_NE( state.win, NULL );
state.ren = SDL_CreateRenderer( state.win, 0, SDL_RENDERER_ACCELERATED );
TES_ASSERT_NE( state.ren, NULL );
state.keyconf     = owo_default_keys;
state.real_res    = owo_default_res;
state.game_name   = "tables.c test suite";
state.res_ratio_l = state.res_ratio_w = 1.0f;
state.ntt_ids                         = qvector(
        0, sizeof( owo_ntt_t ), QVECTOR_THREADSAFE | QVECTOR_RESIZE_DOUBLE );
TES_ASSERT_NE( state.ntt_ids, NULL );
state.zorder = qvector(
	0, sizeof( s32 ), QVECTOR_THREADSAFE | QVECTOR_RESIZE_DOUBLE );
TES_ASSERT_NE( state.ntt_ids, NULL );

for( i = 0; i < OWO_MAX_TBL; ++i )
{
	state.tbl[i] = qhashtbl( 0, QHASHTBL_THREADSAFE );
	TES_EXPECT_NE( state.tbl[i], NULL );
}

/* owo_new_nttid, owo_check_nttid, owo_del_nttid */
{
	owo_ntt_t ntt;
	/* properties of the qvector for nttids */
	ptri v_sz, v_sz2, i;
	int our_ntt_stored;

	v_sz = qvector_size( state.ntt_ids );

	/* moment of truth */
	ntt = owo_new_nttid( &state );

	v_sz2 = qvector_size( state.ntt_ids );
	TES_ASSERT_EQ( v_sz2, v_sz + 1 );

	our_ntt_stored = 0;

	for( i = 0; i < v_sz2; ++i )
	{
		owo_ntt_t n;

		n = *( (owo_ntt_t*)qvector_getat( state.ntt_ids, i, 0 ) );

		/* NOTE: owo_new_nttid( ) does not guarantee order of placement
		 */
		if( n == ntt )
		{
			our_ntt_stored = 1;
		}
	}

	TES_ASSERT_NE( our_ntt_stored, 0 );

	/* moment of truth 2 */
	our_ntt_stored = owo_check_nttid( &state, ntt );
	TES_ASSERT_NE( our_ntt_stored, 0 );

	/* moment of truth 3 */
	owo_del_nttid( &state, ntt );

	v_sz = qvector_size( state.ntt_ids );
	TES_ASSERT_EQ( v_sz, v_sz2 - 1 );

	for( i = 0; i < v_sz; ++i )
	{
		owo_ntt_t n;

		n = *( (owo_ntt_t*)qvector_getat( state.ntt_ids, i, 0 ) );

		/* the nttid should NOT be present */
		TES_ASSERT_NE( n, ntt );
	}
}

/* owo_add_rast, owo_get_rast, owo_del_rast */
{
	owo_ntt_t ntt;
	char ntt_s[10];
	struct owo_raster rast, *rast2;
	struct bound2 lw;
	ptri i, pix_ct, sz, sz2;
	int pix_match, rast_found;
	qhashtbl_obj_t obj;

	memset( &rast, 0, sizeof( struct owo_raster ) );

	ntt = owo_new_nttid( &state );
	TES_ASSERT_NE( ntt, 0 );
	owo_ntt2str( ntt, ntt_s );
	ntt_s[9] = '\0';

	lw.l = lw.w = 10;

#define PIXEL_RGBA32 0xFF007F00

	/* moment of truth */
	create_rect( PIXEL_RGBA32, &lw, &rast );
	TES_ASSERT_EQ( rast.l, lw.l );
	TES_ASSERT_EQ( rast.w, lw.w );
	TES_ASSERT_NE( rast.data, NULL );

	pix_ct    = rast.l * rast.w;
	pix_match = 1;

	for( i = 0; i < pix_ct; ++i )
	{
		if( ( (u32*)rast.data )[i] != PIXEL_RGBA32 )
		{
			pix_match = 0;

			break;
		}
	}

#undef PIXEL_RGBA32

	TES_ASSERT_EQ( pix_match, 1 );

	sz = qhashtbl_size( state.tbl[OWO_TBL_RAST] );

	owo_add_rast( &state, ntt, rast );

	sz2 = qhashtbl_size( state.tbl[OWO_TBL_RAST] );
	TES_ASSERT_EQ( sz2, sz + 1 );

	memset( &obj, 0, sizeof( qhashtbl_obj_t ) );
	rast_found = 0;

	while( qhashtbl_getnext( state.tbl[OWO_TBL_RAST], &obj, 0 ) )
	{
		if( !strcmp( obj.name, ntt_s ) )
		{
			rast_found = 1;

			break;
		}
	}

	TES_ASSERT_TRUE( rast_found );

	/* moment of truth 2 */
	rast2 = owo_get_rast( &state, ntt, 0 );

	TES_ASSERT_NE( rast2, NULL );
	TES_ASSERT_EQ( rast2->l, rast.l );
	TES_ASSERT_EQ( rast2->w, rast.w );

	for( i = 0; i < pix_ct; ++i )
	{
		u32 pix_a, pix_b;

		pix_a = ( (u32*)rast.data )[i];
		pix_b = ( (u32*)rast2->data )[i];

		TES_ASSERT_EQ( pix_a, pix_b );
	}

	/* moment of truth 3 */
	sz = qhashtbl_size( state.tbl[OWO_TBL_RAST] );

	owo_del_rast( &state, ntt );

	sz2 = qhashtbl_size( state.tbl[OWO_TBL_RAST] );
	TES_ASSERT_EQ( sz2, sz - 1 );

	memset( &obj, 0, sizeof( qhashtbl_obj_t ) );
	rast_found = 0;

	while( qhashtbl_getnext( state.tbl[OWO_TBL_RAST], &obj, 0 ) )
	{
		if( !strcmp( obj.name, ntt_s ) )
		{
			rast_found = 1;

			break;
		}
	}

	TES_ASSERT_FALSE( rast_found );

	owo_del_nttid( &state, ntt );
}

/* owo_add_intlw, owo_get_intlw, owo_del_intlw */
{
	owo_ntt_t ntt;
	char ntt_s[10];
	struct bound2 intlw, nomlw, *lw;
	qhashtbl_obj_t obj;
	int lw_found;

	ntt = owo_new_nttid( &state );
	TES_ASSERT_NE( ntt, 0 );
	owo_ntt2str( ntt, ntt_s );
	ntt_s[9] = '\0';

	intlw.l = nomlw.l = 200;
	intlw.w = nomlw.w = 100;

	/* moment of truth */
	owo_add_intlw( &state, ntt, intlw );

	memset( &obj, 0, sizeof( obj ) );
	lw_found = 0;

	while( qhashtbl_getnext( state.tbl[OWO_TBL_INTLW], &obj, 0 ) )
	{
		if( !strcmp( obj.name, ntt_s ) )
		{
			lw_found = 1;

			break;
		}
	}

	TES_ASSERT_TRUE( lw_found );

	/* moment of truth 2 */
	owo_add_nomlw( &state, ntt, nomlw );

	memset( &obj, 0, sizeof( obj ) );
	lw_found = 0;

	while( qhashtbl_getnext( state.tbl[OWO_TBL_NOMLW], &obj, 0 ) )
	{
		if( !strcmp( obj.name, ntt_s ) )
		{
			lw_found = 1;

			break;
		}
	}

	TES_ASSERT_TRUE( lw_found );

	/* moment of truth 3 */
	lw = owo_get_intlw( &state, ntt, 0 );
	TES_ASSERT_NE( lw, NULL );
	TES_ASSERT_EQ( lw->l, intlw.l );
	TES_ASSERT_EQ( lw->w, intlw.w );

	/* moment of truth 4 */
	lw = owo_get_nomlw( &state, ntt, 0 );
	TES_ASSERT_NE( lw, NULL );
	TES_ASSERT_EQ( lw->l, nomlw.l );
	TES_ASSERT_EQ( lw->w, nomlw.w );

	/* moment of truth 5 */
	owo_del_intlw( &state, ntt );

	memset( &obj, 0, sizeof( obj ) );
	lw_found = 0;

	while( qhashtbl_getnext( state.tbl[OWO_TBL_INTLW], &obj, 0 ) )
	{
		if( !strcmp( obj.name, ntt_s ) )
		{
			lw_found = 1;

			break;
		}
	}

	TES_ASSERT_FALSE( lw_found );

	/* moment of truth 6 */
	owo_del_nomlw( &state, ntt );

	memset( &obj, 0, sizeof( obj ) );
	lw_found = 0;

	while( qhashtbl_getnext( state.tbl[OWO_TBL_NOMLW], &obj, 0 ) )
	{
		if( !strcmp( obj.name, ntt_s ) )
		{
			lw_found = 1;

			break;
		}
	}

	TES_ASSERT_FALSE( lw_found );
}

/* owo_add_xypos, owo_get_xypos, owo_del_xypos */
{
	owo_ntt_t ntt;
	char ntt_s[10];
	struct point2 xypos, *xy;
	qhashtbl_obj_t obj;
	int xy_found;

	ntt = owo_new_nttid( &state );
	TES_ASSERT_NE( ntt, 0 );
	owo_ntt2str( ntt, ntt_s );
	ntt_s[9] = '\0';

	xypos.x = 69;
	xypos.y = 420;

	/* moment of truth */
	owo_add_xypos( &state, ntt, xypos );

	memset( &obj, 0, sizeof( obj ) );
	xy_found = 0;

	while( qhashtbl_getnext( state.tbl[OWO_TBL_XYPOS], &obj, 0 ) )
	{
		if( !strcmp( obj.name, ntt_s ) )
		{
			xy_found = 1;

			TES_ASSERT_EQ(
				( (struct point2*)obj.data )->x, xypos.x );
			TES_ASSERT_EQ(
				( (struct point2*)obj.data )->y, xypos.y );

			break;
		}
	}

	TES_ASSERT_TRUE( xy_found );

	/* moment of truth 2 */
	xy = owo_get_xypos( &state, ntt, 0 );
	TES_ASSERT_NE( xy, NULL );
	TES_ASSERT_EQ( xypos.x, xy->x );
	TES_ASSERT_EQ( xypos.y, xy->y );

	/* moment of truth 3 */
	owo_del_xypos( &state, ntt );

	memset( &obj, 0, sizeof( obj ) );
	xy_found = 0;

	while( qhashtbl_getnext( state.tbl[OWO_TBL_XYPOS], &obj, 0 ) )
	{
		if( !strcmp( obj.name, ntt_s ) )
		{
			xy_found = 1;

			break;
		}
	}

	TES_ASSERT_FALSE( xy_found );

	owo_del_nttid( &state, ntt );
}

/* owo_add_zindex, owo_get_zindex, owo_del_zindex */
{
	owo_ntt_t ntt;
	char ntt_s[10];
	s32 zindex, *z;
	qhashtbl_obj_t obj;
	int z_found;

	ntt = owo_new_nttid( &state );
	TES_ASSERT_NE( ntt, 0 );
	owo_ntt2str( ntt, ntt_s );
	ntt_s[9] = '\0';

	zindex = -1337;

	/* moment of truth */
	owo_add_zindex( &state, ntt, zindex );

	memset( &obj, 0, sizeof( obj ) );
	z_found = 0;

	while( qhashtbl_getnext( state.tbl[OWO_TBL_ZINDEX], &obj, 0 ) )
	{
		if( !strcmp( obj.name, ntt_s ) )
		{
			z_found = 1;

			TES_ASSERT_EQ( *( (s32*)obj.data ), zindex );

			break;
		}
	}

	TES_ASSERT_TRUE( z_found );

	/* moment of truth 2 */
	z = owo_get_zindex( &state, ntt, 0 );
	TES_ASSERT_NE( z, NULL );
	TES_ASSERT_EQ( zindex, *z );
	TES_ASSERT_EQ( zindex, *z );

	/* moment of truth 3 */
	owo_del_zindex( &state, ntt );

	memset( &obj, 0, sizeof( obj ) );
	z_found = 0;

	while( qhashtbl_getnext( state.tbl[OWO_TBL_XYPOS], &obj, 0 ) )
	{
		if( !strcmp( obj.name, ntt_s ) )
		{
			z_found = 1;

			break;
		}
	}

	TES_ASSERT_FALSE( z_found );

	owo_del_nttid( &state, ntt );
}

{
	owo_ntt_t ntt;
	char ntt_s[10];
	const char *text, **t;
	int t_found;
	qhashtbl_obj_t obj;

	ntt = owo_new_nttid( &state );
	TES_ASSERT_NE( ntt, 0 );
	owo_ntt2str( ntt, ntt_s );
	ntt_s[9] = '\0';

	text = "blaaaaa";

	/* moment of truth */
	owo_add_text( &state, ntt, text );

	memset( &obj, 0, sizeof( obj ) );
	t_found = 0;

	while( qhashtbl_getnext( state.tbl[OWO_TBL_TEXT], &obj, 0 ) )
	{
		if( !strcmp( obj.name, ntt_s ) )
		{
			t_found = 1;

			TES_ASSERT_EQ( *( (const char**)obj.data ), text );
			TES_ASSERT_STR_EQ( *( (const char**)obj.data ), text );

			break;
		}
	}

	TES_ASSERT_TRUE( t_found );

	/* moment of truth 2 */
	t = owo_get_text( &state, ntt, 0 );
	TES_ASSERT_NE( t, NULL );
	TES_ASSERT_STR_EQ( text, *t );
	TES_ASSERT_STR_EQ( text, *t );

	/* moment of truth 3 */
	owo_del_text( &state, ntt );

	memset( &obj, 0, sizeof( obj ) );
	t_found = 0;

	while( qhashtbl_getnext( state.tbl[OWO_TBL_TEXT], &obj, 0 ) )
	{
		if( !strcmp( obj.name, ntt_s ) )
		{
			t_found = 1;

			break;
		}
	}

	TES_ASSERT_FALSE( t_found );

	owo_del_nttid( &state, ntt );
}

qvector_free( state.ntt_ids );
state.ntt_ids = NULL;
qvector_free( state.zorder );
state.zorder = NULL;

for( i = 0; i < OWO_MAX_TBL; ++i )
{
	qhashtbl_free( state.tbl[i] );
	state.tbl[i] = NULL;
}

SDL_DestroyRenderer( state.ren );
SDL_DestroyWindow( state.win );
SDL_Quit( );

TES_CLOSE( );
