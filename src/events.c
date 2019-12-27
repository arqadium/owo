/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#include <owo/events.h>

#include <SDL2/SDL.h>
#include <unilib/err.h>

static SDL_sem* sem1  = NULL;
static SDL_sem* sem2  = NULL;
static SDL_mutex* mut = NULL;

static SDL_Event e;

static unsigned push_event2( unsigned iv, void* s )
{
	SDL_SemWait( sem1 );

	if( SDL_LockMutex( mut ) == 0 )
	{
		e.user.data2 = s;

		SDL_UnlockMutex( mut );
	}

	SDL_SemPost( sem2 );

	return 0;
}

static unsigned push_event1( unsigned iv, void* cb )
{
	if( SDL_LockMutex( mut ) == 0 )
	{
		e.type       = SDL_USEREVENT;
		e.user.code  = 1;
		e.user.data1 = cb;

		SDL_UnlockMutex( mut );
	}

	SDL_SemPost( sem1 );
	SDL_SemWait( sem2 );

	if( SDL_LockMutex( mut ) == 0 )
	{
		SDL_PushEvent( &e );
		SDL_UnlockMutex( mut );
	}

	return 0;
}

UNI_API int owo_event_push(
   PFN_event_cb cb, struct owo_state* s, unsigned delay )
{
	ASSERT_RETNEG1( cb != NULL );
	ASSERT_RETNEG1( s != NULL );

	if( sem1 == NULL || sem2 == NULL )
	{
		sem1 = SDL_CreateSemaphore( 1 );
		ASSERT_RETNEG1( sem1 != NULL );
		sem2 = SDL_CreateSemaphore( 1 );
		ASSERT_RETNEG1( sem2 != NULL );
	}

	if( mut == NULL )
	{
		mut = SDL_CreateMutex( );
		ASSERT_RETNEG1( mut != NULL );
	}

	SDL_AddTimer( delay, push_event1, cb );
	SDL_AddTimer( delay, push_event2, s );

	return 0;
}
