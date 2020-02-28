/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2020 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#include "utility.h"

#include <qlibc/qlibc.h>
#include <unilib/err.h>

#include "mainloop.h"
#include "media.h"

UNI_API void owo_ntt2str( owo_ntt_t ntt, char out[9] )
{
	ptri i;

	/* leading ':' signifies entity ID */
	out[0] = ':';

	for( i = 0; i < 8; ++i )
	{
		ptri j;

		/* this indexes the output array. i indexes the nybble */
		j = i + 1;

		/* store the nybble */
		out[j] = ( ntt & ( 0xF << ( i * 4 ) ) ) >> ( i * 4 );

		/* convert the nybble to hexadecimal ASCII */
		out[j] = out[j] > 9 ? out[j] + 0x37 : out[j] + 0x30;
	}
}

UNI_API owo_ntt_t owo_str2ntt( char in[9] )
{
	owo_ntt_t ret;
	ptri i;

	ret = 0;

	for( i = 0; i < 8; ++i )
	{
		ptri j;
		char tmp;

		j = i + 1;

		tmp = in[j] >= 0x41 ? in[j] - 0x37 : in[j] - 0x30;

		ret |= tmp << (i * 4);
	}

	return ret;
}

UNI_API void owo_del_tex_cache( struct owo_state* s )
{
	qhashtbl_obj_t obj;

	if( s->tbl[OWO_TBL_TEX] == NULL )
	{
		/* it’s empty, don’t bother */
		return;
	}

	memset( &obj, 0, sizeof( obj ) );
	qhashtbl_lock( s->tbl[OWO_TBL_TEX] );

	while( qhashtbl_getnext( s->tbl[OWO_TBL_TEX], &obj, 0 ) != 0 )
	{
		SDL_Texture** tex;

		tex = qhashtbl_get( s->tbl[OWO_TBL_TEX], obj.name, NULL, 0 );

		if( tex != NULL )
		{
			SDL_DestroyTexture( *tex );
			*tex = NULL;
		}
	}

	qhashtbl_clear( s->tbl[OWO_TBL_TEX] );
	qhashtbl_unlock( s->tbl[OWO_TBL_TEX] );
}

UNI_API void owo_upd8_tex_cache( struct owo_state* s )
{
	qhashtbl_obj_t obj;

	owo_del_tex_cache( s );

	memset( &obj, 0, sizeof( obj ) );
	qhashtbl_lock( s->tbl[OWO_TBL_RAST] );
	qhashtbl_lock( s->tbl[OWO_TBL_TEX] );

	while( qhashtbl_getnext( s->tbl[OWO_TBL_RAST], &obj, 0 ) != 0 )
	{
		if( obj.data != NULL )
		{
			SDL_Texture* tex;

			owo_rast2tex( s->ren, obj.data, &tex );
			qhashtbl_put( s->tbl[OWO_TBL_TEX], obj.name, &tex, sizeof( SDL_Texture* ) );
		}
	}

	qhashtbl_unlock( s->tbl[OWO_TBL_TEX] );
	qhashtbl_unlock( s->tbl[OWO_TBL_RAST] );
}

int nttid_seen( qvector_t* nttids_done, char cur_nttid[10] )
{
	ptri j, nttids_seen;

	nttids_seen = qvector_size( nttids_done );

	for(j = 0; j < nttids_seen; ++j)
	{
		char seen_nttid[10];

		memcpy( seen_nttid, qvector_getat( nttids_done, j, 0 ),
		sizeof( char ) * 9 );
		seen_nttid[9] = '\0';

		if( !memcmp( seen_nttid, cur_nttid, sizeof(char) * 9 ) )
		{
			return 1;
		}
	}

	return 0;
}

UNI_API void owo_fix_zorder( struct owo_state* s )
{
	qvector_t* new_zorder;
	ptri i, count;

	count = qhashtbl_size( s->tbl[OWO_TBL_ZINDEX] );
	new_zorder = qvector( count, sizeof(char) * 9, QVECTOR_THREADSAFE );

	qhashtbl_lock( s->tbl[OWO_TBL_ZINDEX] );

	for(i = 0; i < count; ++i)
	{
		qhashtbl_obj_t obj;
		s32 low;
		char cur_nttid[10];

		low = S32_MAX;

		memset( &obj, 0, sizeof( obj ) );
		cur_nttid[9] = '\0';

		while(qhashtbl_getnext( s->tbl[OWO_TBL_ZINDEX], &obj, 0 ))
		{
			s32 z_val;
			int add_it;
			char tmp_nttid[10];

			z_val = *((s32*)obj.data);
			add_it = 0;
			tmp_nttid[9] = '\0';

			memcpy( tmp_nttid, obj.name, sizeof( char ) * 9 );

			if(nttid_seen( new_zorder, tmp_nttid ))
			{
				/* don’t rank the value of the zindex, carry on */
				continue;
			}

			if( z_val < low || (low == S32_MAX && z_val == S32_MAX) )
			{
				add_it = 1;
			}

			/* record the new low */
			low = (z_val < low) ? z_val : low;

			if(add_it)
			{
				memcpy( cur_nttid, obj.name, sizeof( char ) * 9 );
			}
		}

		qvector_addlast( new_zorder, cur_nttid );
	}

	qhashtbl_unlock( s->tbl[OWO_TBL_ZINDEX] );

	if( s->zorder != NULL )
	{
		qvector_free( s->zorder );
	}

	s->zorder = new_zorder;
}
