/*********************************************************************\
 *                         Thoth Game Engine                         *
 *                                                                   *
 *               Copyright (C) 2019-2024 ARQADIUM LLC.               *
 *                        All rights reserved                        *
\*********************************************************************/

#ifndef INC_API__OWO_LOG_H
#define INC_API__OWO_LOG_H

#include <hn/types/char.h>

#define OWO_ERROR( s... ) owo_logln( OWO_LOG_LEVEL_ERROR, s )
#ifndef NDEBUG
#define OWO_WARN( s... ) owo_logln( OWO_LOG_LEVEL_WARN, s )
#define OWO_NOTE( s... ) owo_logln( OWO_LOG_LEVEL_NOTE, s )
#define OWO_DEBUG( s... ) owo_logln( OWO_LOG_LEVEL_DEBUG, s )
#else
#define OWO_WARN( s... )
#define OWO_NOTE( s... )
#define OWO_DEBUG( s... )
#endif /* NDEBUG */

enum owo_log_level
{
	OWO_LOG_LEVEL_INVAL = 0,
	OWO_LOG_LEVEL_ERROR,
	OWO_LOG_LEVEL_WARN,
	OWO_LOG_LEVEL_NOTE,
	OWO_LOG_LEVEL_DEBUG,
	OWO_LOG_MAX_LEVEL
};

void owo_log( enum owo_log_level, const chr *, ... );
void owo_logln( enum owo_log_level, const chr *, ... );

#endif /* INC_API__OWO_LOG_H */
