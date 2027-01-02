/// @file
/// @brief Implementation of path_readlink
///
/// This code is deliberately written in a style to be compilable as either C or
/// C++.
///
/// All content in this file is in the public domain. Use it any way you wish.

#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdlib.h>
#include <sys/stat.h>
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

retry:;
  struct stat st;
  {
    const int r = lstat(path, &st);
    if (r < 0) {
      rc = errno;
      goto done;
    }
  }

  // quoting Linux’s `readlink` man page, “Some magic symlinks under (for
  // example) /proc and /sys report 'st_size' as zero. In that case, take
  // PATH_MAX as a "good enough" estimate.”
  const size_t size = st.st_size == 0 ? PATH_MAX : ((size_t)st.st_size + 1);

  out = (char *)malloc(size);
  if (out == NULL) {
    rc = ENOMEM;
    goto done;
  }

  const ssize_t written = readlink(path, out, size);
  if (written < 0) {
    rc = errno;
    goto done;
  }

  if ((size_t)written == size) {
    // if the write was truncated and we had a realistic estimate of the
    // required bytes, we lost a race with someone changing the target
    if (st.st_size > 0) {
      free(out);
      out = NULL;
      goto retry;
    }

    // if the path was un-stat-able and we encountered a target longer than
    // `PATH_MAX`, give up
    rc = ENAMETOOLONG;
    goto done;
  }

  // success
  assert((size_t)written < size);
  out[written] = '\0';
  *resolved = out;
  out = NULL;

done:
  free(out);

  return rc;
}
