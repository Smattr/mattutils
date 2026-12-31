/// @file
/// @brief Test cases for `path_readlink`
///
/// All content in this file is in the public domain. Use it any way you wish.

#include "test.h"
#include <string.h>
#include <unistd.h>
#include <ute/path.h>

TEST("path_readlink non-existent path") {
  char *const target = mkpath();
  const int rm = unlink(target);
  ASSERT_EQ(rm, 0);
  char *resolved;
  const int r = path_readlink(target, &resolved);
  ASSERT_NE(r, 0);
}

TEST("path_readlink on non-symlink") {
  char *const target = mkpath();
  char *resolved;
  const int r = path_readlink(target, &resolved);
  ASSERT_NE(r, 0);
}

TEST("path_readlink basic") {

  char *const link = mkpath();
  {
    const int rm = unlink(link);
    ASSERT_EQ(rm, 0);
  }

  char *const target = mkpath();

  {
    const int ln = symlink(target, link);
    ASSERT_EQ(ln, 0);
  }

  char *resolved;
  const int r = path_readlink(link, &resolved);
  ASSERT_EQ(r, 0);
  register_cleanup(free, resolved);
  ASSERT_STREQ(target, resolved);
}

TEST("path_readlink broken link") {

  char *const link = mkpath();
  {
    const int rm = unlink(link);
    ASSERT_EQ(rm, 0);
  }

  char *const target = mkpath();
  {
    const int rm = unlink(target);
    ASSERT_EQ(rm, 0);
  }

  {
    const int ln = symlink(target, link);
    ASSERT_EQ(ln, 0);
  }

  char *resolved;
  const int r = path_readlink(link, &resolved);
  ASSERT_EQ(r, 0);
  register_cleanup(free, resolved);
  ASSERT_STREQ(target, resolved);
}

TEST("path_readlink broken link 2") {

  char *const link = mkpath();
  {
    const int rm = unlink(link);
    ASSERT_EQ(rm, 0);
  }

  char *const target = mkpath();

  // do deletion and symlink creation in the opposite order

  {
    const int ln = symlink(target, link);
    ASSERT_EQ(ln, 0);
  }

  {
    const int rm = unlink(target);
    ASSERT_EQ(rm, 0);
  }

  char *resolved;
  const int r = path_readlink(link, &resolved);
  ASSERT_EQ(r, 0);
  register_cleanup(free, resolved);
  ASSERT_STREQ(target, resolved);
}

TEST("path_readlink long") {

  char *const link = mkpath();
  {
    const int rm = unlink(link);
    ASSERT_EQ(rm, 0);
  }

  char target[1024] = {0};
  memset(target, 'a', sizeof(target) - 1);

  {
    const int ln = symlink(target, link);
    ASSERT_EQ(ln, 0);
  }

  char *resolved;
  const int r = path_readlink(link, &resolved);
  ASSERT_EQ(r, 0);
  register_cleanup(free, resolved);
  ASSERT_STREQ(target, resolved);
}
