/*********************************************************************\
 *                         Thoth Game Engine                         *
 *                                                                   *
 *               Copyright (C) 2019-2024 ARQADIUM LLC.               *
 *                        All rights reserved                        *
\*********************************************************************/

#ifndef INC_API__OWO_INIT_H
#define INC_API__OWO_INIT_H

#include <hn/types/char.h>
#include <hn/types/int.h>

#include <owo/mainloop.h>

struct owo_init_opts
{
	/* window title. may be NULL */
	chr * win_title;
	/* scale factor. 0 is coerced to 1 by owo_init( ) */
	u8 scale_fac;
};

struct owo_state * owo_init( const struct owo_init_opts );

#endif /* INC_API__OWO_INIT_H */
