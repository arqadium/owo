/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

/** =========================== INTRO SCREEN ================================ *
 * Game Intro Screens including logo, FMV, etc.
 *
 * FMV := full metal vasectomy
 */

#include <assert.h>
#include <stdio.h>
#include <stdbool.h>

#include <trig/mainloop.h>
#include <trig/err.h>
#include <trig/events.h>
#include <trig/media.h>
#include <trig/scenes/title.h>

static const char* logofile_path = "res/gfx/arqadium-logo.png";

void fini_intro( game_state_t* );

TRIG_DECL_CALLBACK( init_title, fini_intro );

void init_intro( game_state_t* s )
{
	gfx_t* arq_logo;
	float ratio;

	assert( s != NULL );

	printf( "Initialising intro...\n" );

	arq_logo = malloc( sizeof( gfx_t ) );
	assert( arq_logo != NULL );

	load_image_file( s, logofile_path, arq_logo );

	SET_FULL_RECT( arq_logo->dstrect );
	arq_logo->dstrect.w = ( NOM_RES_W / 1.25 );

	ratio = (float)( arq_logo->tex_h ) / (float)( arq_logo->tex_w );
	arq_logo->dstrect.h =
	  (unsigned)( ( (float)arq_logo->dstrect.w ) * ratio );
	arq_logo->dstrect.x = ( NOM_RES_W / 2 ) - ( arq_logo->dstrect.w / 2 );
	arq_logo->dstrect.y = ( NOM_RES_H / 2 ) - ( arq_logo->dstrect.h / 2 );
	SET_EMPTY_RECT( arq_logo->srcrect );

	register_gfx( s, arq_logo );

	int i = SDL_AddTimer( 2500, fire_init_title, (void*)( s ) );

	if( !i )
	{
		fprintf( stderr, "Failed to add timer!\n" );
	}
}

void fini_intro( game_state_t* s )
{
	int i;

	for( i = 0; i < s->gfxs_sz; ++i )
	{
		if( !strcmp( s->gfxs[i]->path, logofile_path ) )
		{
			unload_gfx( &( s->gfxs[i] ) );
		}
	}
}
