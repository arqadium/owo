/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

/** =========================== ERROR HEADER =============================== *
 * Game Errors Header
 */

#ifndef ERR_H
#define ERR_H

typedef enum
{
	ERR_SUCCESS = 0,
	ERR_NULLREF,
	ERR_SDL_FAIL,
	ERR_SDLIMG_FAIL,
	ERR_SDLTTF_FAIL,
	ERR_THEORAPLAY_FAIL
} err_t;

#endif
