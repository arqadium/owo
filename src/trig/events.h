/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#ifndef INC__TRIG_EVENTS_H
#define INC__TRIG_EVENTS_H

#define TRIG_DECL_CALLBACK( NAME, FINI ) \
	unsigned fire_##NAME( unsigned interval, void* param ) \
	{ \
		SDL_Event ev; \
		ev.type       = SDL_USEREVENT; \
		ev.user.code  = 1; \
		ev.user.data1 = (void*)( &( NAME ) ); \
		ev.user.data2 = param; \
		SDL_PushEvent( &ev ); \
		ev.user.data1 = (void*)( FINI ); \
		ev.user.data2 = param; \
		SDL_PushEvent( &ev ); \
		return 0; \
	} \
	struct dummy

#endif /* INC__TRIG_EVENTS_H */
