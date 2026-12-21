// Copyright 2026 Kutyaev Egor
#ifndef LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_
#define LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_

#include <cstddef>
#include <stdexcept>

#include "../lib_list/list.h"

// Copying and destruction are handled by List
template <class T>
class TQueueOnList {
  List<T> _list;

  void check_not_empty() const {
    if (is_empty()) {
      throw std::out_of_range{"ERROR: Queue is empty"};
    }
  }

 public:
  bool is_empty() const noexcept { return _list.is_empty(); }
  size_t size() const noexcept { return _list.size(); }

  void push(const T& val) { _list.push_back(val); }

  T pop() {
    check_not_empty();
    T val = _list.front();
    _list.pop_front();
    return val;
  }

  T& front() {
    check_not_empty();
    return _list.front();
  }

  T& back() {
    check_not_empty();
    return _list.back();
  }
};

#endif  // LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_
