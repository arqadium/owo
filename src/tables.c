/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2020 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#include <owo/tables.h>

#include <limits.h>

#include <mt19937/random.h>
#include <tes/program.h>
#include <unilib/err.h>

#include "mainloop.h"

TES_STATIC owo_ntt_t gen_nttid( struct mt_prng* rng )
{
	owo_ntt_t ret;

	/* zero is the one invalid value for nttids, don’t return it */
	ret = mt_range_u32( rng, 1, UINT_MAX - 1 );

	return ret;
}

UNI_API owo_ntt_t owo_new_nttid( struct owo_state* s )
{
	owo_ntt_t ntt;
	struct mt_prng* rng;

	/* sanity check */
	ASSERT( s != NULL );

	/* using mersenne-t exactly need them when I’m compiling with TCC, so
	 * iwister 64-bit algorithm from libc++ */
	rng = mt_prng_init( );

	do
	{
		ntt = gen_nttid( rng );
	} while( owo_check_nttid( s, ntt ) );

	mt_prng_fini( rng );

	/* push the new member */
	qvector_addlast( s->ntt_ids, &ntt );

	return ntt;
}

UNI_API int owo_check_nttid( struct owo_state* s, owo_ntt_t ntt )
{
	ptri i, sz;

	/* sanity check */
	ASSERT( s != NULL );

	sz = qvector_size( s->ntt_ids );

	/* search! */
	for( i = 0; i < sz; ++i )
	{
		if( *( (owo_ntt_t*)qvector_getat( s->ntt_ids, i, 0 ) ) == ntt )
		{
			/* was found */
			return 1;
		}
	}

	/* wasn’t found */
	return 0;
}

UNI_API void owo_del_nttid( struct owo_state* s, owo_ntt_t ntt )
{
	ptri i, sz;

	/* sanity check */
	ASSERT( s != NULL );

	sz = qvector_size( s->ntt_ids );

	for( i = 0; i < sz; ++i )
	{
		/* search by nttid, remove it by emplacement if matched */
		if( *( (owo_ntt_t*)qvector_getat( s->ntt_ids, i, 0 ) ) == ntt )
		{
			qvector_removeat( s->ntt_ids, i );

			break;
		}
	}
}

#define IMPL_ADD( NAME, TYPE ) \
	UNI_API int owo_add_##NAME( \
	   struct owo_state* s, owo_ntt_t ntt, TYPE data ) \
	{ \
		char str[10]; \
		owo_ntt2str( ntt, str ); \
		str[9] = '\0'; \
		return !qhashtbl_put( \
		   s->NAME, (const char*)str, &data, sizeof( TYPE ) ); \
	} \
	struct _dummy

IMPL_ADD( rast, struct owo_raster );
IMPL_ADD( nomlw, struct bound2 );
IMPL_ADD( intlw, struct bound2 );
IMPL_ADD( xypos, struct point2 );
IMPL_ADD( zindex, s32 );
IMPL_ADD( text, const char* );

#define IMPL_GET( NAME, TYPE ) \
	UNI_API TYPE* owo_get_##NAME( \
	   struct owo_state* s, owo_ntt_t ntt, int newmem ) \
	{ \
		char str[10]; \
		owo_ntt2str( ntt, str ); \
		str[9] = '\0'; \
		return qhashtbl_get( s->NAME, (const char*)str, NULL, newmem != 0 ); \
	} \
	struct _dummy

IMPL_GET( rast, struct owo_raster );
IMPL_GET( nomlw, struct bound2 );
IMPL_GET( intlw, struct bound2 );
IMPL_GET( xypos, struct point2 );
IMPL_GET( zindex, s32 );
IMPL_GET( text, const char* );

#define IMPL_DEL( NAME ) \
	UNI_API int owo_del_##NAME( struct owo_state* s, owo_ntt_t ntt ) \
	{ \
		char str[10]; \
		owo_ntt2str( ntt, str ); \
		str[9] = '\0'; \
		return !qhashtbl_remove( s->NAME, (const char*)str ); \
	} \
	struct _dummy

IMPL_DEL( rast );
IMPL_DEL( nomlw );
IMPL_DEL( intlw );
IMPL_DEL( xypos );
IMPL_DEL( zindex );
IMPL_DEL( text );

#undef IMPL_ADD
#undef IMPL_DEL
