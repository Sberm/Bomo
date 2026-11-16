// ========================================================
//
//    Howard Chu (c) 2026: howardchu95@gmail.com
// ========================================================

#pragma once

#include <thread>
#include <iostream>
#include <memory>

#include <boost/filesystem.hpp>

#include "Match/Engine.h"
#include "Thread/Queue.h"
#include "Output/Result.h"
#include "Misc/Util.h"

#define STOP 0
#define RUN  1
#define SLEEP_NS 100

namespace fs = boost::filesystem;

class Formatter {
  Queue<std::unique_ptr<FileMatch>> & result_queue_;
  char * cmd_;
  size_t const file_nr_;

 public:
  Formatter(Queue<std::unique_ptr<FileMatch>> & result_queue, char * cmd, size_t const file_nr)
    : result_queue_(result_queue)
    , cmd_(cmd)
    , file_nr_(file_nr)
  {}

  void run() {
    size_t printed = 0;
    while (*cmd_ == RUN) {
      if (auto result = result_queue_.Pop()) {
        std::cout << **result;
        printed += 1;
      }
      if (printed == file_nr_)
        return;
      std::this_thread::sleep_for(std::chrono::nanoseconds(SLEEP_NS));
    }
  }
};

class Worker {
 private:
  Queue<fs::path> & queue_;
  Queue<std::unique_ptr<FileMatch>> & result_queue_;
  Engine engine_;
  char * cmd_;
 public:
  Worker(std::string const & pattern, Queue<fs::path> & queue, Queue<std::unique_ptr<FileMatch>> & result_queue, char * cmd)
    : queue_(queue)
    , result_queue_(result_queue)
    , engine_(pattern)
    , cmd_(cmd)
  {}

  void run() {
    while (*cmd_ != STOP) {
      if (auto path = queue_.Pop()) {
        std::unique_ptr<FileMatch> result = engine_.MatchFile(*path);
        result_queue_.Push(std::move(result));
      }
      std::this_thread::sleep_for(std::chrono::nanoseconds(SLEEP_NS));
    }
  }
};

class Master {
 private:
  std::string const pattern_;
  fs::path const path_;
  fs::recursive_directory_iterator dir_it_;
  Queue<fs::path> queue_;
  Queue<std::unique_ptr<FileMatch>> result_queue_;

 public:
  Master(std::string const & pattern, fs::path const & path)
    : pattern_(pattern)
    , path_(path)
    , queue_(Queue<fs::path>())
    , result_queue_(Queue<std::unique_ptr<FileMatch>>())
  {}

  void run() {
    // TODO: the right amount of threads
    const int thread_nr = std::thread::hardware_concurrency() / 2;
    ASSERT(thread_nr > 1, std::format("thread_nr: {}", thread_nr));
    std::vector<std::thread> workers;
    std::vector<char> commands(thread_nr, RUN);
    char formatter_command = RUN;
    size_t file_nr = 0;

    for (int i = 0; i < thread_nr; i++) {
      workers.emplace_back(std::thread([i, &commands, this](){
         Worker worker(pattern_, queue_, result_queue_, &commands[i]);
         worker.run();
      }));
    }

    if (is_directory(path_)) {
      dir_it_ = fs::recursive_directory_iterator(path_);
      for (; dir_it_ != end(dir_it_); dir_it_++) {
        if (!dir_it_->is_directory()) {
          fs::path p = dir_it_->path();
          queue_.Push(std::move(p));
          file_nr += 1;
        }
      }
    } else {
      fs::path p = path_;
      queue_.Push(std::move(p));
      file_nr += 1;
    }

    std::thread formatter([this, &formatter_command, file_nr](){
        Formatter formatter(result_queue_, &formatter_command, file_nr);
        formatter.run();
    });

    while (queue_.Size()) {
      std::this_thread::sleep_for(std::chrono::nanoseconds(SLEEP_NS));
    }
    memset(commands.data(), STOP, thread_nr);
    formatter.join();
  }
};
