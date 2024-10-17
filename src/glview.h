/*********************************************************************\
 *                         Thoth Game Engine                         *
 *                                                                   *
 *               Copyright (C) 2019-2024 ARQADIUM LLC.               *
 *                        All rights reserved                        *
\*********************************************************************/

#ifndef INC__OWO_GLVIEW_H
#define INC__OWO_GLVIEW_H

#import <Cocoa/Cocoa.h>

#include "glad.h"

@interface OwoOpenGLView : NSOpenGLView
{
	GLuint shader;
	GLuint verarr;
	GLuint verbuf;

	GLint pos_uniform;
	GLint col_attrib;
	GLint pos_attrib;
}
- (void) drawRect: (NSRect) bounds;
@end

#endif /* INC__OWO_GLVIEW_H */
