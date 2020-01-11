/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC_API__OWO_MAINLOOP_H
#define INC_API__OWO_MAINLOOP_H

/* Nominal screen resolution */
#define OWO_NOM_RES_L 360
#define OWO_NOM_RES_W 640

#include <stddef.h>

#include <owo/media.h>
#include <owo/options.h>
#include <unilib/decl.h>
#include <unilib/geometry.h>
#include <unilib/shand.h>

struct owo_state;

typedef u32 owo_ntt_t;

typedef void ( *PFN_event_cb )( struct owo_state* );

UNI_API void owo_get_rast( struct owo_state*, unsigned, struct owo_raster** );
UNI_API void owo_del_tex_cache( struct owo_state* );
UNI_API void owo_upd8_tex_cache( struct owo_state* );
UNI_API void owo_upd8_zindex_order( struct owo_state* );
UNI_API int owo_mainloop( struct owo_state* );

#endif /* INC_API__OWO_MAINLOOP_H */
