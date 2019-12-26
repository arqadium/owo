/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#ifndef INC__OWO_OPTIONS_H
#define INC__OWO_OPTIONS_H

#include <unilib/geometry.h>

struct keycfg
{
	short up, down, left, right, a, b, x, y, sel, start, l, r, zl, zr,
	  plus, minus;
};

extern const struct keycfg k_default_keys;
extern const struct bound2 k_default_res;

#endif /* INC__OWO_OPTIONS_H */
