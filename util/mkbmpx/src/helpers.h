/****************************************************************************\
 *                                mkbmpx CLI                                *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC__MKBMPX_HELPERS_H
#define INC__MKBMPX_HELPERS_H

#include "fformat.h"

#define OPTION( TYPE ) struct opt_##TYPE
#define DECL_OPTX( TYPE ) \
	OPTION( TYPE ) \
	{ \
		struct TYPE val; \
		unsigned char is; \
	}; \
	struct dummy
#define DECL_OPT( TYPE ) \
	OPTION( TYPE ) \
	{ \
		TYPE val; \
		unsigned char is; \
	}; \
	struct dummy

DECL_OPTX( bmpx_image );

#endif /* INC__MKBMPX_HELPERS_H */
