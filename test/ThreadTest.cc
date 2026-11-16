#include <boost/filesystem.hpp>
#include <gtest/gtest.h>

#include "Thread/Thread.h"

namespace fs = boost::filesystem;

TEST(Thread, Master) {
  // Master master("have for", fs::path("/Users/hzhu/Downloads/test_bomo/"));
  Master master("ERROR", fs::path("/Users/hzhu/Downloads/pureadm_wait_investigation"));
  master.run();
}
