/*********************************************************************\
 *                         Thoth Game Engine                         *
 *                                                                   *
 *               Copyright (C) 2019-2024 ARQADIUM LLC.               *
 *                        All rights reserved                        *
\*********************************************************************/

#define _POSIX_C_SOURCE 200809L
#include <glad.h>
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <hn/types/base.h>
#include <hn/types/int.h>
#include <owo/init.h>
#include <owo/log.h>
#include <owo/options.h>

enum
{
	MAX_WIN_TITLE  = 256,
	NOMINAL_WIDTH  = 424,
	NOMINAL_HEIGHT = 240
};

struct owo_state
{
	chr win_title[MAX_WIN_TITLE];
	u32 scale_fac;
	SDL_Window * win;
	SDL_Renderer * ren;
	SDL_GLContext gl;
};

struct owo_state * owo_init( const struct owo_init_opts opts )
{
	struct owo_state * const ret = calloc( 1, sizeof *ret );

	if( !ret )
	{
		return NULL;
	}

	if( opts.win_title != NULL )
	{
		const ptri win_title_sz = strlen( opts.win_title );

		memcpy( &( ret->win_title ),
			opts.win_title,
			win_title_sz >= MAX_WIN_TITLE
				? MAX_WIN_TITLE - 1
				: win_title_sz );
	}
	else
	{
		strcpy( ret->win_title, "Thoth Game Engine" );
	}

	ret->scale_fac = opts.scale_fac == 0 ? 1 : opts.scale_fac;

	return ret;
}

int main( int ac, char * av[] )
{
	const struct owo_init_opts init_opts = { NULL, 2 };
	struct owo_state * const s           = owo_init( init_opts );
	int maj, min, running = 1;
	SDL_Event event;

	SDL_Init( SDL_INIT_EVERYTHING );

	s->win = SDL_CreateWindow( "",
		0,
		0,
		0,
		0,
		SDL_WINDOW_ALLOW_HIGHDPI | SDL_WINDOW_HIDDEN |
			SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE );
	s->gl  = SDL_GL_CreateContext( s->win );
	SDL_SetWindowSize( s->win,
		s->scale_fac * NOMINAL_WIDTH,
		s->scale_fac * NOMINAL_HEIGHT );
	SDL_SetWindowPosition( s->win,
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED );
	SDL_SetWindowTitle( s->win, s->win_title );
	SDL_ShowWindow( s->win );
	SDL_GL_SetAttribute( SDL_GL_CONTEXT_MAJOR_VERSION, 1 );
	SDL_GL_SetAttribute( SDL_GL_CONTEXT_MINOR_VERSION, 4 );

	gladLoadGLLoader( SDL_GL_GetProcAddress );

	SDL_GL_GetAttribute( SDL_GL_CONTEXT_MAJOR_VERSION, &maj );
	SDL_GL_GetAttribute( SDL_GL_CONTEXT_MINOR_VERSION, &min );

	OWO_DEBUG( "OpenGL major version: %d", maj );
	OWO_DEBUG( "OpenGL minor version: %d", min );

	glClearColor( 0.0f, 0.0f, 0.0f, 1.0f );

	while( running )
	{
		while( SDL_PollEvent( &event ) )
		{
			if( event.type == SDL_QUIT )
			{
				running = 0;
			}

			if( event.type == SDL_KEYDOWN )
			{
				switch( event.key.keysym.sym )
				{
				case SDLK_ESCAPE:
					running = 0;
					break;
				default:
					break;
				}
			}

			if( event.type == SDL_WINDOWEVENT )
			{
				if( event.window.event ==
					SDL_WINDOWEVENT_SIZE_CHANGED )
				{
					glViewport( 0,
						0,
						event.window.data1,
						event.window.data2 );
				}
			}
		}
		glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
		SDL_GL_SwapWindow( s->win );
	}

	return EXIT_SUCCESS;
}
