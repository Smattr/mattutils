/// @file
/// @brief Functions for dealing with file system paths
///
/// All content in this file is in the public domain. Use it any way you wish.

#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/// get an absolute path to the containing executable
///
/// The command by which the current program was run is available in `argv[0]`
/// but there are various reasons why this may be insufficient, inaccurate, or
/// unavailable. This function gives you a platform abstraction for obtaining a
/// full path to yourself.
///
/// @param[out] exe Path to our own executable on success
/// @return 0 on success or an errno value on failure
int path_exe(char **exe);

/// get the path to the current working directory
///
/// This function behaves similarly to `getcwd` and has many of the same
/// caveats. The value returned in `wd` should eventually be passed to `free`.
///
/// @param[out] wd Current working directory on success
/// @return 0 on success or an errno on failure
int path_getcwd(char **wd);

/// is this an absolute (as opposed to relative) path?
bool path_is_absolute(const char *path);

/// is this a relative (as opposed to absolute) path?
bool path_is_relative(const char *path);

/// resolve a symbolic link
///
/// This function is an alternative to POSIX `readlink` that dynamically
/// allocates, avoiding the requirement for the caller to know the maximum path
/// size.
///
/// @param path Path to resolve
/// @param[out] resolved Resolved path on success
/// @return 0 on success or an errno value on failure
int path_readlink(const char *path, char **resolved);

/// recursively resolve symbolic links
///
/// This function works like `path_readlink`, but continues resolving links it
/// finds until bottoming out on a non-link. Calling this on a link cycle will
/// result in an infinite loop.
///
/// @param path Path to resolve
/// @param[out] resolved Resolved path on success
/// @return 0 on success or an errno value on failure
int path_readlink_all(const char *path, char **resolved);

/// default character that separates directories/files in paths
///
/// This is analogous to Python’s `os.sep`. Some platforms support multiple
/// separator characters; see `PATH_ALTSEP`
#if defined(_WIN32) && !defined(__MINGW32__)
#define PATH_SEP '\\'
#else
#define PATH_SEP '/'
#endif

/// alternative character that separates directories/files in paths
///
/// This is analogous to Python’s `os.altsep`. If the platform only supports a
/// single separator character, this is 0.
#ifdef __MINGW32__
#define PATH_ALTSEP '\\'
#elif defined(_WIN32)
#define PATH_ALTSEP '/'
#else
#define PATH_ALTSEP 0
#endif

/// default character that separates search path entries
///
/// This is analogous to Python’s `os.pathsep`.
#if defined(_WIN32) && !defined(__MINGW32__)
#define PATH_LISTSEP ';'
#else
#define PATH_LISTSEP ':'
#endif

#ifdef __cplusplus
}
#endif
