/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#ifndef OPTIONS_H
#define OPTIONS_H

typedef struct key_config
{
	short gen_key_up, gen_key_down, gen_key_left, gen_key_right, gen_key_a,
		gen_key_b, gen_key_y, gen_key_x, gen_key_select, gen_key_start,
		gen_key_l, gen_key_r;
} key_config_t;

typedef struct game_options
{
	key_config_t key_config;
	SDL_Rect game_res;
} game_options_t;

extern const key_config_t default_keys;
extern const SDL_Rect default_resolution;

#endif
