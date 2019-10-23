/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#include <SDL2/SDL.h>

#include <trig/options.h>

const key_config_t default_keys = {.gen_key_up = SDLK_w,
	.gen_key_down                               = SDLK_s,
	.gen_key_left                               = SDLK_a,
	.gen_key_right                              = SDLK_d,
	.gen_key_a                                  = SDLK_l,
	.gen_key_b                                  = SDLK_k,
	.gen_key_y                                  = SDLK_j,
	.gen_key_x                                  = SDLK_i,
	.gen_key_select                             = SDLK_f,
	.gen_key_start                              = SDLK_h,
	.gen_key_l                                  = SDLK_q,
	.gen_key_r                                  = SDLK_o};

const SDL_Rect default_resolution = {
	SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 1280, 720};
