/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2021 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#include <owo/events.h>
#include <SDL2/SDL.h>
#include <uni/decl.h>
#include <uni/err.h>
#include <tes/program.h>

#include "mainloop.h"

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

TES_STATIC unsigned push_event2( unsigned iv, void * s_ )
{
	volatile unsigned iv_ = iv;
	struct owo_state * s  = s_;

	SDL_SemWait( s->event_s.sem1 );

	if( SDL_LockMutex( s->event_s.mut ) == 0 )
	{
		s->event_s.e.user.data2 = s;

		SDL_UnlockMutex( s->event_s.mut );
	}
	else
	{
		return 1;
	}

	iv_ += 2;

	SDL_SemPost( s->event_s.sem2 );

	return 0;
}

TES_STATIC unsigned push_event1( unsigned iv, void * s_ )
{
	volatile unsigned iv_ = iv;
	struct owo_state * s  = s_;

	if( SDL_LockMutex( s->event_s.mut ) == 0 )
	{
		s->event_s.e.type       = SDL_USEREVENT;
		s->event_s.e.user.code  = 1;
		s->event_s.e.user.data1 = (void *)s->event_s.cb;

		s->event_s.cb = NULL;

		SDL_UnlockMutex( s->event_s.mut );
	}
	else
	{
		return 1;
	}

	iv_ += 2;

	SDL_SemPost( s->event_s.sem1 );
	SDL_SemWait( s->event_s.sem2 );

	if( SDL_LockMutex( s->event_s.mut ) == 0 )
	{
		SDL_PushEvent( &( s->event_s.e ) );
		SDL_UnlockMutex( s->event_s.mut );
	}
	else
	{
		return 1;
	}

	return 0;
}

int owo_event_push( PFN_event_cb cb, struct owo_state * s, u32 delay )
{
	if( s->event_s.sem1 == NULL || s->event_s.sem2 == NULL )
	{
		s->event_s.sem1 = SDL_CreateSemaphore( 1 );
		s->event_s.sem2 = SDL_CreateSemaphore( 1 );
	}

	if( s->event_s.mut == NULL )
	{
		s->event_s.mut = SDL_CreateMutex( );
	}

	if( SDL_LockMutex( s->event_s.mut ) == 0 )
	{
		s->event_s.cb = cb;
	}
	else
	{
		return 1;
	}

	SDL_UnlockMutex( s->event_s.mut );

	SDL_AddTimer( delay, push_event1, s );
	SDL_AddTimer( delay, push_event2, s );

	return 0;
}
