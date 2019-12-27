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

UNI_API int owo_event_push( PFN_event_cb, struct owo_state*, unsigned );

#endif /* INC_API__OWO_EVENTS_H */
