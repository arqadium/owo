/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#ifndef INC__TRIG_TABLES_H
#define INC__TRIG_TABLES_H

#include <trig/mainloop.h>

unsigned new_nttid( struct game_state* );
int check_nttid( struct game_state*, unsigned );
void del_nttid( struct game_state*, unsigned );
void free_nttid( struct game_state*, unsigned );

int tbl_add_rast( struct game_state*, struct raster*, unsigned );
#if 0
int tbl_add_vect( struct game_state*, struct pvdata*, unsigned );
#endif
int tbl_add_nomwh( struct game_state*, struct bound2*, unsigned );
int tbl_add_intwh( struct game_state*, struct bound2*, unsigned );
int tbl_add_xypos( struct game_state*, struct point2*, unsigned );
int tbl_add_zindex( struct game_state*, int*, unsigned );
int tbl_add_text( struct game_state*, char**, unsigned );

void tbl_del_rast( struct game_state*, unsigned );
#if 0
void tbl_del_vect( struct game_state*, unsigned );
#endif
void tbl_del_nomwh( struct game_state*, unsigned );
void tbl_del_intwh( struct game_state*, unsigned );
void tbl_del_xypos( struct game_state*, unsigned );
void tbl_del_zindex( struct game_state*, unsigned );
void tbl_del_text( struct game_state*, unsigned );

#endif /* INC__TRIG_TABLES_H */
