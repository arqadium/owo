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
	( ( expr ) ? (void)0 \
	           : trig_assert_fail( #cnd, __FILE__, __LINE__, __func__ ) )
#endif /* defined(NDEBUG) */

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

extern void trig_assert_fail(
  const char*, const char*, unsigned, const char* );

#endif /* INC__TRIG_ERR_H */
