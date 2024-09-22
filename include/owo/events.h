/*********************************************************************\
 *                         Thoth Game Engine                         *
 *                                                                   *
 *               Copyright (C) 2019-2024 ARQADIUM LLC.               *
 *                        All rights reserved                        *
\*********************************************************************/

#ifndef INC_API__OWO_EVENTS_H
#define INC_API__OWO_EVENTS_H

#include <hn/types/int.h>

#include <owo/mainloop.h>

typedef void ( *PFN_event_cb )( struct owo_state * );

int owo_event_push( PFN_event_cb, struct owo_state *, u32 );

#endif /* INC_API__OWO_EVENTS_H */
