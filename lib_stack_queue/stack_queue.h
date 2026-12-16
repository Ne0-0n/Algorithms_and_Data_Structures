// Copyright 2026 Kutyaev Egor
#ifndef LIB_STACK_QUEUE_STACK_QUEUE_H_
#define LIB_STACK_QUEUE_STACK_QUEUE_H_

#include <cstddef>
#include <stdexcept>

template <class T>
class TStackQueue {
  T* _data;
  size_t _size;
  size_t _head;
  size_t _count;

  size_t index(size_t offset) const noexcept {
    return (_head + offset) % _size;
  }

  void check_not_empty() const {
    if (is_empty()) {
      throw std::out_of_range{"ERROR: StackQueue is empty"};
    }
  }

 public:
  explicit TStackQueue(size_t size)
      : _data(nullptr), _size(size), _head(0), _count(0) {
    if (size == 0) {
      throw std::invalid_argument{"ERROR: StackQueue size must be > 0"};
    }
    _data = new T[size];
  }

  // Delegation: if copying an element throws, the destructor frees _data
  TStackQueue(const TStackQueue& other) : TStackQueue(other._size) {
    for (size_t i = 0; i < other._count; ++i) {
      push(other._data[other.index(i)]);
    }
  }

  TStackQueue& operator=(const TStackQueue& other) {
    if (this != &other) {
      TStackQueue tmp(other);
      T* data = _data;
      _data = tmp._data;
      tmp._data = data;
      _size = tmp._size;
      _head = tmp._head;
      _count = tmp._count;
    }
    return *this;
  }

  ~TStackQueue() { delete[] _data; }

  bool is_empty() const noexcept { return _count == 0; }
  bool is_full() const noexcept { return _count == _size; }
  size_t size() const noexcept { return _count; }

  void push(const T& val) {
    if (is_full()) {
      throw std::out_of_range{"ERROR: StackQueue overflow, can't push"};
    }
    _data[index(_count)] = val;
    ++_count;
  }

  // Queue behaviour: takes the oldest element
  T pop_front() {
    check_not_empty();
    T val = _data[_head];
    _head = index(1);
    --_count;
    return val;
  }

  // Stack behaviour: takes the newest element
  T pop_back() {
    check_not_empty();
    T val = _data[index(_count - 1)];
    --_count;
    return val;
  }

  T& front() {
    check_not_empty();
    return _data[_head];
  }

  T& back() {
    check_not_empty();
    return _data[index(_count - 1)];
  }
};

#endif  // LIB_STACK_QUEUE_STACK_QUEUE_H_
