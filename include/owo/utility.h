/*********************************************************************\
 *                         Thoth Game Engine                         *
 *                                                                   *
 *               Copyright (C) 2019-2024 ARQADIUM LLC.               *
 *                        All rights reserved                        *
\*********************************************************************/

#ifndef INC_API__OWO_UTILITY_H
#define INC_API__OWO_UTILITY_H

/* Nominal screen resolution */
#define OWO_NOM_RES_L 240
#define OWO_NOM_RES_W 424

#include <hn/types/int.h>

#include <owo/mainloop.h>

typedef u32 owo_ntt_t;

void owo_del_tex_cache( struct owo_state * );
int owo_upd8_tex_cache( struct owo_state * );
void owo_fix_zorder( struct owo_state * );

#endif /* INC_API__OWO_UTILITY_H */
