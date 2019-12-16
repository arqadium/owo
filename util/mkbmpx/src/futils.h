/****************************************************************************\
 *                                mkbmpx CLI                                *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC__MKBMPX_FUTILS_H
#define INC__MKBMPX_FUTILS_H

#include <stddef.h>

long bmpx_filesz( const char* );
int bmpx_buffile( const char*, unsigned char*, size_t );
int bmpx_loadfile( const char*, unsigned char**, size_t* );

#endif /* INC__MKBMPX_FUTILS_H */
