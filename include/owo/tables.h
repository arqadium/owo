/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2020 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC_API__OWO_TABLES_H
#define INC_API__OWO_TABLES_H

#include <owo/mainloop.h>
#include <owo/media.h>
#include <owo/utility.h>
#include <unilib/geometry.h>

UNI_API owo_ntt_t owo_new_nttid( struct owo_state* );
UNI_API int owo_check_nttid( struct owo_state*, owo_ntt_t );
UNI_API void owo_del_nttid( struct owo_state*, owo_ntt_t );

UNI_API int owo_add_rast( struct owo_state*, owo_ntt_t, struct owo_raster );
UNI_API int owo_add_nomlw( struct owo_state*, owo_ntt_t, struct bound2 );
UNI_API int owo_add_intlw( struct owo_state*, owo_ntt_t, struct bound2 );
UNI_API int owo_add_xypos( struct owo_state*, owo_ntt_t, struct point2 );
UNI_API int owo_add_zindex( struct owo_state*, owo_ntt_t, s32 );
UNI_API int owo_add_text( struct owo_state*, owo_ntt_t, const char* );

UNI_API struct owo_raster* owo_get_rast( struct owo_state*, owo_ntt_t, int );
UNI_API struct bound2* owo_get_nomlw( struct owo_state*, owo_ntt_t, int );
UNI_API struct bound2* owo_get_intlw( struct owo_state*, owo_ntt_t, int );
UNI_API struct point2* owo_get_xypos( struct owo_state*, owo_ntt_t, int );
UNI_API s32* owo_get_zindex( struct owo_state*, owo_ntt_t, int );
UNI_API const char** owo_get_text( struct owo_state*, owo_ntt_t, int );

UNI_API int owo_del_rast( struct owo_state*, owo_ntt_t );
UNI_API int owo_del_nomlw( struct owo_state*, owo_ntt_t );
UNI_API int owo_del_intlw( struct owo_state*, owo_ntt_t );
UNI_API int owo_del_xypos( struct owo_state*, owo_ntt_t );
UNI_API int owo_del_zindex( struct owo_state*, owo_ntt_t );
UNI_API int owo_del_text( struct owo_state*, owo_ntt_t );

#endif /* INC_API__OWO_TABLES_H */
