/*********************************************************************\
 *                         Thoth Game Engine                         *
 *                                                                   *
 *               Copyright (C) 2019-2024 ARQADIUM LLC.               *
 *                        All rights reserved                        *
\*********************************************************************/

#ifndef INC__OWO_REPOMAN_H
#define INC__OWO_REPOMAN_H

#include <hn/types/base.h>
#include <hn/types/char.h>
#include <hn/types/int.h>
#include <owo/repoman.h>

struct owo_repoman_fs
{
	/* we deal with the occasional collision via O(n) lookup */

	/* array of keysums themselves */
	u32 * dupl_keysums;
	/* array of keys before hashing, ordered with dupl_keysums */
	chr ** dupl_keysum_keys;
	/* the count of duplicate keysums */
	ptri dupl_keysums_sz;

	/* total number of file records in the system minus one */
	ptri num_files;
	/* array of keysums. CRC32(rawpath) to get this */
	u32 * keysums;
	/* array of data pointers. ordered with keysums */
	u8 ** files;
};

#endif /* INC__OWO_REPOMAN_H */
