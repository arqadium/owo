/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2021 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#include "mainloop.h"

#include <limits.h>

#include <SDL2/SDL.h>
#include <uni/decl.h>
#include <uni/err.h>
#include <tes/program.h>

#include "media.h"

TES_STATIC void user_event( SDL_Event * e )
{
	if( e->user.code == 1 )
	{
		void ( *p )( void * ) = (void ( * )( void * ))e->user.data1;
		UNI_ASSERT( e->user.data1 != NULL );
		p( e->user.data2 );
	}
}

int owo_mainloop( struct owo_state * s )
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
		struct bound2 * intlw;
		char ntt_s[10];
		char * tmp_s;

		tmp_s = qvector_getat( s->zorder, i, 0 );
		memcpy( ntt_s, tmp_s, 9 );
		ntt_s[9] = '\0';

		if( !strcmp( ntt_s, ":00000000" ) )
		{
			continue;
		}

		src.x = src.y =
			0; /* nonzero for atlas textures, not implemented */

		intlw = qhashtbl_get( s->tbl[OWO_TBL_INTLW], ntt_s, NULL, 0 );

		if( !intlw )
		{
			/* returned false, internal w/h values absent. cannot
			 * render */
			continue;
		}

		src.h = intlw->l;
		src.w = intlw->w;

		{
			struct bound2 * nomlw;

			nomlw = qhashtbl_get(
				s->tbl[OWO_TBL_NOMLW], ntt_s, NULL, 0 );

			if( nomlw == NULL )
			{
				/* fallback to internal width and height */
				nomlw = qhashtbl_get( s->tbl[OWO_TBL_INTLW],
					ntt_s,
					NULL,
					0 );

				/* intlw was already ensured to have our nttid
				 * earlier */
			}

			dst.w = nomlw->w * s->res_ratio_w;
			dst.h = nomlw->l * s->res_ratio_l;
		}

		{
			struct point2 * xypos;

			xypos = qhashtbl_get(
				s->tbl[OWO_TBL_XYPOS], ntt_s, NULL, 0 );
			dst.x = xypos == NULL ? 0 : xypos->x * s->res_ratio_w;
			dst.y = xypos == NULL ? 0 : xypos->y * s->res_ratio_l;
		}

		{
			SDL_Texture ** tex;

			tex = qhashtbl_get(
				s->tbl[OWO_TBL_TEX], ntt_s, NULL, 0 );

			if( tex != NULL && *tex != NULL )
			{
				SDL_RenderCopy( s->ren, *tex, &src, &dst );
			}
		}
	}

	SDL_RenderPresent( s->ren );
	SDL_Delay( 16 ); /* TODO: Remove this for proper v-buffering later */

	return 0;
}
