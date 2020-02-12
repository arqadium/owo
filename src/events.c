/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#include <owo/events.h>
#include <owo/mainloop.h>
#include <SDL2/SDL.h>
#include <unilib/err.h>
#include <tes/program.h>

/* This events system is a clean build on top of the event queue built into
 * SDL2.
 * SDL’s event system presents a shortcoming: for a system that can queue
 * SDL_Events and use SDL_AddTimer for timing them, the caller is limited to
 * passing one pointer’s size of data as a single argument. This is a problem
 * because our engine passes two pointers: one pointer to the function to
 * call, and one pointer to the struct owo_state*. To resolve this delimma,
 * we had to either (1) conjure a memory management system that would do
 * thread-safe heap allocations for structs containing both of these pointers,
 * or (2) pass the arguments through the call stack in some other way.
 *
 * Implementing such thread-safe heap management amounted to a complete rework
 * of SDL’s event system, as did the messier alternative of tweaking function
 * signatures to take more than one user argument. There was no way user state
 * could be stored statically without keeping queues and stuff SDL already
 * provided. We chose to do something a little more creative: use two timers
 * in the body of our provided function, synchronise their execution with
 * semaphores, and synchronise the data with a mutex.
 *
 * While this approach uses static variables, it should still perform well
 * because of the coincidence of timing: both timers are added right after
 * another, so the runtime will keep them in close temporal proximity. The
 * functions they will fire and call synchronise no matter which one fires
 * first.
 */

TES_STATIC SDL_sem* sem1  = NULL;
TES_STATIC SDL_sem* sem2  = NULL;
TES_STATIC SDL_mutex* mut = NULL;

TES_STATIC SDL_Event e;

TES_STATIC unsigned push_event2( unsigned iv, void* s )
{
	SDL_SemWait( sem1 );
	volatile unsigned iv_ = iv;

	if( SDL_LockMutex( mut ) == 0 )
	{
		e.user.data2 = s;

		SDL_UnlockMutex( mut );
	}
	else
	{
		return 1;
	}

	iv_ += 2;

	SDL_SemPost( sem2 );

	return 0;
}

TES_STATIC unsigned push_event1( unsigned iv, void* cb )
{
	volatile unsigned iv_ = iv;

	if( SDL_LockMutex( mut ) == 0 )
	{
		e.type       = SDL_USEREVENT;
		e.user.code  = 1;
		e.user.data1 = cb;

		SDL_UnlockMutex( mut );
	}
	else
	{
		return 1;
	}

	iv_ += 2;

	SDL_SemPost( sem1 );
	SDL_SemWait( sem2 );

	if( SDL_LockMutex( mut ) == 0 )
	{
		SDL_PushEvent( &e );
		SDL_UnlockMutex( mut );
	}
	else
	{
		return 1;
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
