#include <boost/filesystem.hpp>
#include <gtest/gtest.h>

#include "Thread/Thread.h"

namespace fs = boost::filesystem;

TEST(Thread, Master) {
  Master master("have for", fs::path("/Users/hzhu/Downloads/test_bomo/"));
  // Master master("error", fs::path("/Users/hzhu/Downloads/pureadm_wait_investigation/6.10.6_passed/log-2026-10-12-20-41-17.md"));
  master.run();
}
