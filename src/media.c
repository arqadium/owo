/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2021 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#include "media.h"

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <lodepng/lodepng.h>
#include <owo/options.h>
#include <uni/err.h>
#include <uni/types/int.h>
#include <uni/log.h>

#include "mainloop.h"

/*
 * create rectangle with colour
 */
void owo_create_rect( u32 col, struct bound2 * lw, struct owo_raster * ret )
{
	UNI_ASSERT( lw != NULL );
	UNI_ASSERT( ret != NULL );

	ret->data = malloc( sizeof( u32 ) * lw->l * lw->w );
	UNI_ASSERT( ret->data != NULL );

	ret->l = lw->l;
	ret->w = lw->w;

	{
		unsigned i;
		unsigned * d;
		const u32 sz = lw->l * lw->w;

		d = (u32 *)( ret->data );

		for( i = 0; i < sz; d[i++] = col )
			;
	}
}

/*
 * decode image data from memory
 */

int owo_read_img( u8 * img, ptri img_sz, struct owo_raster * ret )
{
	u32 e, l, w;
	u8 * data = NULL;

	UNI_ASSERT( img != NULL );
	UNI_ASSERT( img_sz != 0 );

	e = lodepng_decode32( &data, &l, &w, img, img_sz );

	UNI_ASSERT( !e );

	ret->data = data;
	ret->l    = l;
	ret->w    = w;

	return 0;
}

/*
 *	decode image data from a file
 */

int owo_read_imgf( const char * fpath, struct owo_raster * ret )
{
	/* create renderer, use SDL_image to load onto surf, render to texture
	 */
	u32 e, l, w;
	u8 * data = NULL;

	e = lodepng_decode32_file( &data, &w, &l, fpath );

	UNI_ASSERT( !e );

	ret->data = data;
	ret->l    = l;
	ret->w    = w;

	return 0;
}

void owo_rast2tex(
	SDL_Renderer * ren, struct owo_raster * ras, SDL_Texture ** tex )
{
	SDL_Texture * ret;
	SDL_Surface * surf;
	u32 rmask, gmask, bmask, amask;

	UNI_ASSERT( ras != NULL );
	UNI_ASSERT( tex != NULL );

#if SDL_BYTEORDER == SDL_BIG_ENDIAN
	rmask = 0xFF000000;
	gmask = 0x00FF0000;
	bmask = 0x0000FF00;
	amask = 0x000000FF;
#else /* little endian, like x86 */
	rmask = 0x000000FF;
	gmask = 0x0000FF00;
	bmask = 0x00FF0000;
	amask = 0xFF000000;
#endif

	surf = SDL_CreateRGBSurfaceFrom( ras->data,
		ras->w,
		ras->l,
		32,
		ras->w * 4,
		rmask,
		gmask,
		bmask,
		amask );

	SDL_SetSurfaceBlendMode( surf, SDL_BLENDMODE_NONE );

	if( !surf )
	{
		uni_perror(
			"SDL_CreateRGBSurfaceFrom: %s\n", SDL_GetError( ) );

		return;
	}

	ret = SDL_CreateTextureFromSurface( ren, surf );

	if( !ret )
	{
		uni_perror( "SDL_CreateTextureFromSurface: %s\n",
			SDL_GetError( ) );

		return;
	}

	SDL_SetTextureBlendMode( ret, SDL_BLENDMODE_BLEND );

	*tex = ret;

	SDL_FreeSurface( surf );
}

#if 0
/** ============================ F U N C T I O N ============================ *
 * TITLE:       Text
 * DESCRIPTION: Helper to render text
 */

err_t load_text( game_state_t* s,
  const char* path,
  int sz,
  const char* txt,
  SDL_Color clr,
  gfx_t* g )
{
	TTF_Font* fnt;
	SDL_Texture* tex;
	SDL_Surface* surf;

	if( !s || !fnt || !txt || !g )
	{
		return ERR_NULLREF;
	}

	fnt = TTF_OpenFont( path, sz );

	if( !fnt )
	{
		fprintf( stderr, "TTF_OpenFont: %s\n", TTF_GetError( ) );
		return ERR_SDLTTF_FAIL;
	}

	surf = TTF_RenderText_Solid( fnt, txt, clr );

	if( !surf )
	{
		fprintf(
		  stderr, "TTF_RenderText_Solid: %s\n", TTF_GetError( ) );
		return ERR_SDLTTF_FAIL;
	}

	tex = SDL_CreateTextureFromSurface( s->renderer, surf );

	if( !tex )
	{
		fprintf( stderr,
		  "SDL_CreateTextureFromSurface: %s\n",
		  SDL_GetError( ) );
		return ERR_SDL_FAIL;
	}

	g->tex   = tex;
	g->tex_w = 0;
	g->tex_h = 0;

	SDL_QueryTexture( tex, NULL, NULL, (int*)&g->tex_w, (int*)&g->tex_h );

	g->path = malloc( strlen( path ) + 1 );
	assert( g->path != NULL );
	strcpy( g->path, path );

	TTF_CloseFont( fnt );
	SDL_FreeSurface( surf );
	surf = NULL;

	return ERR_SUCCESS;
}

#endif /* 0 */
