/*********************************************************************\
 *                         Thoth Game Engine                         *
 *                                                                   *
 *               Copyright (C) 2019-2024 ARQADIUM LLC.               *
 *                        All rights reserved                        *
\*********************************************************************/

#define _POSIX_C_SOURCE 200809L
#include <GL/glut.h>
#include <GL/gl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <hn/types/base.h>
#include <hn/types/int.h>
#include <owo/init.h>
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
};

void _glut_init( struct owo_state * s, int ac, char * av[] )
{
	setenv( "DISPLAY", ":0", FALSE );

	glutInit( &ac, av );
	glutInitDisplayMode( GLUT_RGBA );
	glutInitWindowSize( (int)( NOMINAL_WIDTH * s->scale_fac ),
		(int)( NOMINAL_HEIGHT * s->scale_fac ) );
	glutCreateWindow( (const char *)&( s->win_title ) );
}

struct owo_state * owo_init( const struct owo_init_opts opts )
{
	struct owo_state * const r = calloc( 1, sizeof *r );

	if( opts.win_title != NULL )
	{
		const ptri win_title_sz =
			strlen( (const char *)opts.win_title );

		memcpy( &( r->win_title ),
			opts.win_title,
			win_title_sz >= 256 ? 255 : win_title_sz );
	}
	else
	{
		strcpy( (char *)&( r->win_title ),
			"Thoth Game Engine" );
	}

	r->scale_fac = opts.scale_fac == 0 ? 1 : opts.scale_fac;

	return r;
}

int main( int ac, char * av[] )
{
	u8 texDat[64];
	ptri i;
	GLuint tex;
	const struct owo_init_opts init_opts = { NULL, 2 };
	struct owo_state * const s           = owo_init( init_opts );

	_glut_init( s, ac, av );

	for( i = 0; i < 64; ++i )
	{
		texDat[i] = ( ( i + ( i / 8 ) ) % 2 ) * 128 + 127;
	}

	glGenTextures( 1, &tex );
	glBindTexture( GL_TEXTURE_2D, tex );
	glTexParameteri(
		GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST );
	glTexParameteri(
		GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST );
	glTexImage2D( GL_TEXTURE_2D,
		0,
		GL_LUMINANCE,
		8,
		8,
		0,
		GL_LUMINANCE,
		GL_UNSIGNED_BYTE,
		texDat );
	glBindTexture( GL_TEXTURE_2D, 0 );

	glMatrixMode( GL_PROJECTION );
	glOrtho( 0, 800, 0, 600, -1, 1 );
	glMatrixMode( GL_MODELVIEW );

	glClear( GL_COLOR_BUFFER_BIT );
	glBindTexture( GL_TEXTURE_2D, tex );
	glEnable( GL_TEXTURE_2D );
	glBegin( GL_QUADS );
	glTexCoord2i( 0, 0 );
	glVertex2i( 100, 100 );
	glTexCoord2i( 0, 1 );
	glVertex2i( 100, 500 );
	glTexCoord2i( 1, 1 );
	glVertex2i( 500, 500 );
	glTexCoord2i( 1, 0 );
	glVertex2i( 500, 100 );
	glEnd( );
	glDisable( GL_TEXTURE_2D );
	glBindTexture( GL_TEXTURE_2D, 0 );
	glFlush( );

	/* pause so you can see what just happened */
	getchar( );

	return 0;
}
