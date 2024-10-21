/*********************************************************************\
 *                         Thoth Game Engine                         *
 *                                                                   *
 *               Copyright (C) 2019-2024 ARQADIUM LLC.               *
 *                        All rights reserved                        *
\*********************************************************************/

#import "glview.h"

@implementation owo_cocoa_openglview

- (id)init
{
	NSOpenGLPixelFormatAttribute pelfmt_attr[] = {
		NSOpenGLPFAOpenGLProfile,
		NSOpenGLProfileVersionLegacy,
		NSOpenGLPFAColorSize,
		24,
		NSOpenGLPFAAlphaSize,
		8,
		NSOpenGLPFADoubleBuffer,
		NSOpenGLPFAAccelerated,
		0 };
	NSOpenGLPixelFormat * pelfmt = [[[NSOpenGLPixelFormat alloc]
		initWithAttributes:pelfmt_attr] autorelease];

	[self setView:[[[NSOpenGLView alloc]
			      initWithFrame:[[[self window]
						    contentView]
						    bounds]
				pixelFormat:pelfmt] autorelease]];

	[[[self window] contentView] addSubview:[self view]];

	[self setWantsBestResolutionOpenGLSurface:YES];
	[[[self view] openGLContext] makeCurrentContext];
}

@end
