/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#include "mainloop.h"

#include <SDL2/SDL.h>

#include <unilib/decl.h>
#include <unilib/err.h>
#include <unilib/option.h>

#include "media.h"

UNI_DECL_OPT( unsigned );

UNI_STATIC void user_event( SDL_Event* e )
{
	if( e->user.code == 1 )
	{
		void ( *p )( void* ) = e->user.data1;
		ASSERT( e->user.data1 != NULL );
		p( e->user.data2 );
	}
}

#define DECL_LOOKUP_FN( VAR ) \
	UNI_STATIC UNI_OPTION( unsigned ) \
	   lookup_##VAR( struct owo_state* s, unsigned ntt_id ) \
	{ \
		UNI_OPTION( unsigned ) ret; \
		ret.is = 0; \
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

UNI_STATIC unsigned char load_intlw(
   struct owo_state* s, unsigned ntt, SDL_Rect* rect )
{
	UNI_OPTION( unsigned ) intlw;

	ASSERT( s != NULL );
	ASSERT( rect != NULL );

	intlw = lookup_intlw( s, ntt );

	if( intlw.is )
	{
		rect->w = s->intlw[intlw.val]->l * s->res_ratio_l;
		rect->h = s->intlw[intlw.val]->w * s->res_ratio_w;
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

	/* render all the Textures  */
	for( i = 0; i < s->tex_sz; ++i )
	{
		SDL_Rect src, dst;
		int e;
		unsigned ntt;

		if( s->tex_ntt_id == 0 )
		{
			continue;
		}

		ntt   = s->tex_ntt_id[i];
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
				dst.w = s->nomlw[nomlw.val]->l * s->res_ratio_l;
				dst.h = s->nomlw[nomlw.val]->w * s->res_ratio_w;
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
				dst.x = s->xypos[xypos.val]->x * s->res_ratio_l;
				dst.y = s->xypos[xypos.val]->y * s->res_ratio_w;
			}
			else
			{
				dst.x = 0;
				dst.y = 0;
			}
		}

		SDL_RenderCopy( s->ren, s->tex[i], &src, &dst );
	}

	SDL_RenderPresent( s->ren );
	SDL_Delay( 16 ); /* TODO: Remove this for proper v-buffering later */

	return 0;
}

void owo_del_tex_cache( struct owo_state* s )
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

	s->tex_sz = s->rast_sz;

	s->tex_ntt_id = malloc( s->tex_sz * sizeof( unsigned ) );
	s->tex        = malloc( s->tex_sz * sizeof( SDL_Texture* ) );

	for( i = 0; i < s->rast_sz; ++i )
	{
		SDL_Texture* tex;

		s->tex_ntt_id[i] = s->rast_ntt_id[i];

		owo_rast2tex( s->ren, s->rast[i], &tex );

		s->tex[i] = tex;
	}
}
