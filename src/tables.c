/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#include <owo/tables.h>

#include <limits.h>

#include <mt19937/random.h>
#include <unilib/err.h>

#include "mainloop.h"

UNI_API unsigned owo_new_nttid( struct owo_state* s )
{
	unsigned ntt, i;
	unsigned* ntt_ids;
	struct mt_prng* rng;

	if( s == NULL )
	{
		return 0;
	}

	rng     = mt_prng_init( );
	ntt_ids = s->ntt_ids_sz == 0 ? NULL : s->ntt_ids;

	/* get a random entity ID that’s not in use */
	for( ntt = mt_range_u32( rng, 1, UINT_MAX - 1 ); owo_check_nttid( s, ntt );
	     ntt = mt_range_u32( rng, 1, UINT_MAX - 1 ) )
		;

	/* scan the array for any holes before doing a realloc() */
	for( i = 0; i < s->ntt_ids_sz; ++i )
	{
		if( s->ntt_ids[i] == 0 )
		{
			s->ntt_ids[i] = ntt;

			return ntt;
		}
	}

	/* no free space, so allocate space for the new ID */
	ntt_ids = realloc( ntt_ids, sizeof( unsigned ) * ( s->ntt_ids_sz + 1 ) );
	ASSERT( ntt_ids != NULL );

	ntt_ids[s->ntt_ids_sz] = ntt;
	s->ntt_ids             = ntt_ids;
	s->ntt_ids_sz++;

	return ntt;
}

UNI_API int owo_check_nttid( struct owo_state* s, unsigned ntt )
{
	unsigned i;

	ASSERT( s != NULL );

	if( s->ntt_ids == NULL )
	{
		return 0;
	}

	for( i = 0; i < s->ntt_ids_sz; ++i )
	{
		if( s->ntt_ids[i] == ntt )
		{
			return 1;
		}
	}

	return 0;
}

UNI_API void owo_del_nttid( struct owo_state* s, unsigned ntt )
{
	unsigned i;

	ASSERT( s != NULL );

	if( s->ntt_ids == NULL )
	{
		return;
	}

	for( i = 0; i < s->ntt_ids_sz; ++i )
	{
		if( s->ntt_ids[i] == ntt )
		{
			s->ntt_ids[i] = 0;

			break;
		}
	}
}

UNI_API void owo_free_nttid( struct owo_state* s, unsigned ntt )
{
	owo_tbl_del_rast( s, ntt );
#if 0
	tbl_del_vect( s, ntt );
#endif
	owo_tbl_del_nomlw( s, ntt );
	owo_tbl_del_intlw( s, ntt );
	owo_tbl_del_xypos( s, ntt );
	owo_tbl_del_zindex( s, ntt );
	owo_tbl_del_text( s, ntt );
}

#define IMPL_TBL_ADD( NAME, STRUCT ) \
	UNI_API int owo_tbl_add_##NAME( \
	   struct owo_state* s, STRUCT* v, unsigned ntt ) \
	{ \
		unsigned i; \
		ASSERT( v != NULL ); \
		ASSERT( s != NULL ); \
		/* make sure the ntt ID isn’t already used */ \
		for( i = 0; i < s->NAME##_sz; ++i ) \
		{ \
			if( s->NAME##_ntt_id[i] == ntt ) \
			{ \
				return 0; \
			} \
		} \
		/* find a hole before reallocating */ \
		for( i = 0; i < s->NAME##_sz; ++i ) \
		{ \
			if( s->NAME##_ntt_id[i] == 0 ) \
			{ \
				STRUCT* ptr; \
				s->NAME##_ntt_id[i] = ntt; \
				ptr                 = malloc( sizeof( STRUCT ) ); \
				ASSERT( ptr != NULL ); \
				memcpy( ptr, v, sizeof( STRUCT ) ); \
				s->NAME[i] = ptr; \
				return 0; \
			} \
		} \
		{ \
			unsigned* ntt_ids; \
			STRUCT** vals; \
			ntt_ids = s->NAME##_sz == 0 ? NULL : s->NAME##_ntt_id; \
			vals    = s->NAME##_sz == 0 ? NULL : s->NAME; \
			/* no free space, so allocate space for the new ID */ \
			ntt_ids = \
			   realloc( ntt_ids, sizeof( unsigned ) * ( s->NAME##_sz + 1 ) ); \
			ASSERT( ntt_ids != NULL ); \
			vals = realloc( vals, sizeof( STRUCT* ) * ( s->NAME##_sz + 1 ) ); \
			ASSERT( vals != NULL ); \
			ntt_ids[s->NAME##_sz] = ntt; \
			s->NAME##_ntt_id      = ntt_ids; \
			vals[s->NAME##_sz]    = malloc( sizeof( STRUCT ) ); \
			ASSERT( vals[s->NAME##_sz] != NULL ); \
			memcpy( vals[s->NAME##_sz], v, sizeof( STRUCT ) ); \
			s->NAME = vals; \
			s->NAME##_sz++; \
		} \
		return 0; \
	} \
	struct dummy

IMPL_TBL_ADD( rast, struct owo_raster );
#if 0
IMPL_TBL_ADD(vect, struct pvdata);
#endif
IMPL_TBL_ADD( nomlw, struct bound2 );
IMPL_TBL_ADD( intlw, struct bound2 );
IMPL_TBL_ADD( xypos, struct point2 );
IMPL_TBL_ADD( zindex, int );
IMPL_TBL_ADD( text, const char* );

/* XXX: This culprit! */
#define IMPL_TBL_DEL( NAME ) \
	UNI_API void owo_tbl_del_##NAME( struct owo_state* s, unsigned ntt ) \
	{ \
		unsigned i, index; \
		size_t item_sz, firs_sz; \
		void* new_items; \
		ptri firs_src, firs_dst; \
		ASSERT( s != NULL ); \
		ASSERT_RET( ntt != 0 ); \
		index = 0; \
		for( i = 0; i < s->NAME##_sz; ++i ) \
		{ \
			if( s->NAME##_ntt_id[i] == ntt ) \
			{ \
				index = i; \
				break; \
			} \
		} \
		if( index == 0 ) \
		{ \
			/* No entity with this ID was found, we’re done */ \
			return; \
		} \
		ASSERT_RET( s->NAME != NULL ); \
		if( s->NAME[index] != NULL ) \
		{ \
			free( s->NAME[index] ); \
			s->NAME[index]   = NULL; \
			s->NAME##_ntt_id = 0; \
		} \
	}

IMPL_TBL_DEL( rast );
#if 0
IMPL_TBL_DEL(vect, struct pvdata);
#endif
IMPL_TBL_DEL( nomlw );
IMPL_TBL_DEL( intlw );
IMPL_TBL_DEL( xypos );
IMPL_TBL_DEL( zindex );
IMPL_TBL_DEL( text );
