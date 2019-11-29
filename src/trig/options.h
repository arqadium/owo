/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#ifndef INC__TRIG_OPTIONS_H
#define INC__TRIG_OPTIONS_H

#include <trig/geometry.h>

struct keycfg
{
	short up, down, left, right, a, b, x, y, sel, start, l, r, zl, zr,
	  plus, minus;
};

extern const struct keycfg k_default_keys;
extern const struct bound2 k_default_res;

#endif /* INC__TRIG_OPTIONS_H */
