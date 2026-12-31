/// @file
/// @brief Implementation of mktemp that cleans up after itself
///
/// All content in this file is in the public domain. Use it any way you wish.

#include "test.h"
#include <assert.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

static void my_unlink(void *arg) {
  assert(arg != NULL);
  (void)unlink(arg);
}

char *mkpath(void) {

  // find where we should be creating temporary files
  const char *tmp = getenv("TMPDIR");
  if (tmp == NULL)
    tmp = "/tmp";

  // construct a temporary path template
  char *const path = aprintf("%s/tmp.XXXXXX", tmp);

  // create a temporary file
  const int fd = mkostemp(path, O_CLOEXEC);
  ASSERT_GE(fd, 0);

  // delete it on exit
  register_cleanup(my_unlink, path);

  return path;
}
