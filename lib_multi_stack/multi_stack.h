// Copyright 2026 Kutyaev Egor
#ifndef LIB_MULTI_STACK_MULTI_STACK_H_
#define LIB_MULTI_STACK_MULTI_STACK_H_

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

template <class T>
class MultiStack {
  std::vector<T> _data;
  std::vector<size_t> _begin;
  std::vector<size_t> _end;
  std::vector<size_t> _size;

  void check_index(size_t stack) const;
  void check_not_empty(size_t stack) const;

  void repack(size_t stack);

 public:
  MultiStack(size_t stack_count, size_t total_size);

  size_t stack_count() const noexcept;
  bool is_empty(size_t stack) const;
  size_t size(size_t stack) const;
  size_t capacity(size_t stack) const;

  void push(size_t stack, const T& val);
  T pop(size_t stack);
  T& top(size_t stack);
  const T& top(size_t stack) const;
};

template <class T>
MultiStack<T>::MultiStack(size_t stack_count, size_t total_size)
    : _data(total_size),
      _begin(stack_count),
      _end(stack_count),
      _size(stack_count, 0) {
  if (stack_count == 0) {
    throw std::invalid_argument{"ERROR: MultiStack needs >= 1 stack"};
  }
  const size_t base = total_size / stack_count;
  const size_t rest = total_size % stack_count;
  size_t pos = 0;
  for (size_t i = 0; i < stack_count; ++i) {
    _begin[i] = pos;
    pos += base + (i < rest ? 1 : 0);
    _end[i] = pos;
  }
}

template <class T>
void MultiStack<T>::check_index(size_t stack) const {
  if (stack >= _size.size()) {
    throw std::out_of_range{"ERROR: MultiStack index is out of range"};
  }
}

template <class T>
void MultiStack<T>::check_not_empty(size_t stack) const {
  check_index(stack);
  if (_size[stack] == 0) {
    throw std::out_of_range{"ERROR: Stack is empty"};
  }
}

template <class T>
void MultiStack<T>::repack(size_t stack) {
  const size_t count = _size.size();
  const size_t total = _data.size();
  size_t used = 0;
  for (size_t i = 0; i < count; ++i) {
    used += _size[i];
  }
  if (used == total) {
    throw std::out_of_range{"ERROR: MultiStack overflow, can't push"};
  }
  const size_t extra = total - used - 1;

  std::vector<size_t> capacity(count);
  size_t assigned = 0;
  for (size_t i = 0; i < count; ++i) {
    capacity[i] = _size[i];
    if (used > 0) {
      capacity[i] +=
          static_cast<size_t>(static_cast<uint64_t>(extra) * _size[i] / used);
    }
    assigned += capacity[i];
  }
  ++capacity[stack];
  ++assigned;
  size_t leftover = total - assigned;
  for (size_t i = 0; i < count && leftover > 0; ++i) {
    if (capacity[i] == 0) {
      capacity[i] = 1;
      --leftover;
    }
  }
  capacity[stack] += leftover;

  std::vector<size_t> new_begin(count);
  size_t pos = 0;
  for (size_t i = 0; i < count; ++i) {
    new_begin[i] = pos;
    pos += capacity[i];
  }

  for (size_t i = 0; i < count; ++i) {
    if (new_begin[i] < _begin[i]) {
      std::copy(_data.begin() + _begin[i], _data.begin() + _begin[i] + _size[i],
                _data.begin() + new_begin[i]);
    }
  }

  for (size_t i = count; i-- > 0;) {
    if (new_begin[i] > _begin[i]) {
      std::copy_backward(_data.begin() + _begin[i],
                         _data.begin() + _begin[i] + _size[i],
                         _data.begin() + new_begin[i] + _size[i]);
    }
  }
  for (size_t i = 0; i < count; ++i) {
    _begin[i] = new_begin[i];
    _end[i] = new_begin[i] + capacity[i];
  }
}

template <class T>
size_t MultiStack<T>::stack_count() const noexcept {
  return _size.size();
}

template <class T>
bool MultiStack<T>::is_empty(size_t stack) const {
  check_index(stack);
  return _size[stack] == 0;
}

template <class T>
size_t MultiStack<T>::size(size_t stack) const {
  check_index(stack);
  return _size[stack];
}

template <class T>
size_t MultiStack<T>::capacity(size_t stack) const {
  check_index(stack);
  return _end[stack] - _begin[stack];
}

template <class T>
void MultiStack<T>::push(size_t stack, const T& val) {
  check_index(stack);
  if (_size[stack] == _end[stack] - _begin[stack]) {
    repack(stack);
  }
  _data[_begin[stack] + _size[stack]] = val;
  ++_size[stack];
}

template <class T>
T MultiStack<T>::pop(size_t stack) {
  check_not_empty(stack);
  --_size[stack];
  return _data[_begin[stack] + _size[stack]];
}

template <class T>
T& MultiStack<T>::top(size_t stack) {
  check_not_empty(stack);
  return _data[_begin[stack] + _size[stack] - 1];
}

template <class T>
const T& MultiStack<T>::top(size_t stack) const {
  check_not_empty(stack);
  return _data[_begin[stack] + _size[stack] - 1];
}

#endif  // LIB_MULTI_STACK_MULTI_STACK_H_
