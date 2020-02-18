/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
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

	ASSERT_RET( ntt != 0 );

	/* leading ':' signifies entity ID */
	out[0] = ':';

	for(i = 1; i < 9; ++i)
	{
		/* store the nybble */
		out[i] = (ntt & (0xF << (32 - (i * 4)))) >> (32 - (i * 4));

		/* convert the nybble to hexadecimal ASCII */
		out[i] = out[i] > 9 ? out[i] + 0x37 : out[i] + 0x30;
	}
}

UNI_API int owo_mainloop( struct owo_state* s )
{
	SDL_Event ev;
	int i;
	ptri sz;

	/* poll for changes before rendering */
	while( SDL_PollEvent( &ev ) )
	{
		switch( ev.type )
		{
		case SDL_QUIT:
		case SDL_KEYDOWN:
		case SDL_MOUSEBUTTONDOWN:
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
		int e;
		unsigned ntt;
		char ntt_s[9];

		ntt = *((owo_ntt_t*)qvector_getat( s->zorder, i, 0 ));
		owo_ntt2str( ntt, ntt_s );

		if( ntt == 0 )
		{
			continue;
		}

		src.x = src.y = 0; /* nonzero for atlas textures, not implemented */

		if( !qhashtbl_get( s->intlw, ntt_s, sizeof( struct bound2 ), 0 ) )
		{
			/* returned false, internal w/h values absent. cannot
			 * render */
			continue;
		}

		{
			struct bound2* nomlw;

			nomlw = qhashtbl_get( s->nomlw, ntt_s, sizeof( struct bound2 ), 0 );

			if( nomlw == NULL )
			{
				/* fallback to internal width and height */
				nomlw = qhashtbl_get( s->intlw, ntt_s, sizeof( struct bound2 ),
					0 );

				/* intlw was already ensured to have our nttid earlier */
			}

			dst.w = nomlw->w * s->res_ratio_w;
			dst.h = nomlw->l * s->res_ratio_l;
		}

		{
			struct point2* xypos;

			xypos = qhashtbl_get( s->xypos, ntt_s, sizeof( struct point2 ), 0 );
			dst.x = xypos == NULL ? 0 : xypos->x * s->res_ratio_w;
			dst.y = xypos == NULL ? 0 : xypos->y * s->res_ratio_l;
		}

		{
			SDL_Texture** tex;

			tex = qhashtbl_get( s->tex, ntt_s, sizeof( SDL_Texture* ), 0 );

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

TES_STATIC int no_filter( owo_ntt_t ntt, void* data, ptri data_sz )
{
	return 0;
}

UNI_API void owo_del_tex_cache( struct owo_state* s )
{
	qhashtbl_obj_t obj;

	ASSERT( s != NULL );

	memset( &obj, 0, sizeof( obj ) );
	qhashtbl_lock( s->tex );

	while( qhashtbl_getnext( s->tex, &obj, 0 ) != 0 )
	{
		SDL_Texture** tex;

		tex = qhashtbl_get( s->tex, obj.name, sizeof( SDL_Texture* ), 0 );

		if( tex != NULL )
		{
			SDL_DestroyTexture( *tex );
			*tex = NULL;
		}
	}

	qhashtbl_clear( s->tex );
	qhashtbl_unlock( s->tex );
}

UNI_API void owo_upd8_tex_cache( struct owo_state* s )
{
	qhashtbl_obj_t obj;

	ASSERT( s != NULL );

	memset( &obj, 0, sizeof( obj ) );
	qhashtbl_lock( s->rast );

	while( qhashtbl_getnext( s->rast, &obj, 0 ) != 0 )
	{
		struct owo_raster* rast;

		rast = qhashtbl_get( s->rast, obj.name, sizeof( struct owo_raster ),
			0 );

		if( rast != NULL )
		{
			SDL_Texture* tex;

			owo_rast2tex( s->ren, rast, &tex );
			qhashtbl_put( s->tex, obj.name, &tex, sizeof( SDL_Texture* ) );
		}
	}

	qhashtbl_unlock( s->tex );
}

UNI_API void owo_fix_zorder( struct owo_state* s )
{
	ptri i, j, sz;

	ASSERT( s != NULL );

	sz = qhashtbl_size( s->zindex );

	if( s->zorder != NULL )
	{
		qvector_free( s->zorder );
	}

	s->zorder = qvector( sz, sizeof( s32 ),
		QVECTOR_THREADSAFE | QVECTOR_RESIZE_DOUBLE );

	/* wip... */
}

UNI_API void owo_upd8_zindex_order( struct owo_state* s )
{
	struct owo_tbl_ntt n_zindex;
	ptri i, done_i, sz;
	struct uni_vec indices_done;
	int low;

	ASSERT( s != NULL );

	sz           = s->zindex.elems_ct;
	low          = INT_MAX;
	done_i       = 0;
	indices_done = uni_vec_init( sizeof( ptri ), sz );
	n_zindex     = owo_tbl_ntt_init( sizeof( s32 ), sz );

	ASSERT_RET( indices_done.data != NULL );
	ASSERT_RET( n_zindex.elems != NULL );

	/* loop through the new array-to-be */
	for( new_i = 0; new_i < sz; ++new_i )
	{
		ptri cur_i;
		int already;

		/* search through the old array for the next lowest zindex */
		for( i = 0; i < sz; ++i )
		{
			/* if it’s a dud, go ahead and get it out of the way */
			if( s->zindex[i] == NULL )
			{
				cur_i = i;

				break;
			}

			/* if it’s a new champ, record it and continue */
			if( *( s->zindex[i] ) < low )
			{
				low   = *( s->zindex[i] );
				cur_i = i;
			}
		}

		/* we must check to make sure we haven’t seen this priority before */
		already = 0;

		for( i = 0; i < done_i; ++i )
		{
			if( indices_done[i] == cur_i )
			{
				already = 1;

				break;
			}
		}

		/* it has not been moved already, so record it and note it as done */
		if( !already )
		{
			indices_done[done_i++] = cur_i;

			new_zindex[new_i]        = s->zindex[cur_i];
			new_zindex_ntt_id[new_i] = s->zindex_ntt_id[cur_i];
		}
	}

	free( s->zindex );
	free( s->zindex_ntt_id );
	free( indices_done );

	s->zindex        = new_zindex;
	s->zindex_ntt_id = new_zindex_ntt_id;
}
