/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2021 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#include <tes/battery.h>

#include <owo/events.h>
#include <SDL2/SDL.h>

#include "mainloop.h"

void event2( struct owo_state* s )
{
	tes_println( "250 milliseconds later...\n... %s!",
		s->event_s.cb == NULL ? "and the argument is intact"
				      : "but the argument got corrupted" );
}

void event1( struct owo_state* s )
{
	tes_println( "event fired!" );

	owo_event_push( event2, s, 250 );
}

TES_OPEN( );

struct owo_state s;
SDL_Init( SDL_INIT_TIMER | SDL_INIT_EVENTS );

s.event_s.sem1 = NULL;
s.event_s.sem2 = NULL;
s.event_s.mut  = NULL;
s.event_s.cb   = NULL;

owo_event_push( event1, &s, 50 );

for( ;; )
{
	SDL_Event ev;
	int exit;

	exit = 0;

	while( SDL_PollEvent( &ev ) )
	{
		switch( ev.type )
		{
		case SDL_QUIT:
			fprintf( stdout, "\n" );
			fprintf( stderr, "\n" );
			fflush( stdout );
			fflush( stderr );
			exit = 1;
			break;
		case SDL_USEREVENT:
			if( ev.user.code == 1 )
			{
				void ( *p )( void* ) =
					(void ( * )( void* ))ev.user.data1;
				TES_ASSERT_NE( ev.user.data1, NULL );
				p( ev.user.data2 );
			}
		default:
			break;
		}
	}

	if( exit )
	{
		break;
	}
}

SDL_Quit( );

TES_CLOSE( );
