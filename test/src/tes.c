#include <tes/battery.h>

#include <owo/events.h>
#include <owo/init.h>
#include <owo/mainloop.h>
#include <owo/media.h>
#include <owo/tables.h>
#include <unilib/err.h>

owo_ntt_t bg_ntt;

void tes_pre( int ac, char* av[] ) {}

void tes_post( void ) {}

void init_basic( struct owo_state* s )
{
	struct owo_raster big;
	struct bound2 lw;
	int r, z;

	/* load black bg */
	lw.l = 8;
	lw.w = 8;

	bg_ntt = owo_new_nttid( s );
	TES_ASSERT_NE( bg_ntt, 0 );

	owo_create_rect( 0xFF000000, &lw, &big );

	r = owo_add_rast( s, bg_ntt, big );
	TES_ASSERT_EQ( r, 0 );

	r = owo_add_intlw( s, bg_ntt, lw );
	TES_ASSERT_EQ( r, 0 );

	lw.l = OWO_NOM_RES_L;
	lw.w = OWO_NOM_RES_W;
	r    = owo_add_nomlw( s, bg_ntt, lw );
	TES_ASSERT_EQ( r, 0 );

	z = 1;
	r = owo_add_zindex( s, bg_ntt, z );
	TES_ASSERT_EQ( r, 0 );

	owo_fix_zorder( s );
	owo_upd8_tex_cache( s );
}

int tes_tests( void )
{
	UNI_OPTIONP( owo_state ) s;
	int r;
	const struct owo_init_opts opts = {"OwO Test Suite"};

	s = owo_init( &opts );
	TES_ASSERT_TRUE( s.is );

	r = owo_event_push( init_basic, s.val, 0 );
	TES_ASSERT_GE( r, 0 );

	/* core game loop */
	while( !owo_mainloop( s.val ) )
		;

	owo_del_nttid( s.val, bg_ntt );

	return 0;
}
