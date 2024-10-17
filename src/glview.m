/*********************************************************************\
 *                         Thoth Game Engine                         *
 *                                                                   *
 *               Copyright (C) 2019-2024 ARQADIUM LLC.               *
 *                        All rights reserved                        *
\*********************************************************************/

#import "glview.h"

#include "glad.h"

@implementation OwoOpenGLView

- ( void ) drawRect: ( NSRect ) bounds
{
	glClearColor( 0, 0, 0, 0 );
	glClear( GL_COLOR_BUFFER_BIT );
	drawAnObject( );
	glFlush( );
}

@end
