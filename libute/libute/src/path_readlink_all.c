/// @file
/// @brief Implementation of path_readlink_all
///
/// All content in this file is in the public domain. Use it any way you wish.

#include <assert.h>
#include <errno.h>
#include <stdbool.h>
#include <stdlib.h>
#include <ute/path.h>

int path_readlink_all(const char *path, char **resolved) {

  if (path == NULL)
    return EINVAL;

  if (resolved == NULL)
    return EINVAL;

  *resolved = NULL;
  int rc = 0;
  const char *p = path;
  char *out = NULL;

  for (bool first = true;; first = false) {

    char *const last = out;
    const int r = path_readlink(p, &out);
    if (r == EINVAL && !first) { // reached the end of the chain?
      out = last;
      break;
    }
    free(last);
    if (r != 0) {
      rc = r;
      goto done;
    }

    assert(out != NULL);
    p = out;
  }

  // success
  assert(out != NULL);
  *resolved = out;
  out = NULL;

done:
  free(out);

  return rc;
}
