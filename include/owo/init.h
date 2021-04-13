/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2021 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC_API__OWO_INIT_H
#define INC_API__OWO_INIT_H

#include <uni/decl.h>
#include <uni/types/opt.h>
#include <uni/types/mathprim.h>

#include <owo/mainloop.h>

UNI_DECL_OPT_SP( owo_state );

struct owo_init_opts
{
	const char * win_title;
	struct bound2 real_res;
};

UNI_OPTIONP( owo_state ) owo_init( const struct owo_init_opts * );

#endif /* INC_API__OWO_INIT_H */
