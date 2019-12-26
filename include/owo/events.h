/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC_API__OWO_EVENTS_H
#define INC_API__OWO_EVENTS_H

#include <unilib/decl.h>

#define TRIG_DECL_CALLBACK( NAME, FINI ) \
	UNI_STATIC unsigned fire_##NAME( unsigned interval, void* param ) \
	{ \
		SDL_Event ev; \
		ev.type       = SDL_USEREVENT; \
		ev.user.code  = 1; \
		ev.user.data1 = (void*)( &( NAME ) ); \
		ev.user.data2 = param; \
		SDL_PushEvent( &ev ); \
		ev.user.data1 = (void*)( FINI ); \
		ev.user.data2 = param; \
		SDL_PushEvent( &ev ); \
		return 0; \
	} \
	struct _dummy

#endif /* INC_API__OWO_EVENTS_H */
