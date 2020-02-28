/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2020 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#include <owo/tables.h>

#include <limits.h>

#include <mt19937/random.h>
#include <owo/utility.h>
#include <tes/program.h>
#include <unilib/err.h>

#include "mainloop.h"
#include "utility.h"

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

	/* using mersenne-t exactly need them when I’m compiling with TCC, so
	 * iwister 64-bit algorithm from libc++ */
	rng = mt_prng_init( );

	do
	{
		ntt = gen_nttid( rng );
	} while( owo_check_nttid( s, ntt ) );

	mt_prng_fini( rng );

	/* push the new member */
	qvector_lock( s->ntt_ids );
	qvector_addlast( s->ntt_ids, &ntt );
	qvector_unlock( s->ntt_ids );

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

#define IMPL_ADD( NAME, FIELD, TYPE ) \
	UNI_API int owo_add_##NAME( \
	   struct owo_state* s, owo_ntt_t ntt, TYPE data ) \
	{ \
		char str[10]; int r; \
		owo_ntt2str( ntt, str ); \
		str[9] = '\0'; \
		qhashtbl_lock( s->FIELD ); \
		r = !qhashtbl_put( \
		   s->FIELD, (const char*)str, &data, sizeof( TYPE ) ); \
		qhashtbl_unlock( s->FIELD ); \
		return r; \
	} \
	struct _dummy

IMPL_ADD( rast, tbl[OWO_TBL_RAST], struct owo_raster );
IMPL_ADD( intlw, tbl[OWO_TBL_INTLW], struct bound2 );
IMPL_ADD( nomlw, tbl[OWO_TBL_NOMLW], struct bound2 );
IMPL_ADD( xypos, tbl[OWO_TBL_XYPOS], struct point2 );
IMPL_ADD( zindex, tbl[OWO_TBL_ZINDEX], s32 );
IMPL_ADD( text, tbl[OWO_TBL_TEXT], const char* );

#define IMPL_GET( NAME, FIELD, TYPE ) \
	UNI_API TYPE* owo_get_##NAME( \
	   struct owo_state* s, owo_ntt_t ntt, int newmem ) \
	{ \
		char str[10]; TYPE* r; \
		owo_ntt2str( ntt, str ); \
		str[9] = '\0'; \
		qhashtbl_lock( s->FIELD ); \
		r = qhashtbl_get( s->FIELD, (const char*)str, NULL, newmem != 0 ); \
		qhashtbl_unlock( s->FIELD ); \
		return r; \
	} \
	struct _dummy

IMPL_GET( rast, tbl[OWO_TBL_RAST], struct owo_raster );
IMPL_GET( intlw, tbl[OWO_TBL_INTLW], struct bound2 );
IMPL_GET( nomlw, tbl[OWO_TBL_NOMLW], struct bound2 );
IMPL_GET( xypos, tbl[OWO_TBL_XYPOS], struct point2 );
IMPL_GET( zindex, tbl[OWO_TBL_ZINDEX], s32 );
IMPL_GET( text, tbl[OWO_TBL_TEXT], const char* );

#define IMPL_DEL( NAME, FIELD ) \
	UNI_API int owo_del_##NAME( struct owo_state* s, owo_ntt_t ntt ) \
	{ \
		char str[10]; int r; \
		owo_ntt2str( ntt, str ); \
		str[9] = '\0'; \
		qhashtbl_lock( s->FIELD ); \
		r = !qhashtbl_remove( s->FIELD, (const char*)str ); \
		qhashtbl_unlock( s->FIELD ); \
		return r; \
	} \
	struct _dummy

IMPL_DEL( rast, tbl[OWO_TBL_RAST] );
IMPL_DEL( intlw, tbl[OWO_TBL_INTLW] );
IMPL_DEL( nomlw, tbl[OWO_TBL_NOMLW] );
IMPL_DEL( xypos, tbl[OWO_TBL_XYPOS] );
IMPL_DEL( zindex, tbl[OWO_TBL_ZINDEX] );
IMPL_DEL( text, tbl[OWO_TBL_TEXT] );

#undef IMPL_ADD
#undef IMPL_GET
#undef IMPL_DEL
