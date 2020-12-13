/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2020 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#include <tes/battery.h>

#include <owo/events.h>
#include <SDL2/SDL.h>

static SDL_mutex* mut = NULL;
static int timer_on   = 0;

static void set_timer( void )
{
	if( SDL_LockMutex( mut ) == 0 )
	{
		timer_on = 1;

		SDL_UnlockMutex( mut );
	}
}

static void reset_timer( void )
{
	if( SDL_LockMutex( mut ) == 0 )
	{
		timer_on = 0;

		SDL_UnlockMutex( mut );
	}
}

void event2( struct owo_state* s )
{
	TES_ASSERT_NE( s, NULL );
	TES_ASSERT_EQ( s, (void*)1 );
	reset_timer( );
}

void event1( struct owo_state* s )
{
	tes_println( "initial event fired!" );

	set_timer( );

	owo_event_push( event2, s, 2000 );
}

TES_OPEN( );

struct owo_state* s;
SDL_Window* win;
SDL_Renderer* ren;
SDL_Surface* surf;
SDL_Texture* image;

SDL_Init( SDL_INIT_TIMER | SDL_INIT_VIDEO );

win   = SDL_CreateWindow( "TES:mainloop",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        640,
        360,
        SDL_WINDOW_ALLOW_HIGHDPI );
ren   = SDL_CreateRenderer( win, 0, SDL_RENDERER_ACCELERATED );
surf  = SDL_LoadBMP( "share/testcard.bmp" );
image = SDL_CreateTextureFromSurface( ren, surf );

SDL_FreeSurface( surf );
surf = NULL;

if( mut == NULL )
{
	mut = SDL_CreateMutex( );

	TES_ASSERT_NE( mut, NULL );
}

s = (void*)1; /* fake it out */

owo_event_push( event1, s, 50 );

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
		case SDL_KEYDOWN:
			if( timer_on > 0 )
			{
				/* test failed */
				tes_println(
					"*** interactive failure on next line ***" );
				TES_ASSERT_NE( 1, 1 );
				reset_timer( );
				exit = 1;
			}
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

	SDL_RenderClear( ren );

	if( timer_on > 0 )
	{
		SDL_RenderCopy( ren, image, NULL, NULL );
	}

	SDL_RenderPresent( ren );
}

reset_timer( );

SDL_DestroyTexture( image );
SDL_DestroyMutex( mut );
SDL_DestroyRenderer( ren );
SDL_DestroyWindow( win );
SDL_Quit( );

TES_CLOSE( );
