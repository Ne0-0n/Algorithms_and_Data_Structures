// Copyright 2026 Kutyaev Egor
#ifndef LIB_STACK_ON_LIST_STACK_ON_LIST_H_
#define LIB_STACK_ON_LIST_STACK_ON_LIST_H_

#include <cstddef>
#include <stdexcept>

#include "../lib_list/list.h"

// Copying and destruction are handled by List
template <class T>
class TStackOnList {
  List<T> _list;

  void check_not_empty() const {
    if (is_empty()) {
      throw std::out_of_range{"ERROR: Stack is empty"};
    }
  }

 public:
  bool is_empty() const noexcept { return _list.is_empty(); }
  size_t size() const noexcept { return _list.size(); }

  void push(const T& val) { _list.push_front(val); }

  T pop() {
    T val = top();
    _list.pop_front();
    return val;
  }

  const T& top() const {
    check_not_empty();
    return *_list.begin();
  }
};

#endif  // LIB_STACK_ON_LIST_STACK_ON_LIST_H_
