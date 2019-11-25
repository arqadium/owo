/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#include "mainloop.h"

#include <SDL2/SDL.h>

static void user_event( SDL_Event* e )
{
	if(e->user.code == 1)
	{
		void ( *p )( void* ) = ev.user.data1;
		p( ev.user.data2 );
	}
}

static OPTION(unsigned) lookup_nomwh( struct game_state* s, unsigned ntt_id )
{
	OPTION(unsigned) ret;

	ret.is = 0;

	for(ret.val = 0; ret.val < s->nomwh_sz; ++ret.val)
	{
		if(s->nomwh_ntt_id[ret.val] == ntt_id )
		{
			ret.is = 1;

			break;
		}
	}

	return ret;
}

int mainloop( struct game_state* s )
{
	SDL_Event ev;
	int i;

	while( SDL_PollEvent( &ev ) )
	{
		switch(ev.type)
		{
		case SDL_QUIT:
		case SDL_KEYDOWN:
		case SDL_MOUSEBUTTONDOWN:
			return 1;
		case SDL_USEREVENT:
			user_event( &ev );
		default:
			break;
		}
	}

	SDL_RenderClear( s->ren );

	/* render all the raster graphics */
	for(i = 0; i < s->rast_sz; ++i)
	{
		SDL_Rect src, dst;
		int e;
		unsigned ntt;

		if(s->rast_ntt_id == 0) {
			continue;
		}

		ntt = s->rast_ntt_id[i];
		src.x = src.y = 0; /* nonzero for atlas textures, not implemented */

		{
			OPTION(unsigned) intwh;

			intwh = lookup_intwh( s, ntt );

			if(intwh.is) {
				src.w = 
			}
		}

		{
			OPTION(unsigned) nomwh;

			nomwh = lookup_nomwh( s, ntt );

			if(nomwh.is) {
				
			}
		}
	}
}
