/****************************************************************************\
 *                                mkbmpx CLI                                *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC__MKBMPX_SERIALISE_H
#define INC__MKBMPX_SERIALISE_H

/* STATE MODULE */

#include "fformat.h"

int bmpx_tobuf( const struct bmpx_image*, unsigned char* );

#endif /* INC__MKBMPX_SERIALISE_H */
