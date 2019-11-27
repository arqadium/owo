/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#ifndef INC__TRIG_MEDIA_H
#define INC__TRIG_MEDIA_H

#include <trig/mainloop.h>
#include <trig/err.h>
#include <trig/options.h>

struct raster
{
	unsigned char* data;
	unsigned w, h;
};

int read_imgf( const char*, struct raster* );

#endif /* INC__TRIG_MEDIA_H */
