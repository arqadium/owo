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

typedef int ( *PFN_owo_tbl_ntt_filter )( owo_ntt_t, void*, ptri );

struct owo_tbl_ntt
{
	owo_ntt_t* ntt_ids;
	void* elems;
	ptri elems_ct;
	ptri elems_cap;
	ptri elem_sz;
};

UNI_API struct owo_tbl_ntt owo_tbl_ntt_init( ptri, ptri );
UNI_API void owo_tbl_ntt_fini( struct owo_tbl_ntt );
UNI_API ptri owo_tbl_ntt_getelemsz( struct owo_tbl_ntt );
UNI_API void* owo_tbl_ntt_readone( struct owo_tbl_ntt, owo_ntt_t );
UNI_API struct uni_vec owo_tbl_ntt_select(
   struct owo_tbl_ntt, PFN_owo_tbl_ntt_filter );
UNI_API void* owo_tbl_ntt_first( struct owo_tbl_ntt, PFN_owo_tbl_ntt_filter );
UNI_API struct owo_tbl_ntt owo_tbl_ntt_reserve( struct owo_tbl_ntt, ptri );
UNI_API struct owo_tbl_ntt owo_tbl_ntt_insert(
   struct owo_tbl_ntt, void*, owo_ntt_t );
UNI_API struct owo_tbl_ntt owo_tbl_ntt_delete( struct owo_tbl_ntt, owo_ntt_t );
UNI_API struct owo_tbl_ntt owo_tbl_ntt_filter(
   struct owo_tbl_ntt, PFN_owo_tbl_ntt_filter );
UNI_API struct owo_tbl_ntt owo_tbl_ntt_merge(
   struct owo_tbl_ntt, struct owo_tbl_ntt );

UNI_API owo_ntt_t owo_new_nttid( struct owo_state* );
UNI_API int owo_check_nttid( struct owo_state*, owo_ntt_t );
UNI_API void owo_del_nttid( struct owo_state*, owo_ntt_t );

UNI_API int owo_tbl_add_rast(
   struct owo_state*, struct owo_raster*, owo_ntt_t );
#if 0
UNI_API int owo_tbl_add_vect( struct owo_state*, struct pvdata*, owo_ntt_t );
#endif
UNI_API int owo_tbl_add_nomlw( struct owo_state*, struct bound2*, owo_ntt_t );
UNI_API int owo_tbl_add_intlw( struct owo_state*, struct bound2*, owo_ntt_t );
UNI_API int owo_tbl_add_xypos( struct owo_state*, struct point2*, owo_ntt_t );
UNI_API int owo_tbl_add_zindex( struct owo_state*, int*, owo_ntt_t );
UNI_API int owo_tbl_add_text( struct owo_state*, const char**, owo_ntt_t );

UNI_API void owo_tbl_del_rast( struct owo_state*, owo_ntt_t );
#if 0
UNI_API void owo_tbl_del_vect( struct owo_state*, owo_ntt_t );
#endif
UNI_API void owo_tbl_del_nomlw( struct owo_state*, owo_ntt_t );
UNI_API void owo_tbl_del_intlw( struct owo_state*, owo_ntt_t );
UNI_API void owo_tbl_del_xypos( struct owo_state*, owo_ntt_t );
UNI_API void owo_tbl_del_zindex( struct owo_state*, owo_ntt_t );
UNI_API void owo_tbl_del_text( struct owo_state*, owo_ntt_t );

#endif /* INC_API__OWO_TABLES_H */
