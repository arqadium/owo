/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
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

	ret = mt_range_u32( rng, 1, UINT_MAX - 1 );

	return ret;
}

UNI_API owo_ntt_t owo_new_nttid( struct owo_state* s )
{
	owo_ntt_t ntt;
	ptri i;
	owo_ntt_t* ntt_ids;
	struct mt_prng* rng;
	struct uni_vec tmp, tmp2;
	struct rangep range;

	ASSERT( s != NULL );

	rng = mt_prng_init( );

	do
	{
		ntt = gen_nttid( rng );
	} while( owo_check_nttid( s, ntt ) );

	mt_prng_fini( rng );

	/* scan the array for any holes before doing a realloc() */
	if( s->ntt_ids.cap == s->ntt_ids.sz )
	{
		tmp = uni_vec_reserve( s->ntt_ids, s->ntt_ids.cap );

		ASSERT_RETVAL( tmp.data != NULL, 0 );
	}

	tmp = uni_vec_init_ex( sizeof( owo_ntt_t ), 1, &ntt );

	ASSERT_RETVAL( tmp.data != NULL, 0 );

	range.lo = tmp.sz;
	range.hi = tmp.sz;
	tmp2     = uni_vec_emplace( tmp, tmp2, range );

	ASSERT_RETVAL( tmp2.data != NULL, 0 );

	s->ntt_ids = tmp2;

	uni_vec_fini( tmp );

	return ntt;
}

UNI_API int owo_check_nttid( struct owo_state* s, owo_ntt_t ntt )
{
	ptri i;

	ASSERT( s != NULL );

	for( i = 0; i < s->ntt_ids.sz; ++i )
	{
		if( *((owo_ntt_t*)uni_vec_getone( s->ntt_ids, i )) == ntt )
		{
			return 1;
		}
	}

	return 0;
}

UNI_API void owo_del_nttid( struct owo_state* s, owo_ntt_t ntt )
{
	ptri i;

	ASSERT( s != NULL );

	for( i = 0; i < s->ntt_ids.sz; ++i )
	{
		if( *((owo_ntt_t*)uni_vec_getone( s->ntt_ids, i )) == ntt )
		{
			struct uni_vec tmp = { 0, 0, 0, NULL };
			struct rangep range = { i, i };

			tmp = uni_vec_emplace( s->ntt_ids, tmp, range );

			ASSERT_RET( tmp.data != NULL );
			s->ntt_ids = tmp;

			break;
		}
	}
}

#define IMPL_TBL_ADD( NAME, STRUCT ) \
	UNI_API int owo_tbl_add_##NAME( \
	   struct owo_state* s, STRUCT* v, owo_ntt_t ntt ) \
	{ \
		ptri i; \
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
			owo_ntt_t* ntt_ids; \
			STRUCT** vals; \
			ntt_ids = s->NAME##_sz == 0 ? NULL : s->NAME##_ntt_id; \
			vals    = s->NAME##_sz == 0 ? NULL : s->NAME; \
			/* no free space, so allocate space for the new ID */ \
			ntt_ids = \
			   realloc( ntt_ids, sizeof( owo_ntt_t ) * ( s->NAME##_sz + 1 ) ); \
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

#define IMPL_TBL_DEL( NAME ) \
	UNI_API void owo_tbl_del_##NAME( struct owo_state* s, owo_ntt_t ntt ) \
	{ \
		owo_ntt_t i, index, found; \
		void* new_items; \
		ASSERT( s != NULL ); \
		ASSERT_RET( ntt != 0 ); \
		index = found = 0; \
		for( i = 0; i < s->NAME##_sz; ++i ) \
		{ \
			if( s->NAME##_ntt_id[i] == ntt ) \
			{ \
				index = i; \
				found = 1; \
				break; \
			} \
		} \
		if( !found ) \
		{ \
			/* No entity with this ID was found, we’re done */ \
			return; \
		} \
		ASSERT_RET( s->NAME != NULL ); \
		if( s->NAME[index] != NULL ) \
		{ \
			free( s->NAME[index] ); \
			s->NAME[index]          = NULL; \
			s->NAME##_ntt_id[index] = 0; \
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
