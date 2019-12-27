/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC_API__OWO_INIT_H
#define INC_API__OWO_INIT_H

#include <unilib/decl.h>
#include <unilib/option.h>

#include "mainloop.h"

UNI_DECL_OPT_SP( owo_state );

struct owo_init_opts
{
	const char* win_title;
};

UNI_API UNI_OPTIONP( owo_state ) owo_init( const struct owo_init_opts* opts );

#endif /* INC_API__OWO_INIT_H */
