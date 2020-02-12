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

	/* zero is the one invalid value for nttids, don’t return it */
	ret = mt_range_u32( rng, 1, UINT_MAX - 1 );

	return ret;
}

UNI_API owo_ntt_t owo_new_nttid( struct owo_state* s )
{
	owo_ntt_t ntt;
	struct mt_prng* rng;
	struct uni_vec tmp, tmp2;
	struct rangep range;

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

	/* scan the array for any holes before doing a realloc() */
	if( s->ntt_ids.cap == s->ntt_ids.sz )
	{
		tmp = uni_vec_reserve( s->ntt_ids, s->ntt_ids.cap );

		ASSERT_RETVAL( tmp.data != NULL, 0 );

		s->ntt_ids = tmp;
	}

	/* create a vector of the ntt for emplacement */
	tmp = uni_vec_init_ex( sizeof( owo_ntt_t ), 1, &ntt );

	ASSERT_RETVAL( tmp.data != NULL, 0 );

	/* lo inclusive, hi exclusive */
	range.lo = tmp.sz;
	range.hi = tmp.sz;
	tmp2     = uni_vec_emplace( s->ntt_ids, tmp, range );

	ASSERT_RETVAL( tmp2.data != NULL, 0 );

	/* safe to copy over, it’s checked */
	s->ntt_ids = tmp2;

	uni_vec_fini( tmp );

	return ntt;
}

