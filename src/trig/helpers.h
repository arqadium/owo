/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#ifndef INC__TRIG_HELPERS_H
#define INC__TRIG_HELPERS_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef signed long long s64;

typedef u64 ptri;

#define OPTION( TYPE ) struct opt_##TYPE
#define DECL_OPT( TYPE ) \
	OPTION( TYPE ) \
	{ \
		TYPE val; \
		unsigned char is; \
	}; \
	struct dummy

DECL_OPT( unsigned );

#endif /* INC__TRIG_HELPERS_H */
