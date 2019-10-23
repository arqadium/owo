
#define TRIG_DECL_CALLBACK( NAME, FINI )                  \
	uint32_t fire_##NAME( uint32_t interval, void* param ) \
	{                                                      \
		SDL_Event ev;                                       \
		ev.type       = SDL_USEREVENT;                      \
		ev.user.code  = 1;                                  \
		ev.user.data1 = (void*)( &( NAME ) );               \
		ev.user.data2 = param;                              \
		SDL_PushEvent( &ev );                               \
		ev.user.data1 = (void*)( FINI );                    \
		ev.user.data2 = param;                              \
		SDL_PushEvent( &ev );                               \
		return 0;                                           \
	}                                                      \
	struct dummy
