/****************************************************************************\
 *                             Θώθ Game Engine®                             *
 *                                                                          *
 *                      Copyright © 2019 ARQADIUM, LLC                      *
 *                           All rights reserved.                           *
\****************************************************************************/

#include "err.h"

#include <stdlib.h>
#include <trig/log.h>

void trig_assert_fail(
  const char* expr, const char* file, unsigned line, const char* func )
{
	trig_perror(
	  "Assertion failed in file \"%s\" on line \"%u\", in function"
	  " \"%s\".\nExpression: %s",
	  file,
	  line,
	  func,
	  expr );

	abort( );
}
