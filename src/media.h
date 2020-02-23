/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2020 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC__OWO_MEDIA_H
#define INC__OWO_MEDIA_H

#include <owo/media.h>

#include <SDL2/SDL.h>
#include <unilib/decl.h>

UNI_API void owo_rast2tex( SDL_Renderer*, struct owo_raster*, SDL_Texture** );

#endif /* INC__OWO_MEDIA_H */
