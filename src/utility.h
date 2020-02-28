/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2020 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC__OWO_UTILITY_H
#define INC__OWO_UTILITY_H

#include <owo/utility.h>

#include <unilib/decl.h>

UNI_API void owo_ntt2str( owo_ntt_t, char [9] );
UNI_API owo_ntt_t owo_str2ntt( char [9] );

#endif /* INC__OWO_UTILITY_H */
