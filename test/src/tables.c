#include <tes/battery.h>

#include <owo/tables.h>

void tables_test( struct owo_state* s )
{
	owo_ntt_t ntt;

	ntt = owo_new_nttid( s );

	TES_ASSERT_NE( ntt, 0 );
	TES_ASSERT_TRUE( owo_check_nttid( s, ntt ) );

	owo_del_nttid( s, ntt );

	TES_ASSERT_FALSE( owo_check_nttid( s, ntt ) );
}
