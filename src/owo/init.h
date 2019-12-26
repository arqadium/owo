/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC__OWO_INIT_H
#define INC__OWO_INIT_H

#include <unilib/option.h>
#include <unilib/decl.h>
#include <owo/mainloop.h>

UNI_DECL_OPT_S( owo_state );

struct owo_init_opts
{
	const char* win_title;
};

UNI_API UNI_OPTION(owo_state) owo_init( const struct owo_init_opts* opts );

#endif /* INC__OWO_INIT_H */
