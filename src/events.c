/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#include <owo/events.h>

#include <SDL2/SDL.h>

struct owo_event
{
	SDL_Event e;
};

UNI_API UNI_OPTIONP( owo_event ) owo_event_init( const struct owo_event_initopts* opts )
{
	UNI_OPTIONP( owo_event ) ret;

	ASSERT_NOP( opts != NULL, ret);

	ret.is = 1;
	ret.val = malloc( sizeof(struct owo_event ));
	ASSERT_NOP(ret.val != NULL,ret);

	ret.val->e.type = SDL_USEREVENT;
	ret.val->e.user.code = 1;
	ret.val->e.user.data1 = opts->init_cb;
	ret.val->e.user.data2 = s;
}

UNI_API void owo_event_push( struct owo_event* ev )
{
	ASSERT_RET( ev != NULL );

	SDL_PushEvent( &(ev->e));
}
