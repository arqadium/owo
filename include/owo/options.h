/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                    Copyright © 2019-2020 ARQADIUM LLC                    *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC_API__OWO_OPTIONS_H
#define INC_API__OWO_OPTIONS_H

#include <unilib/geometry.h>

struct owo_keycfg
{
	short up, down, left, right, a, b, x, y, sel, start, l, r, zl, zr, plus,
	   minus;
};

extern const struct owo_keycfg owo_default_keys;
extern const struct bound2 owo_default_res;

#endif /* INC_API__OWO_OPTIONS_H */
