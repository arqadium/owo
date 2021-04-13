/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2021 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC_API__OWO_EVENTS_H
#define INC_API__OWO_EVENTS_H

#include <owo/mainloop.h>
#include <uni/decl.h>
#include <uni/types/int.h>

typedef void ( *PFN_event_cb )( struct owo_state * );

int owo_event_push( PFN_event_cb, struct owo_state *, u32 );

#endif /* INC_API__OWO_EVENTS_H */
