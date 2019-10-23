/*****************************************************************************\
 *                                                                           *
 *                               BLAST TRIGGER                               *
 *                                  A 2D RPG                                 *
 *                                                                           *
 *                    Copyright © Arqadium LLC (@arqadium).                  *
 *                                                                           *
\*****************************************************************************/

#ifndef MAIN_H
#define MAIN_H

#define NOM_RES_W 640
#define NOM_RES_H 360

typedef struct game_state game_state_t;

#include <SDL2/SDL.h>

#include <trig/media.h>
#include <trig/options.h>

typedef void ( *main_callback_t )( game_state_t* );

struct game_state
{
	SDL_Window* window;
	SDL_Renderer* renderer;
	SDL_Surface* surf;

	game_options_t opts;
	gfx_t** gfxs;
	size_t gfxs_sz;

	const char* game_name;
};

typedef struct cb_oneshot_init
{
	main_callback_t cb;
	char fired;
} cb_oneshot_init_t;

typedef void ( *cb_fini_t )( game_state_t* );

enum
{
	TRIG_CB_CODE_NONE = 0,
	TRIG_CB_CODE_ONESHOT
};

#endif
