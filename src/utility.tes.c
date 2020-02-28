/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2020 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#include <tes/battery.h>

#include <owo/init.h>
#include <owo/tables.h>
#include <qlibc/qlibc.h>
#include "mainloop.h"
#include "utility.h"

TES_OPEN( )
{
	UNI_OPTIONP( owo_state ) st;
	struct owo_init_opts opts;
	struct bound2 bounds;
	struct owo_raster rast;
	owo_ntt_t ntt[3];
	char ntt_s[9];

	/* test owo_ntt2str( ) */

	ntt[0] = 0xDEADBEEF;

	owo_ntt2str( ntt[0], ntt_s );

	TES_ASSERT_MEM_EQ( ntt_s, ":DEADBEEF", 9 );

	ntt[1] = owo_str2ntt( ntt_s );

	TES_ASSERT_EQ( ntt[1], 0xDEADBEEF );

	opts.win_title = NULL;
	st = owo_init( &opts );
	TES_ASSERT_TRUE( st.is );
	TES_ASSERT_NE( st.val, NULL );

	ntt[0] = owo_new_nttid( st.val );
	ntt[1] = owo_new_nttid( st.val );
	ntt[2] = owo_new_nttid( st.val );
	bounds.l = bounds.w = 200;

	owo_create_rect( 0xFF007F00, &bounds, &rast );
	owo_add_rast( st.val, ntt[0], rast );

	/* test owo_upd8_tex_cache( ) */

	TES_ASSERT_EQ( qhashtbl_size( st.val->tbl[OWO_TBL_TEX] ), 0 );
	owo_upd8_tex_cache( st.val );
	TES_ASSERT_EQ( qhashtbl_size( st.val->tbl[OWO_TBL_TEX] ), 1 );

	owo_del_rast( st.val, ntt[0] );

	TES_ASSERT_EQ( qhashtbl_size( st.val->tbl[OWO_TBL_TEX] ), 1 );
	owo_upd8_tex_cache( st.val );
	TES_ASSERT_EQ( qhashtbl_size( st.val->tbl[OWO_TBL_TEX] ), 0 );

	/* test owo_fix_zorder( ) */

	owo_add_zindex( st.val, ntt[0], 69420 );

	TES_ASSERT_EQ( qvector_size( st.val->zorder ), 0 );
	owo_fix_zorder( st.val );
	TES_ASSERT_EQ( qvector_size( st.val->zorder ), 1 );

	owo_add_zindex( st.val, ntt[1], 255 );
	owo_add_zindex( st.val, ntt[2], -1337 );

	TES_ASSERT_EQ( qvector_size( st.val->zorder ), 1 );
	owo_fix_zorder( st.val );
	TES_ASSERT_EQ( qhashtbl_size( st.val->tbl[OWO_TBL_ZINDEX] ), 3 );
	tes_println( "%lu .. ", qvector_size( st.val->zorder ) );
	TES_ASSERT_EQ( qvector_size( st.val->zorder ), 3 );

	{
		char actual[10], ntt_s[10];
		actual[9] = '\0';
		ntt_s[9] = '\0';

		memcpy( actual, qvector_getat( st.val->zorder, 0, 0 ), 9 );
		owo_ntt2str( ntt[2], ntt_s );
		TES_ASSERT_STR_EQ( ntt_s, actual );

		memcpy( actual, qvector_getat( st.val->zorder, 1, 0 ), 9 );
		owo_ntt2str( ntt[1], ntt_s );
		TES_ASSERT_STR_EQ( ntt_s, actual );

		memcpy( actual, qvector_getat( st.val->zorder, 2, 0 ), 9 );
		owo_ntt2str( ntt[0], ntt_s );
		TES_ASSERT_STR_EQ( ntt_s, actual );
	}
}
TES_CLOSE( );
