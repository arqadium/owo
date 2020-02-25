/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2020 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#include "mainloop.h"

#include <limits.h>

#include <SDL2/SDL.h>
#include <unilib/decl.h>
#include <unilib/err.h>
#include <unilib/option.h>
#include <tes/program.h>

#include "media.h"

UNI_DECL_OPT( unsigned );

TES_STATIC void user_event( SDL_Event* e )
{
	if( e->user.code == 1 )
	{
		void ( *p )( void* ) = e->user.data1;
		ASSERT( e->user.data1 != NULL );
		p( e->user.data2 );
	}
}

UNI_API void owo_ntt2str( owo_ntt_t ntt, char* out )
{
	ptri i;

	/* leading ':' signifies entity ID */
	out[0] = ':';

	for( i = 1; i < 9; ++i )
	{
		/* store the nybble */
		out[i] = ( ntt & ( 0xF << ( 32 - ( i * 4 ) ) ) ) >> ( 32 - ( i * 4 ) );

		/* convert the nybble to hexadecimal ASCII */
		out[i] = out[i] > 9 ? out[i] + 0x37 : out[i] + 0x30;
	}
}

UNI_API int owo_mainloop( struct owo_state* s )
{
	SDL_Event ev;
	ptri i;
	ptri sz;

	/* poll for changes before rendering */
	while( SDL_PollEvent( &ev ) )
	{
		switch( ev.type )
		{
		case SDL_QUIT:
			fprintf( stdout, "\n" );
			fprintf( stderr, "\n" );
			fflush( stdout );
			fflush( stderr );
			return 1;
		case SDL_USEREVENT:
			user_event( &ev );
		default:
			break;
		}
	}

	SDL_RenderClear( s->ren );

	/* render ordered textures */
	sz = qvector_size( s->zorder );

	for( i = 0; i < sz; ++i )
	{
		SDL_Rect src, dst;
		char ntt_s[10];
		char* tmp_s;

		if( s->zorder == NULL )
		{
			break;
		}

		tmp_s = qvector_getat( s->zorder, i, 0 );
		memcpy( ntt_s, tmp_s, 9 );
		ntt_s[9] = '\0';

		if( !strcmp( ntt_s, ":00000000" ) )
		{
			continue;
		}

		src.x = src.y = 0; /* nonzero for atlas textures, not implemented */

		if( !qhashtbl_get( s->tbl[OWO_TBL_INTLW], ntt_s, NULL, 0 ) )
		{
			/* returned false, internal w/h values absent. cannot
			 * render */
			continue;
		}

		{
			struct bound2* nomlw;

			nomlw = qhashtbl_get( s->tbl[OWO_TBL_NOMLW], ntt_s, NULL, 0 );

			if( nomlw == NULL )
			{
				/* fallback to internal width and height */
				nomlw = qhashtbl_get( s->tbl[OWO_TBL_INTLW], ntt_s, NULL, 0 );

				/* intlw was already ensured to have our nttid earlier */
			}

			dst.w = nomlw->w * s->res_ratio_w;
			dst.h = nomlw->l * s->res_ratio_l;
		}

		{
			struct point2* xypos;

			xypos = qhashtbl_get( s->tbl[OWO_TBL_XYPOS], ntt_s, NULL, 0 );
			dst.x = xypos == NULL ? 0 : xypos->x * s->res_ratio_w;
			dst.y = xypos == NULL ? 0 : xypos->y * s->res_ratio_l;
		}

		{
			SDL_Texture** tex;

			tex = qhashtbl_get( s->tbl[OWO_TBL_TEX], ntt_s, NULL, 0 );

			if( tex != NULL )
			{
				SDL_RenderCopy( s->ren, *tex, &src, &dst );
			}
		}
	}

	SDL_RenderPresent( s->ren );
	SDL_Delay( 16 ); /* TODO: Remove this for proper v-buffering later */

	return 0;
}

UNI_API void owo_del_tex_cache( struct owo_state* s )
{
	qhashtbl_obj_t obj;

	ASSERT( s != NULL );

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

	ASSERT( s != NULL );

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

	qhashtbl_unlock( s->tbl[OWO_TBL_RAST] );
	qhashtbl_unlock( s->tbl[OWO_TBL_TEX] );
}

UNI_API void owo_fix_zorder( struct owo_state* s )
{
	ptri i, j, sz;
	s32 low;
	s32 firs_elem;
	qvector_t* done;

	/* sanity check */
	ASSERT( s != NULL );

	sz   = qhashtbl_size( s->tbl[OWO_TBL_ZINDEX] );
	done = qvector(
	   sz, sizeof( char ) * 9, QVECTOR_THREADSAFE | QVECTOR_RESIZE_DOUBLE );

	low = INT_MAX;
	/* it is possible for the only zindex to be INT_MAX. to work around this
	 * we keep a boolean of whether we have recorded our first element */
	firs_elem = 0;

	if( s->zorder != NULL )
	{
		qvector_free( s->zorder );
		s->zorder = NULL;
	}

	s->zorder = qvector(
	   0, sizeof( char ) * 9, QVECTOR_THREADSAFE | QVECTOR_RESIZE_DOUBLE );

	for( i = 0; i < sz; ++i )
	{
		ptri done_sz;
		char index[10];
		int seen;
		qhashtbl_obj_t obj;

		memset( &obj, 0, sizeof( obj ) );
		qhashtbl_lock( s->tbl[OWO_TBL_ZINDEX] );
		index[9] = '\0';

		while( qhashtbl_getnext( s->tbl[OWO_TBL_ZINDEX], &obj, 0 ) )
		{
			s32 z;

			z = *( (s32*)obj.data );

			if( !firs_elem || z < low )
			{
				low       = z;
				firs_elem = 1;
				memcpy( index, obj.name, sizeof( char ) * 9 );
			}
		}

		qhashtbl_unlock( s->tbl[OWO_TBL_ZINDEX] );

		seen    = 0;
		done_sz = qvector_size( done );

		for( j = 0; j < done_sz; ++j )
		{
			char done_index[10];
			char* tmp_index;

			/* string cache of ntt_ids doesn’t store a NUL, so */
			tmp_index = qvector_getat( done, j, 0 );
			memcpy( done_index, tmp_index, 9 );
			done_index[9] = '\0';

			if( !strcmp( done_index, index ) )
			{
				seen = 1;

				break;
			}
		}

		if( !seen )
		{
			qvector_addlast( s->zorder, index );
			qvector_addlast( done, index );
		}
	}

	qvector_free( done );
	done = NULL;
}
