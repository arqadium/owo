/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#include <owo/options.h>

#include <SDL2/SDL.h>

const struct owo_keycfg owo_default_keys = {
   SDLK_w, /* up */
   SDLK_s, /* down */
   SDLK_a, /* left */
   SDLK_d, /* right */
   SDLK_l, /* A */
   SDLK_k, /* B */
   SDLK_i, /* X */
   SDLK_j, /* Y */
   SDLK_f, /* Select */
   SDLK_h, /* Start */
   SDLK_q, /* L */
   SDLK_p, /* R */
   SDLK_w, /* ZL */
   SDLK_o, /* ZR */
   SDLK_EQUALS, /* plus */
   SDLK_MINUS /* minus */
};

const struct bound2 owo_default_res = {1280, 720};
