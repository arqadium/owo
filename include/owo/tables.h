/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2021 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC_API__OWO_TABLES_H
#define INC_API__OWO_TABLES_H

#include <owo/mainloop.h>
#include <owo/media.h>
#include <owo/utility.h>
#include <uni/types/geo.h>

owo_ntt_t owo_new_nttid( struct owo_state * );
int owo_check_nttid( struct owo_state *, owo_ntt_t );
void owo_del_nttid( struct owo_state *, owo_ntt_t );

int owo_add_rast( struct owo_state *, owo_ntt_t, struct owo_raster );
int owo_add_nomlw( struct owo_state *, owo_ntt_t, struct bound2 );
int owo_add_intlw( struct owo_state *, owo_ntt_t, struct bound2 );
int owo_add_xypos( struct owo_state *, owo_ntt_t, struct point2 );
int owo_add_zindex( struct owo_state *, owo_ntt_t, s32 );
int owo_add_text( struct owo_state *, owo_ntt_t, const char * );

struct owo_raster * owo_get_rast( struct owo_state *, owo_ntt_t, int );
struct bound2 * owo_get_nomlw( struct owo_state *, owo_ntt_t, int );
struct bound2 * owo_get_intlw( struct owo_state *, owo_ntt_t, int );
struct point2 * owo_get_xypos( struct owo_state *, owo_ntt_t, int );
s32 * owo_get_zindex( struct owo_state *, owo_ntt_t, int );
const char ** owo_get_text( struct owo_state *, owo_ntt_t, int );

int owo_del_rast( struct owo_state *, owo_ntt_t );
int owo_del_nomlw( struct owo_state *, owo_ntt_t );
int owo_del_intlw( struct owo_state *, owo_ntt_t );
int owo_del_xypos( struct owo_state *, owo_ntt_t );
int owo_del_zindex( struct owo_state *, owo_ntt_t );
int owo_del_text( struct owo_state *, owo_ntt_t );

#endif /* INC_API__OWO_TABLES_H */
