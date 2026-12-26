/// @file
/// @brief Implementation of path_readlink
///
/// This code is deliberately written in a style to be compilable as either C or
/// C++.
///
/// All content in this file is in the public domain. Use it any way you wish.

#include <errno.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <ute/path.h>

int path_readlink(const char *path, char **resolved) {

  if (path == NULL)
    return EINVAL;

  if (resolved == NULL)
    return EINVAL;

  *resolved = NULL;
  int rc = 0;
  char *out = NULL;
  size_t size = 512;

  while (true) {

    // expand target buffer
    size *= 2;
    {
      char *const r = (char *)realloc(out, size);
      if (r == NULL) {
        rc = ENOMEM;
        goto done;
      }
      out = r;
    }

    // attempt to resolve
    {
      const ssize_t written = readlink(path, out, size - 1);
      if (written < 0) {
        rc = errno;
        goto done;
      }
      if ((size_t)written < size) {
        // success
        out[written] = '\0';
        break;
      }
    }
  }

  // success
  *resolved = out;
  out = NULL;

done:
  free(out);

  return rc;
}
