#include <assert.h>
#include <errno.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <ute/attr.h>
#include <ute/path.h>

#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif

#ifdef __FreeBSD__
#include <sys/sysctl.h>
#include <sys/types.h>
#endif

int path_exe(char **exe) {

  if (exe == NULL)
    return EINVAL;

  *exe = NULL;

#ifdef __APPLE__ // macOS
  {
    // determine how many bytes we will need to allocate
    uint32_t buf_size = 0;
    int r UNUSED = _NSGetExecutablePath(NULL, &buf_size);
    assert(r != 0);
    assert(buf_size > 0);

    char *path = malloc(buf_size);
    if (path == NULL)
      return ENOMEM;

    // retrieve the actual path
    if (_NSGetExecutablePath(path, &buf_size) < 0) {
      free(path);
      return ENAMETOOLONG;
    }

    // try to resolve any levels of symlinks if possible
    while (true) {
      char *buf;
      if (path_readlink(path, &buf) < 0) {
        *exe = path;
        return 0;
      }

      free(path);
      path = buf;
    }
  }
#endif

  const char *proclink = NULL;
#if defined(__DragonFly__) || defined(__FreeBSD)
  proclink = "/proc/curproc/file";
#elif defined(__linux__)
  proclink = "/proc/self/exe";
#elif defined(__NetBSD__)
  proclink = "/proc/curproc/exe";
#endif

  if (proclink != NULL) {
    const int r = path_readlink(proclink, exe);
    if (r == 0)
      return 0;
  }

// /proc-less FreeBSD
#ifdef __FreeBSD__
  {
    int mib[] = {CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1};
    static const size_t MIB_LENGTH = sizeof(mib) / sizeof(mib[0]);

    // determine how long the path is
    size_t buf_size = 0;
    if (sysctl(mib, MIB_LENGTH, NULL, &buf_size, NULL, 0) < 0)
      return errno;
    assert(buf_size > 0);

    // make enough space for the target path
    char *const buf = malloc(buf_size);
    if (buf == NULL)
      return ENOMEM;

    // resolve it
    if (sysctl(mib, MIB_LENGTH, buf, &buf_size, NULL, 0) < 0) {
      free(buf);
      return errno;
    }

    *exe = buf;
    return 0;
  }
#endif

  return ENOSYS;
}
