/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#ifndef MEDIA_H
#define MEDIA_H

#include <SDL2/SDL_ttf.h>

#include <trig/main.h>
#include <trig/err.h>
#include <trig/options.h>

#define SET_EMPTY_RECT( NAME ) \
	do                          \
	{                           \
		NAME.x_isset = 0;        \
		NAME.y_isset = 0;        \
		NAME.w_isset = 0;        \
		NAME.h_isset = 0;        \
	} while( 0 )

#define SET_FULL_RECT( NAME ) \
	do                         \
	{                          \
		NAME.x_isset = 1;       \
		NAME.y_isset = 1;       \
		NAME.w_isset = 1;       \
		NAME.h_isset = 1;       \
	} while( 0 )

#define SET_WH_RECT( NAME ) \
	do                       \
	{                        \
		NAME.x_isset = 0;     \
		NAME.y_isset = 0;     \
		NAME.w_isset = 1;     \
		NAME.h_isset = 1;     \
	} while( 0 )

#define SET_W_RECT( NAME ) \
	do                      \
	{                       \
		NAME.x_isset = 0;    \
		NAME.y_isset = 0;    \
		NAME.w_isset = 1;    \
		NAME.h_isset = 0;    \
	} while( 0 )

#define SET_H_RECT( NAME ) \
	do                      \
	{                       \
		NAME.x_isset = 0;    \
		NAME.y_isset = 0;    \
		NAME.w_isset = 0;    \
		NAME.h_isset = 1;    \
	} while( 0 )

#define SET_XY_RECT( NAME ) \
	do                       \
	{                        \
		NAME.x_isset = 1;     \
		NAME.y_isset = 1;     \
		NAME.w_isset = 0;     \
		NAME.h_isset = 0;     \
	} while( 0 )

typedef struct rect
{
	char x_isset : 1;
	char y_isset : 1;
	char w_isset : 1;
	char h_isset : 1;
	int x, y;
	unsigned w, h;
} rect_t;

typedef struct gfx
{
	SDL_Texture* tex;
	rect_t srcrect;
	rect_t dstrect;
	unsigned tex_w, tex_h;
	unsigned disp_w, disp_h;
	int disp_x, disp_y;
	unsigned w, h;
	char* path;
} gfx_t;

typedef struct vid
{
	SDL_Texture* tex;
	SDL_AudioSpec aud;
} vid_t;

err_t rect_is_all_filled( rect_t*, int* );
err_t rect_is_empty( rect_t*, int* );

err_t load_image_file( game_state_t*, const char*, gfx_t* );
err_t register_gfx( game_state_t*, gfx_t* );
void unload_gfx( gfx_t** );

err_t load_text(
	game_state_t*, const char*, int, const char*, SDL_Color, gfx_t* );

#endif
