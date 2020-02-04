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

#define DECL_LOOKUP_FN( VAR ) \
	TES_STATIC UNI_OPTION( unsigned ) \
	   lookup_##VAR( struct owo_state* s, owo_ntt_t ntt_id ) \
	{ \
		UNI_OPTION( unsigned ) ret; \
		ret.is = 0; \
		if( ntt_id == 0 ) \
		{ \
			return ret; \
		} \
		for( ret.val = 0; ret.val < s->VAR##_sz; ++ret.val ) \
		{ \
			if( s->VAR##_ntt_id[ret.val] == ntt_id ) \
			{ \
				ret.is = 1; \
				break; \
			} \
		} \
		return ret; \
	} \
	struct _dummy

DECL_LOOKUP_FN( rast );
DECL_LOOKUP_FN( tex );
DECL_LOOKUP_FN( nomlw );
DECL_LOOKUP_FN( intlw );
DECL_LOOKUP_FN( xypos );
DECL_LOOKUP_FN( zindex );
DECL_LOOKUP_FN( text );

TES_STATIC unsigned char load_intlw(
   struct owo_state* s, owo_ntt_t ntt, SDL_Rect* rect )
{
	UNI_OPTION( unsigned ) intlw;

	ASSERT( s != NULL );
	ASSERT( rect != NULL );

	intlw = lookup_intlw( s, ntt );

	if( intlw.is )
	{
		rect->w = s->intlw[intlw.val]->w * s->res_ratio_w;
		rect->h = s->intlw[intlw.val]->l * s->res_ratio_l;
	}

	return intlw.is == 0 ? 1 : 0;
}

#define MAINLOOP_QUIT \
	do \
	{ \
		fprintf( stdout, "\n" ); \
		fprintf( stderr, "\n" ); \
		fflush( stdout ); \
		fflush( stderr ); \
		return 1; \
	} while( 0 )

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
			MAINLOOP_QUIT;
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
	for( i = 0; i < s->zindex_sz; ++i )
	{
		SDL_Rect src, dst;
		int e;
		unsigned ntt;

		if( s->zindex_ntt_id[i] == 0 )
		{
			continue;
		}

		ntt   = s->zindex_ntt_id[i];
		src.x = src.y = 0; /* nonzero for atlas textures, not implemented */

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

		{
			UNI_OPTION( unsigned ) tex;

			tex = lookup_tex( s, ntt );

			if( tex.is )
			{
				SDL_RenderCopy( s->ren, s->tex[tex.val], &src, &dst );
			}
		}
	}

	SDL_RenderPresent( s->ren );
	SDL_Delay( 16 ); /* TODO: Remove this for proper v-buffering later */

	return 0;
}

UNI_API void owo_del_tex_cache( struct owo_state* s )
{
	unsigned i;

	ASSERT( s != NULL );

	if( s->tex_ntt_id != NULL )
	{
		free( s->tex_ntt_id );
	}
	if( s->tex != NULL )
	{
		for( i = 0; i < s->tex_sz; ++i )
		{
			SDL_DestroyTexture( s->tex[i] );
		}

		free( s->tex );
	}
}

UNI_API void owo_upd8_tex_cache( struct owo_state* s )
{
	unsigned i;

	ASSERT( s != NULL );

	owo_del_tex_cache( s );

	s->tex_ntt_id = malloc( s->rast_sz * sizeof( unsigned ) );
	s->tex        = malloc( s->rast_sz * sizeof( SDL_Texture* ) );

	for( i = 0; i < s->rast_sz; ++i )
	{
		SDL_Texture* tex;

		s->tex_ntt_id[i] = s->rast_ntt_id[i];

		if( s->tex_ntt_id[i] == 0 )
		{
			s->tex[i] = NULL;

			continue;
		}

		owo_rast2tex( s->ren, s->rast[i], &tex );

		s->tex[i] = tex;
	}

	s->tex_sz = i;
}

UNI_API void owo_upd8_zindex_order( struct owo_state* s )
{
	owo_ntt_t* new_zindex_ntt_id;
	int** new_zindex;
	ptri i, new_i, sz, done_i;
	ptri* indices_done;
	int low;

	ASSERT( s != NULL );

	if( s->zindex_sz <= 0 )
	{
		return;
	}

	sz     = s->zindex_sz;
	low    = INT_MAX;
	done_i = 0;

	new_zindex_ntt_id = malloc( sizeof( owo_ntt_t ) * sz );
	ASSERT_RET( s != NULL );
	new_zindex = malloc( sizeof( int* ) * sz );
	ASSERT_RET( s != NULL );
	indices_done = malloc( sizeof( ptri ) * sz );
	ASSERT_RET( s != NULL );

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

UNI_API void owo_get_rast(
   struct owo_state* s, owo_ntt_t ntt, struct owo_raster** ret )
{
	unsigned i;

	ASSERT( s != NULL );
	ASSERT( ntt != 0 );
	ASSERT( ret != NULL );

	for( i = 0; i < s->rast_sz; ++i )
	{
		if( s->rast_ntt_id[i] == ntt )
		{
			*ret = s->rast[i];

			break;
		}
	}
}
