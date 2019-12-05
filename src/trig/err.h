/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#ifndef INC__TRIG_ERR_H
#define INC__TRIG_ERR_H

enum
{
	ERR_SUCCESS = 0,
	ERR_NULLREF,
	ERR_SDL_FAIL,
	ERR_SDLIMG_FAIL,
	ERR_SDLTTF_FAIL
};

#if defined( NDEBUG )
#define ASSERT( cnd ) ( (void)0 )
#else /* !defined(NDEBUG) */
#define ASSERT( cnd ) \
	( ( cnd ) ? (void)0 \
	          : trig_assert_fail( #cnd, __FILE__, __LINE__, __func__ ) )
#endif /* defined(NDEBUG) */

#define ASSERT_RET( cnd ) \
	do \
	{ \
		if( cnd ) \
		{ \
		} \
		else \
		{ \
			return; \
		} \
	} while( 0 )
#define ASSERT_RETNEG1( cnd ) \
	do \
	{ \
		if( cnd ) \
		{ \
		} \
		else \
		{ \
			return -1; \
		} \
	} while( 0 )
#define ASSERT_RETRET( r ) \
	do \
	{ \
		if( ( r ) == 0 ) \
		{ \
		} \
		else \
		{ \
			return ( r ); \
		} \
	} while( 0 )

#define IMPL_ASSERT_SDL( v, r, file, line ) \
	do \
	{ \
		if( v ) \
		{ \
		} \
		else \
		{ \
			fprintf( stderr, \
			  "SDL error @ %s L%u: %s\n", \
			  file, \
			  line, \
			  SDL_GetError( ) ); \
			if( r ) \
			{ \
				return r; \
			} \
		} \
	} while( 0 )

#define IMPL_ASSERT_TTF( v, r, file, line ) \
	do \
	{ \
		if( v ) \
		{ \
		} \
		else \
		{ \
			fprintf( stderr, \
			  "SDL_TTF error @ %s L%u: %s\n", \
			  file, \
			  line, \
			  TTF_GetError( ) ); \
			if( r ) \
			{ \
				return r; \
			} \
		} \
	} while( 0 )

#define IMPL_ASSERT_LODEPNG( v, r, file, line ) \
	do \
	{ \
		if( v ) \
		{ \
		} \
		else \
		{ \
			fprintf( stderr, \
			  "LodePNG error @ %s L%u: %s\n", \
			  file, \
			  line, \
			  lodepng_error_text( v ) ); \
			if( r ) \
			{ \
				return r; \
			} \
		} \
	} while( 0 )

#define ASSERT_SDL( v ) IMPL_ASSERT_SDL( v, 0, __FILE__, __LINE__ )
#define ASSERT_SDLRET( v ) IMPL_ASSERT_SDL( v, 1, __FILE__, __LINE__ )
#define ASSERT_LODEPNG( v ) IMPL_ASSERT_LODEPNG( v, 0, __FILE__, __LINE__ )
#define ASSERT_LODEPNGRET( v ) IMPL_ASSERT_LODEPNG( v, 1, __FILE__, __LINE__ )
#define ASSERT_TTF( v ) IMPL_ASSERT_TTF( v, 0, __FILE__, __LINE__ )
#define ASSERT_TTFRET( v ) IMPL_ASSERT_TTF( v, 1, __FILE__, __LINE__ )

extern void trig_assert_fail(
  const char*, const char*, unsigned, const char* );

#endif /* INC__TRIG_ERR_H */
