#include <gtest/gtest.h>

#include <thread>
#include <chrono>

#include "Thread/Queue.h"

TEST(Queue, Push) {
  Queue<int> q;
  q.Push(1);
  q.Push(2);
  q.Push(3);
  q.Push(4);
  q.Push(5);
  ASSERT_EQ(q.Pop(), 1);
  ASSERT_EQ(q.Pop(), 2);
  ASSERT_EQ(q.Pop(), 3);
  ASSERT_EQ(q.Pop(), 4);
  ASSERT_EQ(q.Pop(), 5);
}

TEST(Queue, PushStr) {
  Queue<std::string> q;
  q.Push("abc");
  q.Push("寝て起て大欠して猫の恋");
  ASSERT_EQ(q.Pop(), "abc");
  ASSERT_EQ(q.Pop(), "寝て起て大欠して猫の恋");
}

TEST(Queue, TwoThreads) {
  Queue<int> q;
  int const max_insert = 10;

  std::thread thread1([&](){
      for (int i = 0; i < max_insert; i++) {
        q.Push(std::move(i));
        std::this_thread::sleep_for(std::chrono::microseconds(10));
      }
  });

  std::thread thread2([&](){
      for (int i = 0; i < max_insert; i++) {
        q.Push(std::move(i));
        std::this_thread::sleep_for(std::chrono::microseconds(12));
      }
  });
  
  thread1.join();
  thread2.join();

  ASSERT_EQ(q.Size(), max_insert * 2);

  std::unordered_map<int, int> freq;
  while ( auto val = q.Pop() ) {
    freq[*val]++;
  }

  ASSERT_EQ(freq.size(), max_insert);
  for (auto& [k, v]: freq) {
    ASSERT_EQ(v, 2);
  }
  ASSERT_EQ(q.Size(), 0);
}
