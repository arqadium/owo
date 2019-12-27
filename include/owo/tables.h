/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC_API__OWO_TABLES_H
#define INC_API__OWO_TABLES_H

#include <owo/mainloop.h>
#include <owo/media.h>
#include <unilib/geometry.h>

UNI_API unsigned owo_new_nttid( struct owo_state* );
UNI_API int owo_check_nttid( struct owo_state*, unsigned );
UNI_API void owo_del_nttid( struct owo_state*, unsigned );
UNI_API void owo_free_nttid( struct owo_state*, unsigned );

UNI_API int owo_tbl_add_rast(
   struct owo_state*, struct owo_raster*, unsigned );
#if 0
UNI_API int owo_tbl_add_vect( struct owo_state*, struct pvdata*, unsigned );
#endif
UNI_API int owo_tbl_add_nomlw( struct owo_state*, struct bound2*, unsigned );
UNI_API int owo_tbl_add_intlw( struct owo_state*, struct bound2*, unsigned );
UNI_API int owo_tbl_add_xypos( struct owo_state*, struct point2*, unsigned );
UNI_API int owo_tbl_add_zindex( struct owo_state*, int*, unsigned );
UNI_API int owo_tbl_add_text( struct owo_state*, const char**, unsigned );

UNI_API void owo_tbl_del_rast( struct owo_state*, unsigned );
#if 0
UNI_API void owo_tbl_del_vect( struct owo_state*, unsigned );
#endif
UNI_API void owo_tbl_del_nomlw( struct owo_state*, unsigned );
UNI_API void owo_tbl_del_intlw( struct owo_state*, unsigned );
UNI_API void owo_tbl_del_xypos( struct owo_state*, unsigned );
UNI_API void owo_tbl_del_zindex( struct owo_state*, unsigned );
UNI_API void owo_tbl_del_text( struct owo_state*, unsigned );

#endif /* INC_API__OWO_TABLES_H */
