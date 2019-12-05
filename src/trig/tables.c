/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#include "tables.h"

#include <limits.h>

#include <mt19937/random.h>
#include <trig/err.h>
#include <trig/helpers.h>
#include <trig/mainloop.h>

unsigned new_nttid( struct game_state* s )
{
	unsigned ntt, i;
	unsigned* ntt_ids;
	struct mt_prng* rng;

	ASSERT( s != NULL );

	rng     = mt_prng_init( );
	ntt_ids = s->ntt_ids_sz == 0 ? NULL : s->ntt_ids;

	/* get a random entity ID that’s not in use */
	for( ntt = mt_range_u32( rng, 1, UINT_MAX - 1 ); check_nttid( s, ntt );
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
	ntt_ids =
	  realloc( ntt_ids, sizeof( unsigned ) * ( s->ntt_ids_sz + 1 ) );
	ASSERT( ntt_ids != NULL );

	ntt_ids[s->ntt_ids_sz] = ntt;
	s->ntt_ids             = ntt_ids;
	s->ntt_ids_sz++;

	return ntt;
}

int check_nttid( struct game_state* s, unsigned ntt )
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

void del_nttid( struct game_state* s, unsigned ntt )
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

void free_nttid( struct game_state* s, unsigned ntt )
{
#if 0
	tbl_del_rast( s, ntt );
	tbl_del_vect( s, ntt );
	tbl_del_nomwh( s, ntt );
	tbl_del_intwh( s, ntt );
	tbl_del_xypos( s, ntt );
	tbl_del_zindex( s, ntt );
	tbl_del_text( s, ntt );
#endif
}

#define IMPL_TBL_ADD( NAME, STRUCT ) \
	int tbl_add_##NAME( struct game_state* s, STRUCT* v, unsigned ntt ) \
	{ \
		unsigned i; \
		ASSERT( v != NULL ); \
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
				s->NAME##_ntt_id[i] = ntt; \
				s->NAME[i]          = *v; \
				return 0; \
			} \
		} \
		{ \
			unsigned* ntt_ids; \
			STRUCT* vals; \
			ntt_ids = \
			  s->NAME##_sz == 0 ? NULL : s->NAME##_ntt_id; \
			vals = s->NAME##_sz == 0 ? NULL : s->NAME; \
			/* no free space, so allocate space for the new ID */ \
			ntt_ids = realloc( ntt_ids, \
			  sizeof( unsigned ) * ( s->NAME##_sz + 1 ) ); \
			ASSERT( ntt_ids != NULL ); \
			vals = realloc( \
			  vals, sizeof( STRUCT ) * ( s->NAME##_sz + 1 ) ); \
			ASSERT( vals != NULL ); \
			ntt_ids[s->NAME##_sz] = ntt; \
			s->NAME##_ntt_id      = ntt_ids; \
			memcpy( \
			  &( vals[s->NAME##_sz] ), v, sizeof( STRUCT ) ); \
			s->NAME = vals; \
			s->NAME##_sz++; \
		} \
		return 0; \
	} \
	struct dummy

IMPL_TBL_ADD( rast, struct raster );
#if 0
IMPL_TBL_ADD(vect, struct pvdata);
#endif
IMPL_TBL_ADD( nomwh, struct bound2 );
IMPL_TBL_ADD( intwh, struct bound2 );
IMPL_TBL_ADD( xypos, struct point2 );
IMPL_TBL_ADD( zindex, int );
IMPL_TBL_ADD( text, char* );

#define IMPL_TBL_DEL( NAME ) \
	void tbl_del_##NAME( struct game_state* s, unsigned ntt ) \
	{ \
		unsigned i, index; \
		size_t item_sz, tmpsz; \
		void* new_items; \
		ptri tsrc, tdst; \
		ASSERT( s != NULL ); \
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
		item_sz   = sizeof( *( s->NAME ) ); \
		new_items = malloc( item_sz * ( s->NAME##_sz - 1 ) ); \
		ASSERT( new_items != NULL ); \
		tmpsz = s->NAME##_sz - index - 1; \
		tdst  = ( ptri )( new_items ) + ( ( tmpsz + 1 ) * item_sz ); \
		tsrc  = ( ptri )( s->NAME ) + ( ( index + 1 ) * item_sz ); \
		memcpy( new_items, s->NAME, tmpsz* item_sz ); \
		memcpy( (void*)tdst, (void*)tsrc, s->NAME##_sz - tmpsz + 1 ); \
	}

IMPL_TBL_DEL( rast );
#if 0
IMPL_TBL_DEL(vect, struct pvdata);
#endif
IMPL_TBL_DEL( nomwh );
IMPL_TBL_DEL( intwh );
IMPL_TBL_DEL( xypos );
IMPL_TBL_DEL( zindex );
IMPL_TBL_DEL( text );
