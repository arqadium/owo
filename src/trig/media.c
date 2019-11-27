/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#include <assert.h>
#include <stdio.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

#include <trig/mainloop.h>
#include <trig/err.h>
#include <trig/options.h>

/*
 *	load image data from a file into memory as a 32-bit RGBA bitmap
 */

int read_imgf( const char *fpath, struct raster *ret)
{
	/* create renderer, use SDL_image to load onto surf, render to texture */
	return 0;
}

/** ============================ F U N C T I O N ============================ *
 * TITLE:       Load Image
 * DESCRIPTION: Helper to load graphics
 */

err_t load_image_file( game_state_t* s, const char* path, gfx_t* gfx )
{
	SDL_Texture* tex;
	SDL_Surface* surf;

	if( !s || !path || !gfx )
	{
		return ERR_NULLREF;
	}

	surf = IMG_Load( path );

	if( !surf )
	{
		fprintf( stderr, "IMG_Load: %s\n", IMG_GetError( ) );
		return ERR_SDLIMG_FAIL;
	}

	tex = SDL_CreateTextureFromSurface( s->renderer, surf );

	if( !tex )
	{
		fprintf( stderr,
		  "SDL_CreateTextureFromSurface: %s\n",
		  SDL_GetError( ) );
		return ERR_SDL_FAIL;
	}

	gfx->tex   = tex;
	gfx->tex_w = surf->w;
	gfx->tex_h = surf->h;

	gfx->path = malloc( strlen( path ) + 1 );
	assert( gfx->path != NULL );
	strcpy( gfx->path, path );

	SDL_FreeSurface( surf );
	surf = NULL;

	return ERR_SUCCESS;
}

err_t register_gfx( game_state_t* s, gfx_t* g )
{

	int i, alloc;

	if( !s || !g )
	{
		return ERR_NULLREF;
	}

	alloc = -1;

	for( i = 0; i < s->gfxs_sz; ++i )
	{
		if( s->gfxs[i] == NULL )
		{
			alloc = i;
			break;
		}
	}

	if( alloc == -1 )
	{
		gfx_t** newgfx =
		  realloc( s->gfxs, sizeof( gfx_t* ) * ( s->gfxs_sz + 1 ) );
		assert( newgfx != NULL );
		s->gfxs = newgfx;
		alloc   = s->gfxs_sz++;
	}

	s->gfxs[alloc] = g;

	s->gfxs[alloc]->tex = g->tex;
	s->gfxs[alloc]->srcrect.w =
	  g->srcrect.w_isset ? g->srcrect.w : g->tex_w;
	s->gfxs[alloc]->srcrect.h =
	  g->srcrect.h_isset ? g->srcrect.h : g->tex_h;
	s->gfxs[alloc]->dstrect.w =
	  g->dstrect.w_isset ? g->dstrect.w : g->tex_w;
	s->gfxs[alloc]->dstrect.h =
	  g->dstrect.h_isset ? g->dstrect.h : g->tex_h;

	s->gfxs[alloc]->srcrect.x = g->srcrect.x_isset ? g->srcrect.x : 0;
	s->gfxs[alloc]->srcrect.y = g->srcrect.y_isset ? g->srcrect.y : 0;
	s->gfxs[alloc]->dstrect.x = g->dstrect.x_isset ? g->dstrect.x : 0;
	s->gfxs[alloc]->dstrect.y = g->dstrect.y_isset ? g->dstrect.y : 0;

	assert( s->gfxs[alloc] != NULL );

	return ERR_SUCCESS;
}

void unload_gfx( gfx_t** gfx )
{
	gfx_t* g = *gfx;
	SDL_DestroyTexture( g->tex );
	free( g->path );
	g->path = NULL;
	g->tex  = NULL;
	free( *gfx );
	*gfx = NULL;
}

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

/** ============================ F U N C T I O N
 * ============================ TITLE:       Audio DESCRIPTION: Helper to
 * decode and play audio
 */

/** ============================ F U N C T I O N
 * ============================ TITLE:       Video DESCRIPTION: Helper to
 * decode and play video
 */

#if 0
err_t load_video( game_state_t* s, const char* path, vid_t* vid )
{
	if( !s || !path || !vid )
	{
		return ERR_NULLREF;
	}
}
#endif
