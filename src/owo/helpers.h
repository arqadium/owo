/****************************************************************************\
 *                                mkbmpx CLI                                *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC__MKBMPX_HELPERS_H
#define INC__MKBMPX_HELPERS_H

/* TYPES MODULE */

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

#define ARRAY( TYPE ) struct arr_##TYPE
#define DECL_ARY( TYPE ) \
	ARRAY( TYPE ) { TYPE* val; size_t sz;}; struct dummy
#define DECL_ARRX( TYPE ) \
	ARRAY( TYPE ) { struct TYPE* val; size_t sz; }; struct dummy

DECL_OPTX( bmpx_image );
DECL_ARRAY( unsigned char );

#endif /* INC__MKBMPX_HELPERS_H */
