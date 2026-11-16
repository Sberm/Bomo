#pragma once

#include <mutex>
#include <optional>
#include <utility>
#include <stdexcept>

// doubly-linked queue using mutex
template <typename val_t>
class Queue {
 private:
  struct Node {
    val_t val_;
    Node * prev_;
    Node * next_;
    Node () {}
    Node (val_t && val)
      : val_(std::move(val))
      , next_(nullptr)
    {}
  };
  Node * canary_;
  Node * head_;
  Node * tail_;
  size_t size_;

  std::mutex lock_;

 public:
  Queue()
    : canary_(new Node())
    , size_(0ULL)
  {
    canary_->next_ = canary_;
    canary_->prev_ = canary_;
    head_ = canary_;
    tail_ = canary_;
  }

  ~Queue()
  {
    while (Pop()) {}
    delete canary_;
  }

  size_t Size() { return size_; }

  void Push(val_t && val) {
    Node * new_node = new Node(std::move(val));
    {
      std::lock_guard<std::mutex> guard(lock_);

      tail_->next_ = new_node;
      new_node->prev_ = tail_;
      tail_ = new_node;

      new_node->next_ = canary_;
      canary_->prev_ = new_node;
      if (head_ == canary_) {
        head_ = new_node;
      }
      ++size_;
    }
  }

  std::optional<val_t> Pop() {
    Node * old_head;
    {
      std::lock_guard<std::mutex> guard(lock_);
      if (head_ == canary_)
        return std::nullopt;
      old_head = head_;
      canary_->next_ = head_->next_;
      head_->next_->prev_ = canary_;
      head_ = head_->next_;
      if (tail_ == old_head) {
        tail_ = canary_;
      }
      --size_;
    }
    auto ret = std::make_optional<val_t>(std::move(old_head->val_));

    delete old_head;
    return ret;
  }
};
