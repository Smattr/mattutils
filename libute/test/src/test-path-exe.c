/// @file
/// @brief Test cases for `path_exe`
///
/// All content in this file is in the public domain. Use it any way you wish.

#include "test.h"
#include <stdlib.h>
#include <ute/path.h>

TEST("path_exe") {
  char *exe;
  const int r = path_exe(&exe);
  ASSERT_EQ(r, 0);
  ASSERT_STRSUFFIX(exe, "/test");
  free(exe);
}
