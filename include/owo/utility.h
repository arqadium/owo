/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2020 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC_API__OWO_UTILITY_H
#define INC_API__OWO_UTILITY_H

/* Nominal screen resolution */
#define OWO_NOM_RES_L 360
#define OWO_NOM_RES_W 640

#include <owo/mainloop.h>
#include <unilib/decl.h>
#include <unilib/shand.h>

typedef u32 owo_ntt_t;

UNI_API void owo_del_tex_cache( struct owo_state* );
UNI_API void owo_upd8_tex_cache( struct owo_state* );
UNI_API void owo_fix_zorder( struct owo_state* );

#endif /* INC_API__OWO_UTILITY_H */
