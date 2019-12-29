/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC_API__OWO_EVENTS_H
#define INC_API__OWO_EVENTS_H

#include <owo/mainloop.h>
#include <unilib/decl.h>
#include <unilib/option.h>
#include <unilib/shand.h>

UNI_API int owo_event_push( PFN_event_cb, struct owo_state*, u32 );

#endif /* INC_API__OWO_EVENTS_H */
