/*********************************************************************\
 *                         Thoth Game Engine                         *
 *                                                                   *
 *               Copyright (C) 2019-2024 ARQADIUM LLC.               *
 *                        All rights reserved                        *
\*********************************************************************/

#ifdef __OBJC__

#import <Cocoa/Cocoa.h>

#include "glad.h"

@interface owo_cocoa_openglview : NSOpenGLView
{
}

- (id)init;
- (void)draw;

@end

#endif /* __OBJC__ */
