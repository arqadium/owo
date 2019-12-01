/****************************************************************************\
 *                              BLAST TRIGGER™                              *
 *                                 A 2D RPG                                 *
 *                                                                          *
 *             ©©© Copy Right ©©© 2019 Arqadium LLC (@arqadium)             *
\****************************************************************************/

#ifndef INC__TRIG_MT19937_RANDOM_H
#define INC__TRIG_MT19937_RANDOM_H

#ifdef __cplusplus
extern "C" {
#endif

struct prng;

struct mt_prng* mt_prng_init( void );
void mt_prng_fini( struct mt_prng* );

int mt_range_s32( struct mt_prng*, int, int );
unsigned mt_range_u32( struct mt_prng*, unsigned, unsigned );
long long mt_range_s64( struct mt_prng*, long long, long long );
unsigned long long mt_range_u64(
  struct mt_prng*, unsigned long long, unsigned long long );

int mt_random_s32( struct mt_prng* );
unsigned mt_random_u32( struct mt_prng* );
long long mt_random_s64( struct mt_prng* );
unsigned long long mt_random_u64( struct mt_prng* );

#ifdef __cplusplus
}
#endif

#endif /* INC__TRIG_MT19937_RANDOM_H */
