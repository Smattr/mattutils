/// @file
/// @brief Test cases for `path_readlink_all`
///
/// All content in this file is in the public domain. Use it any way you wish.

#include "test.h"
#include <string.h>
#include <unistd.h>
#include <ute/path.h>

TEST("path_readlink_all non-existent path") {
  char *const target = mkpath();
  const int rm = unlink(target);
  ASSERT_EQ(rm, 0);
  char *resolved;
  const int r = path_readlink_all(target, &resolved);
  ASSERT_NE(r, 0);
}

TEST("path_readlink_all on non-symlink") {
  char *const target = mkpath();
  char *resolved;
  const int r = path_readlink_all(target, &resolved);
  ASSERT_NE(r, 0);
}

TEST("path_readlink_all basic") {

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
  const int r = path_readlink_all(link, &resolved);
  ASSERT_EQ(r, 0);
  register_cleanup(free, resolved);
  ASSERT_STREQ(target, resolved);
}

TEST("path_readlink_all chain") {

  char *const link1 = mkpath();
  {
    const int rm = unlink(link1);
    ASSERT_EQ(rm, 0);
  }

  char *const link2 = mkpath();
  {
    const int rm = unlink(link2);
    ASSERT_EQ(rm, 0);
  }

  char *const target = mkpath();

  {
    const int ln = symlink(target, link2);
    ASSERT_EQ(ln, 0);
  }

  {
    const int ln = symlink(link2, link1);
    ASSERT_EQ(ln, 0);
  }

  char *resolved;
  const int r = path_readlink_all(link1, &resolved);
  ASSERT_EQ(r, 0);
  register_cleanup(free, resolved);
  ASSERT_STREQ(target, resolved);
}

TEST("path_readlink_all chain 2") {

  char *const link1 = mkpath();
  {
    const int rm = unlink(link1);
    ASSERT_EQ(rm, 0);
  }

  char *const link2 = mkpath();
  {
    const int rm = unlink(link2);
    ASSERT_EQ(rm, 0);
  }

  char *const link3 = mkpath();
  {
    const int rm = unlink(link3);
    ASSERT_EQ(rm, 0);
  }

  char *const target = mkpath();

  {
    const int ln = symlink(target, link3);
    ASSERT_EQ(ln, 0);
  }

  {
    const int ln = symlink(link3, link2);
    ASSERT_EQ(ln, 0);
  }

  {
    const int ln = symlink(link2, link1);
    ASSERT_EQ(ln, 0);
  }

  char *resolved;
  const int r = path_readlink_all(link1, &resolved);
  ASSERT_EQ(r, 0);
  register_cleanup(free, resolved);
  ASSERT_STREQ(target, resolved);
}

TEST("path_readlink_all broken link") {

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
  const int r = path_readlink_all(link, &resolved);
  ASSERT_NE(r, 0);
}

TEST("path_readlink_all broken link 2") {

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
  const int r = path_readlink_all(link, &resolved);
  ASSERT_NE(r, 0);
}