UNI_API int owo_check_nttid( struct owo_state* s, owo_ntt_t ntt )
{
	ptri i;

	/* sanity check */
	ASSERT( s != NULL );

	/* search! */
	for( i = 0; i < s->ntt_ids.sz; ++i )
	{
		if( *( (owo_ntt_t*)uni_vec_getone( s->ntt_ids, i ) ) == ntt )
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
	ptri i;

	/* sanity check */
	ASSERT( s != NULL );

	for( i = 0; i < s->ntt_ids.sz; ++i )
	{
		/* search by nttid, remove it by emplacement if matched */
		if( *( (owo_ntt_t*)uni_vec_getone( s->ntt_ids, i ) ) == ntt )
		{
			struct uni_vec tmp  = {0, 0, 0, NULL};
			struct rangep range = {i, i};

			tmp = uni_vec_emplace( s->ntt_ids, tmp, range );

			ASSERT_RET( tmp.data != NULL );
			s->ntt_ids = tmp;

			break;
		}
	}
}

UNI_API struct owo_tbl_ntt owo_tbl_ntt_init( ptri elem_sz, ptri init_cap )
{
	struct owo_tbl_ntt ret = {NULL, NULL, 0, 0, 0};
	void* elems;
	owo_ntt_t* ntt_ids;

	/* sanity check */
	ASSERT_RETVAL( elem_sz > 0, ret );

	ret.elem_sz   = elem_sz;
	ret.elems_ct  = 0;
	ret.elems_cap = init_cap;
	ret.ntt_ids   = NULL;

	if( init_cap > 0 )
	{
		elems   = malloc( elem_sz * init_cap );
		ntt_ids = malloc( elem_sz * init_cap );

		ASSERT_RETVAL( elems != NULL, ret );
		ASSERT_RETVAL( ntt_ids != NULL, ret );

		ret.elems   = elems;
		ret.ntt_ids = ntt_ids;
	}

	return ret;
}

UNI_API void owo_tbl_ntt_fini( struct owo_tbl_ntt tbl )
{
	if( tbl.ntt_ids != NULL )
	{
		free( tbl.ntt_ids );
		tbl.ntt_ids = NULL;
	}

	if( tbl.elems != NULL )
	{
		free( tbl.elems );
		tbl.elems = NULL;
	}
}

UNI_API ptri owo_tbl_ntt_getelemsz( struct owo_tbl_ntt tbl )
{
	return tbl.elem_sz;
}

UNI_API void* owo_tbl_ntt_readone( struct owo_tbl_ntt tbl, owo_ntt_t ntt )
{
	ptri i;

	/* sanity checks */
	ASSERT_RETVAL( ntt != 0, NULL );
	ASSERT_RETVAL( tbl.ntt_ids != NULL, NULL );
	ASSERT_RETVAL( tbl.elems != NULL, NULL );
	ASSERT_RETVAL( tbl.elems_ct <= tbl.elems_cap, NULL );
	ASSERT_RETVAL( tbl.elem_sz > 0, NULL );

	/* search by ntt id */
	for( i = 0; i < tbl.elems_ct; ++i )
	{
		if( tbl.ntt_ids[i] == ntt )
		{
			return ( (u8*)tbl.elems ) + ( tbl.elem_sz * i );
		}
	}

	/* nothing was found... */
	return NULL;
}

UNI_API struct uni_vec owo_tbl_ntt_select(
   struct owo_tbl_ntt tbl, PFN_owo_tbl_ntt_filter filt )
{
	ptri i;
	struct uni_vec vec = {0, 0, 0, NULL};

	/* sanity checks */
	ASSERT_RETVAL( tbl.elems != NULL, vec );
	ASSERT_RETVAL( tbl.elems_ct <= tbl.elems_cap, vec );
	ASSERT_RETVAL( tbl.elem_sz > 0, vec );

	/* there could be nothing allocated yet, so no ntt_ids array */
	if( tbl.ntt_ids == NULL )
	{
		return vec;
	}

	vec = uni_vec_init( tbl.elem_sz, 0 );

	ASSERT_RETVAL( vec.data != NULL, vec );

	/* search! */
	for( i = 0; i < tbl.elems_ct; ++i )
	{
		/* search by nttid, add it to the return vector if matched */
		void* elem;

		elem = ( (u8*)tbl.elems ) + ( tbl.elem_sz * i );

		if( filt( tbl.ntt_ids[i], elem, tbl.elem_sz ) )
		{
			struct uni_vec tmp, tmp2;
			struct rangep range = {vec.sz, vec.sz};

			tmp = uni_vec_init_ex( tbl.elem_sz, 1, elem );
			ASSERT_RETVAL( tmp.data != NULL, vec );
			tmp2 = uni_vec_emplace( vec, tmp, range );
			ASSERT_RETVAL( tmp2.data != NULL, vec );
		}
	}

	/* return whatever was found */
	return vec;
}

UNI_API void* owo_tbl_ntt_first(
   struct owo_tbl_ntt tbl, PFN_owo_tbl_ntt_filter filt )
{
	ptri i;

	/* sanity checks */
	ASSERT_RETVAL( tbl.elems != NULL, NULL );
	ASSERT_RETVAL( tbl.elems_ct <= tbl.elems_cap, NULL );
	ASSERT_RETVAL( tbl.elem_sz > 0, NULL );

	/* there could be nothing allocated yet, so no ntt_ids array */
	if( tbl.ntt_ids == NULL )
	{
		return NULL;
	}

	/* search! */
	for( i = 0; i < tbl.elems_ct; ++i )
	{
		void* elem;

		elem = ( (u8*)tbl.elems ) + ( tbl.elem_sz * i );

		if( filt( tbl.ntt_ids[i], elem, tbl.elem_sz ) )
		{
			return elem;
		}
	}

	/* nothing found... */
	return NULL;
}

UNI_API struct owo_tbl_ntt owo_tbl_ntt_reserve(
   struct owo_tbl_ntt tbl, ptri num )
{
	struct owo_tbl_ntt ret;
	void* elems;
	owo_ntt_t* ntt_ids;

	/* shallow copy of table */
	memcpy( &ret, &tbl, sizeof( struct owo_tbl_ntt ) );

	/* sanity checks */
	ASSERT_RETVAL( num > 0, ret );
	ASSERT_RETVAL( ret.elems_ct <= ret.elems_cap, ret );
	ASSERT_RETVAL( ret.elem_sz > 0, ret );

	/* do the reservation */
	elems = realloc( ret.elems, ret.elem_sz * ( ret.elems_cap + num ) );
	ASSERT_RETVAL( elems != NULL, ret );
	ret.elems = elems;

	ntt_ids =
	   realloc( ret.elems, sizeof( owo_ntt_t ) * ( ret.elems_cap + num ) );
	ASSERT_RETVAL( ntt_ids != NULL, ret );
	ret.ntt_ids = ntt_ids;

	ret.elems_cap += num;

	return ret;
}

UNI_API struct owo_tbl_ntt owo_tbl_ntt_insert(
   struct owo_tbl_ntt tbl, void* elem, owo_ntt_t ntt )
{
	struct owo_tbl_ntt ret;
	ptri oldcap, i;

	/* shallow copy of table */
	memcpy( &ret, &tbl, sizeof( struct owo_tbl_ntt ) );

	/* sanity checks */
	ASSERT_RETVAL( ret.elems_ct <= ret.elems_cap, ret );
	ASSERT_RETVAL( ret.elem_sz > 0, ret );

	/* check ntt_ids array to prevent duplicates */
	for( i = 0; i < ret.elems_ct; ++i )
	{
		if( ret.ntt_ids[i] == ntt )
		{
			return ret;
		}
	}

	oldcap = ret.elems_cap;

	/* reserve space for the data, if needed */
	if( ret.elems_cap == ret.elems_ct )
	{
		struct owo_tbl_ntt tmp;

		tmp = owo_tbl_ntt_reserve( ret, 1 );

		ASSERT_RETVAL( tmp.elems != NULL, ret );
		ASSERT_RETVAL( tmp.elems_cap == oldcap + 1, ret );

		ret = tmp;
	}

	ret.ntt_ids[oldcap] = ntt;
	memcpy( &( ( (u8*)ret.elems )[oldcap] ), elem, ret.elem_sz );

	return ret;
}

UNI_API struct owo_tbl_ntt owo_tbl_ntt_delete(
   struct owo_tbl_ntt tbl, owo_ntt_t ntt )
{
	struct owo_tbl_ntt ret;
	ptri i;

	/* sanity checks */
	ASSERT_RETVAL( tbl.elems_ct <= tbl.elems_cap, tbl );
	ASSERT_RETVAL( tbl.elem_sz > 0, tbl );

	ret = owo_tbl_ntt_init( tbl.elem_sz, tbl.elems_cap );

	for( i = 0; i < tbl.elems_ct; ++i )
	{
		if( tbl.ntt_ids[i] != ntt )
		{
			/* copy nttid */
			ret.ntt_ids[i] = tbl.ntt_ids[i];

			/* copy data */
			memcpy( ( (u8*)ret.elems ) + ( tbl.elem_sz * i ),
			   ( (u8*)tbl.elems ) + ( tbl.elem_sz * i ),
			   tbl.elem_sz );

			ret.elems_ct++;
		}
	}

	return ret;
}

UNI_API struct owo_tbl_ntt owo_tbl_ntt_filter(
   struct owo_tbl_ntt tbl, PFN_owo_tbl_ntt_filter filt )
{
	struct owo_tbl_ntt ret;
	ptri i;

	/* sanity checks */
	ASSERT_RETVAL( tbl.elems_ct <= tbl.elems_cap, tbl );
	ASSERT_RETVAL( tbl.elem_sz > 0, tbl );

	ret = owo_tbl_ntt_init( tbl.elem_sz, tbl.elems_cap );

	for( i = 0; i < tbl.elems_ct; ++i )
	{
		if( filt( tbl.ntt_ids[i],
		       ( (u8*)tbl.elems ) + ( tbl.elem_sz * i ),
		       tbl.elem_sz ) )
		{
			/* copy nttid */
			ret.ntt_ids[i] = tbl.ntt_ids[i];

			/* copy data */
			memcpy( ( (u8*)ret.elems ) + ( tbl.elem_sz * i ),
			   ( (u8*)tbl.elems ) + ( tbl.elem_sz * i ),
			   tbl.elem_sz );

			ret.elems_ct++;
		}
	}

	return ret;
}

UNI_API struct owo_tbl_ntt owo_tbl_ntt_merge(
   struct owo_tbl_ntt tbl1, struct owo_tbl_ntt tbl2 )
{
	struct owo_tbl_ntt ret;
	owo_ntt_t* ntts;
	ptri total, ntts_ct, i, j;

	ASSERT_RETVAL( tbl1.elems_ct <= tbl1.elems_cap, tbl1 );
	ASSERT_RETVAL( tbl1.elem_sz > 0, tbl1 );
	ASSERT_RETVAL( tbl2.elems_ct <= tbl2.elems_cap, tbl2 );
	ASSERT_RETVAL( tbl2.elem_sz > 0, tbl2 );

	total = tbl1.elems_ct + tbl2.elems_ct;
	ret   = owo_tbl_ntt_init( tbl1.elem_sz, total );

	if( tbl1.elem_sz != tbl2.elem_sz )
	{
		return ret;
	}

	ntts = malloc( sizeof( owo_ntt_t ) * total );
	ASSERT_RETVAL( ntts != NULL, ret );
	ntts_ct = 0;

#define COPY_TBL( TBL ) \
	do \
	{ \
		for( i = 0; i < ( TBL ).elems_ct; ++i ) \
		{ \
			int skip = 0; \
			for( j = 0; j < ntts_ct; ++j ) \
			{ \
				/* check if we’ve seen this ntt before */ \
				if( ( TBL ).ntt_ids[i] == ntts[j] ) \
				{ \
					skip = 1; \
					break; \
				} \
			} \
			/* no duplicates */ \
			if( !skip ) \
			{ \
				/* copy nttid */ \
				ret.ntt_ids[ntts_ct] = ( TBL ).ntt_ids[i]; \
				/* copy data */ \
				memcpy( ( (u8*)ret.elems ) + ( ( TBL ).elem_sz * ntts_ct ), \
				   ( (u8*)( TBL ).elems ) + ( ( TBL ).elem_sz * i ), \
				   ( TBL ).elem_sz ); \
				ntts_ct++; \
			} \
		} \
	} while( 0 )

	COPY_TBL( tbl1 );
	COPY_TBL( tbl2 );

#undef COPY_TBL

	free( ntts );
	ntts = NULL;

	return ret;
}
