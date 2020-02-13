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

UNI_API int owo_mainloop( struct owo_state* s )
{
	SDL_Event ev;
	int i;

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
#if 0
	/* render the unordered textures  */
	for( i = 0; i < s->tex_sz; ++i )
	{
		SDL_Rect src, dst;
		int e;
		unsigned ntt, j;

		if( s->tex_ntt_id[i] == 0 )
		{
			continue;
		}

		ntt   = s->tex_ntt_id[i];
		src.x = src.y = 0; /* nonzero for atlas textures, not implemented */

		/* skip over all ordered textures for now */
		if( lookup_zindex( s, ntt ).is )
		{
			continue;
		}

		uni_print( "unordered! " );

		if( load_intlw( s, ntt, &src ) )
		{
			/* returned truthy, internal w/h values absent. cannot
			 * render */
			continue;
		}

		{
			UNI_OPTION( unsigned ) nomlw;

			nomlw = lookup_nomlw( s, ntt );

			if( nomlw.is )
			{
				dst.w = s->nomlw[nomlw.val]->w * s->res_ratio_w;
				dst.h = s->nomlw[nomlw.val]->l * s->res_ratio_l;
			}
			else
			{
				/* fallback to internal width and height */
				load_intlw( s, ntt, &dst );
			}
		}

		{
			UNI_OPTION( unsigned ) xypos;

			xypos = lookup_xypos( s, ntt );

			if( xypos.is )
			{
				dst.x = s->xypos[xypos.val]->x * s->res_ratio_w;
				dst.y = s->xypos[xypos.val]->y * s->res_ratio_l;
			}
			else
			{
				dst.x = 0;
				dst.y = 0;
			}
		}

		SDL_RenderCopy( s->ren, s->tex[i], &src, &dst );
	}
#endif
	/* render ordered textures */
	for( i = 0; i < s->zindex.elems_ct; ++i )
	{
		SDL_Rect src, dst;
		int e;
		unsigned ntt;

		ntt = s->zindex.ntt_ids[i];

		if( ntt == 0 )
		{
			continue;
		}

		src.x = src.y = 0; /* nonzero for atlas textures, not implemented */

		if( !owo_tbl_ntt_readone( s->intlw, ntt ) )
		{
			/* returned NULL, internal w/h values absent. cannot
			 * render */
			continue;
		}

		{
			struct bound2* nomlw;

			nomlw = owo_tbl_ntt_readone( s->nomlw, ntt );

			if( nomlw == NULL )
			{
				/* fallback to internal width and height */
				nomlw = owo_tbl_ntt_readone( s->intlw, ntt );

				/* intlw was already ensured to have our nttid earlier */
			}

			dst.w = nomlw->w * s->res_ratio_w;
			dst.h = nomlw->l * s->res_ratio_l;
		}

		{
			struct point2* xypos;

			xypos = owo_tbl_ntt_readone( s->xypos, ntt );
			dst.x = xypos == NULL ? 0 : xypos->x * s->res_ratio_w;
			dst.y = xypos == NULL ? 0 : xypos->y * s->res_ratio_l;
		}

		{
			SDL_Texture** tex;

			tex = owo_tbl_ntt_readone( s->tex, ntt );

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
	unsigned i;
	struct owo_tbl_ntt newtbl;

	ASSERT( s != NULL );

	for( i = 0; i < s->tex.elems_ct; ++i )
	{
		SDL_DestroyTexture( ( (SDL_Texture**)s->tex.elems )[i] );
	}

	newtbl = owo_tbl_ntt_filter( s->tex, no_filter );
	ASSERT_RET( newtbl.elems != NULL );

	s->tex = newtbl;
}

UNI_API void owo_upd8_tex_cache( struct owo_state* s )
{
	unsigned i;

	ASSERT( s != NULL );

	owo_del_tex_cache( s );

	for( i = 0; i < s->rast.elems_ct; ++i )
	{
		SDL_Texture* tex;
		struct owo_tbl_ntt tmp;

		owo_rast2tex( s->ren, ( (SDL_Texture**)s->rast.elems )[i], &tex );
		tmp = owo_tbl_ntt_insert( s->tex, &tex, s->rast.ntt_ids[i] );
		ASSERT_RET( tmp.elems != NULL );

		s->tex = tmp;
	}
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
