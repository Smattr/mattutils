/// @file
/// @brief Implementation of dynamic string creation
///
/// All content in this file is in the public domain. Use it any way you wish.

#include "test.h"
#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

char *aprintf(const char *fmt, ...) {
  assert(fmt != NULL);

  va_list ap;
  va_start(ap, fmt);

  // create the requested string
  char *s = NULL;
  {
    const int r = vasprintf(&s, fmt, ap);
    va_end(ap);
    ASSERT_GE(r, 0);
  }

  // free it on exit
  register_cleanup(free, s);

  return s;
}
